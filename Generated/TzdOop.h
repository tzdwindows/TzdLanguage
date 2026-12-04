#pragma once
#include <string>
#include <map>
#include <unordered_map>
#include <vector>
#include <memory>
#include <atomic>

#include "TzdLangParser.h"
#include "TzdFFIAdapter.h"
#include "TzdDispatch.h"
// 必须前置声明 TzdValue（如果当前文件没有完整引入的话）
#include "TzdInterpreter.h" 

class TzdInterpreter;
using JittedFunc = void (*)(void*, void*);

struct ClassField {
    std::string name;
    std::string type; // int, float, etc.
    std::string declaringClass = "";
    bool isStatic = false;
    bool isConst = false;
    bool isPrivate = false;
    bool isProtected = false;
    TzdLangParser::ExpressionContext* initExpr = nullptr;
    struct TzdValue* constValue = nullptr;
};

struct ClassConstructor {
    std::vector<std::string> params;
    std::vector<std::string> paramTypes;
    int paramCount = 0;
    bool isVararg = false;
    bool isNative = false;
    TzdFFIAdapter::WrapperFunc nativeWrapper;
    TzdLangParser::BlockContext* body = nullptr;
    TzdLangParser::ConstructorDeclContext* declCtx = nullptr;
    void (*jittedPtr)(void*, void*) = nullptr;
    std::string jitSymbolName;

    std::string sourceFile = "";
    int line = 0;
    int column = 0;
};

struct ClassMethod {
    std::string name;
    std::string declaringClass = "";
    bool isStatic = false;
    bool isPrivate = false;
    bool isProtected = false;
    bool isNative = false;
    TzdFFIAdapter::WrapperFunc nativeWrapper;
    bool isAbstract = false;
    bool isAnnotation = false;
    bool isVararg = false;
    std::vector<std::string> params;
    std::vector<std::string> paramTypes;
    std::string returnType = "";
    void (*jittedPtr)(void*, void*) = nullptr;
    TzdLangParser::BlockContext* body = nullptr;

    std::vector<std::string> annotations;

    std::string sourceFile = "";
    int line = 0;
    int column = 0;

    struct TzdValue* templateVal = nullptr;
};

class TzdClassDef {
public:
    std::string name;
    std::string fullName;
    std::string packageName;
    std::string simpleName;

    std::string parentName;
    std::vector<TzdClassDef*> derivedClasses;
    bool isAnnotation = false;
    bool isEnum = false;

    std::unordered_map<std::string, struct ClassField> fields;
    std::unordered_map<std::string, struct ClassMethod> methods;
    std::unordered_map<std::string, std::vector<struct ClassMethod>> methodOverloads;
    std::unordered_map<std::string, struct TzdValue> staticValues;
    std::vector<ClassConstructor> constructors;
    std::vector<std::string> annotations;

    std::vector<std::pair<std::string, int>> fieldIndices;
    std::vector<TzdValue> defaultFieldValues;

    // 【性能优化核心】：类注册时预先展平构建的默认字段模板，实例化时 O(1) 拷贝
    std::unordered_map<std::string, TzdValue> defaultFieldsTemplate;

    // 【vtable 优化】：方法索引表，消除字符串查找
    std::vector<ClassMethod*> methodTable;           // methodIndex → ClassMethod*
    std::unordered_map<std::string, int> methodIndexMap; // methodName → methodIndex
    int nextMethodIndex = 0;

    bool isSubclassOf(const std::string& baseName) const;
    static bool canAccessMember(bool isPrivate, bool isProtected, const TzdClassDef* declCls, const TzdClassDef* callerCls);

    // 【vtable 优化】：字段名 → 索引的快速查找
    std::unordered_map<std::string, int> fieldNameToIndex; // fieldName → fieldValues index
    enum class CompactSlotKind : uint8_t { DOUBLE = 0, INT64 = 1, BOOL = 2, VAL_PTR = 3 };
    std::vector<uint8_t> compactSlotKinds;

    // 【类型ID】：用于 inline cache 的类型检查
    uint32_t typeId = 0;
    TzdDispatchTable tzdDispatch;

    ClassConstructor* findConstructor(size_t argCount);
    const ClassConstructor* findConstructor(size_t argCount) const;

    TzdClassDef(const std::string& fqn);
    virtual ~TzdClassDef();

    bool isSubclassOf(const std::string& targetParentName);
    void getAllSubclasses(std::vector<TzdClassDef*>& outSubclasses);

    void addMethod(const struct ClassMethod& method);
    struct ClassMethod* findMethod(const std::string& methodName);
    struct ClassMethod* findMethod(const std::string& methodName, size_t argCount);
    struct ClassField* findField(const std::string& fieldName);
    struct TzdValue* findStaticValue(const std::string& fieldName);

    // 【vtable 优化】：注册方法到索引表
    int registerMethodIndex(const std::string& methodName);
    int getMethodIndex(const std::string& methodName) const;
    ClassMethod* getMethodByIndex(int index) const;

    // 【flat field 优化】：注册字段到索引表
    void rebuildFieldIndexMap();
    int getFieldIndex(const std::string& fieldName) const;
};

class TzdInstance {
public:
    static constexpr uint32_t FLAG_COMPACT_NUMERIC = 1u;
    static constexpr uint32_t FLAG_COMPACT_MIXED   = 2u;

    // Compact 16-byte header (must remain at offsets 0, 8, 12 for JIT inline arena & GEP access)
    TzdClassDef* definition;
    mutable std::atomic<int> refCount{ 0 };
    uint32_t instanceFlags{ 0 };

    inline bool isCompactNumeric() const { return (instanceFlags & FLAG_COMPACT_NUMERIC) != 0; }
    inline bool isCompactMixed() const { return (instanceFlags & FLAG_COMPACT_MIXED) != 0; }
    inline bool isCompactLayout() const { return (instanceFlags & (FLAG_COMPACT_NUMERIC | FLAG_COMPACT_MIXED)) != 0; }
    inline double* compactDoubles() { return reinterpret_cast<double*>(reinterpret_cast<char*>(this) + 16); }
    inline const double* compactDoubles() const { return reinterpret_cast<const double*>(reinterpret_cast<const char*>(this) + 16); }
    inline uint64_t* compactSlots() { return reinterpret_cast<uint64_t*>(reinterpret_cast<char*>(this) + 16); }
    inline const uint64_t* compactSlots() const { return reinterpret_cast<const uint64_t*>(reinterpret_cast<const char*>(this) + 16); }
    struct TzdValue getCompactSlotAsValue(int index) const;
    void setCompactSlotFromValue(int index, const struct TzdValue& val);

    std::vector<struct TzdValue> fieldValues;

    // 动态压缩 (Dynamic Compression)
    struct CompressedData;

    bool isCompressed() const { return !isCompactLayout() && m_isCompressed; }
    size_t compress();
    void decompress();
    inline void ensureDecompressed() {
        if (isCompressed()) decompress();
    }
    void clearCompression();
    size_t getCompressedMemoryBytes() const;
    CompressedData* getCompressedData() const { return m_compressed; }
    void gcMarkCompressedFields(const std::function<void(const struct TzdValue&)>& marker) const;

private:
    bool m_isCompressed = false;
    CompressedData* m_compressed = nullptr;

public:
    static TzdInstance* create(TzdClassDef* def);
    static void recycle(TzdInstance* inst);

    // 侵入式引用计数：TzdValue 拷贝时 retain，析构/覆盖时 release；归 0 自删。
    // refCount < 0 表示 Arena/永生对象，零原子操作开销！
    inline void retain() const {
        if (refCount.load(std::memory_order_relaxed) < 0) return;
        refCount.fetch_add(1, std::memory_order_relaxed);
    }
    inline void release() const {
        if (refCount.load(std::memory_order_relaxed) < 0) return;
        int prev = refCount.fetch_sub(1, std::memory_order_acq_rel);
        if (prev == 1) recycle(const_cast<TzdInstance*>(this));
    }

    void* operator new(size_t size);
    void* operator new(size_t, void* ptr) noexcept { return ptr; }
    void operator delete(void* ptr);
    void operator delete(void*, void*) noexcept {}

    // 【GC 三色标记】：White=0 (未标记), Gray=1 (待扫描), Black=2 (已完成)
    enum class GCColor : uint8_t { White = 0, Gray = 1, Black = 2 };
    mutable std::atomic<uint8_t> gcColor{ 0 };
    inline void gcMarkGray() const { gcColor.store((uint8_t)GCColor::Gray, std::memory_order_relaxed); }
    inline void gcMarkBlack() const { gcColor.store((uint8_t)GCColor::Black, std::memory_order_relaxed); }
    inline void gcClearMark() const { gcColor.store((uint8_t)GCColor::White, std::memory_order_relaxed); }
    inline bool gcIsMarked() const { return gcColor.load(std::memory_order_relaxed) != (uint8_t)GCColor::White; }
    inline bool gcIsGray() const { return gcColor.load(std::memory_order_relaxed) == (uint8_t)GCColor::Gray; }
    inline GCColor gcGetColor() const { return (GCColor)gcColor.load(std::memory_order_relaxed); }

    // 【GC 分代】：Young=0, Survivor=1, Tenured=2
    enum class Gen : uint8_t { Young = 0, Survivor = 1, Tenured = 2 };
    mutable std::atomic<uint8_t> gcGeneration{ 0 };
    inline Gen gcGetGeneration() const { return (Gen)gcGeneration.load(std::memory_order_relaxed); }
    inline void gcSetGeneration(Gen g) const { gcGeneration.store((uint8_t)g, std::memory_order_relaxed); }

    TzdInstance(TzdClassDef* def);
    ~TzdInstance();

    struct TzdValue getMember(const std::string& name);
    struct TzdValue getMember(TzdSelector selector, const std::string& name = "");
    struct TzdValue* getMemberPtr(TzdSelector selector);
    struct TzdValue* getMemberPtr(const std::string& name);
    void setMember(TzdSelector selector, const struct TzdValue& val);
    void setMember(TzdSelector selector, const std::string& name, const struct TzdValue& val);
    void setMember(const std::string& name, const struct TzdValue& val);

    // 【flat field 优化】：直接索引访问，O(1) 无字符串查找 (定义在 .cpp 中)
    struct TzdValue* getMemberPtrByIndex(int index);
    struct TzdValue getMemberByIndex(int index);
    void setMemberByIndex(int index, const struct TzdValue& val);
};

class TzdOopManager {
private:
    static std::unordered_map<std::string, TzdClassDef*> classMap;
    static std::unordered_map<std::string, std::vector<TzdClassDef*>> simpleNameCache;

public:
    static void registerClass(TzdClassDef* cls);
    static void unregisterClass(const std::string& name);
    static TzdClassDef* getClass(const std::string& name);
    static const std::unordered_map<std::string, TzdClassDef*>& getClasses() { return classMap; }
    static std::vector<TzdClassDef*> getSubclassesOf(const std::string& parentName);
    static bool isInstanceOf(TzdInstance* obj, const std::string& typeName);
};
