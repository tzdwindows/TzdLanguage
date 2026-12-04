#include "../Res/TzdStrings.h"
#include "TzdOop.h"
#include "TzdInterpreter.h"
#include "TzdGC.h"
#include "src/TzdDynamicCompressor.h"
#include <mutex>

static std::unordered_map<std::string, TzdSelector> s_nameToSelector;
static std::vector<std::string> s_selectorToName = { "" }; // index 0 is reserved
static std::mutex s_selectorMutex;

TzdSelector tzdInternSelector(const std::string& name) {
    if (name.empty()) return 0;
    std::lock_guard<std::mutex> lock(s_selectorMutex);
    auto it = s_nameToSelector.find(name);
    if (it != s_nameToSelector.end()) return it->second;
    TzdSelector sel = static_cast<TzdSelector>(s_selectorToName.size());
    s_selectorToName.push_back(name);
    s_nameToSelector[name] = sel;
    return sel;
}

std::string tzdGetSelectorName(TzdSelector selector) {
    std::lock_guard<std::mutex> lock(s_selectorMutex);
    if (selector > 0 && selector < (TzdSelector)s_selectorToName.size()) {
        return s_selectorToName[selector];
    }
    return "";
}

std::unordered_map<std::string, TzdClassDef*> TzdOopManager::classMap;
std::unordered_map<std::string, std::vector<TzdClassDef*>> TzdOopManager::simpleNameCache;

void TzdClassDef::addMethod(const ClassMethod& method) {
    auto& overloads = methodOverloads[method.name];
    bool replaced = false;
    for (auto& existing : overloads) {
        if (existing.isVararg == method.isVararg && existing.params.size() == method.params.size()) {
            existing = method;
            replaced = true;
            break;
        }
    }
    if (!replaced) {
        overloads.push_back(method);
    }

    auto mIt = methods.find(method.name);
    if (mIt == methods.end() ||
        (mIt->second.isVararg == method.isVararg && mIt->second.params.size() == method.params.size())) {
        methods[method.name] = method;
    }
}

// 【性能优化】：废弃基于 Map 的缓存，对 1-3 层的继承树直接迭代查表最快 (无需字符串哈希插入开销)
ClassMethod* TzdClassDef::findMethod(const std::string& methodName) {
    TzdClassDef* cur = this;
    while (cur) {
        auto ovIt = cur->methodOverloads.find(methodName);
        if (ovIt != cur->methodOverloads.end() && !ovIt->second.empty()) {
            return &ovIt->second.front();
        }
        auto it = cur->methods.find(methodName);
        if (it != cur->methods.end()) return &it->second;
        if (cur->parentName.empty()) break;
        cur = TzdOopManager::getClass(cur->parentName);
    }
    return nullptr;
}

ClassMethod* TzdClassDef::findMethod(const std::string& methodName, size_t argCount) {
    TzdClassDef* cur = this;
    while (cur) {
        auto ovIt = cur->methodOverloads.find(methodName);
        if (ovIt != cur->methodOverloads.end() && !ovIt->second.empty()) {
            for (auto& m : ovIt->second) {
                if (!m.isVararg && m.params.size() == argCount) {
                    return &m;
                }
            }
            for (auto& m : ovIt->second) {
                if (m.isVararg) {
                    size_t minArgs = m.params.empty() ? 0 : (m.params.size() - 1);
                    if (argCount >= minArgs) return &m;
                }
            }
        }
        auto it = cur->methods.find(methodName);
        if (it != cur->methods.end()) {
            if ((!it->second.isVararg && it->second.params.size() == argCount) || it->second.isVararg) {
                return &it->second;
            }
        }
        if (cur->parentName.empty()) break;
        cur = TzdOopManager::getClass(cur->parentName);
    }
    return findMethod(methodName);
}

ClassField* TzdClassDef::findField(const std::string& fieldName) {
    TzdClassDef* cur = this;
    while (cur) {
        auto it = cur->fields.find(fieldName);
        if (it != cur->fields.end()) return &it->second;
        if (cur->parentName.empty()) break;
        cur = TzdOopManager::getClass(cur->parentName);
    }
    return nullptr;
}

TzdValue* TzdClassDef::findStaticValue(const std::string& fieldName) {
    TzdClassDef* cur = this;
    while (cur) {
        auto it = cur->staticValues.find(fieldName);
        if (it != cur->staticValues.end()) return &it->second;
        if (cur->parentName.empty()) break;
        cur = TzdOopManager::getClass(cur->parentName);
    }
    return nullptr;
}

ClassConstructor* TzdClassDef::findConstructor(size_t argCount) {
    ClassConstructor* found = nullptr;
    for (auto& c : constructors) {
        if (!c.isVararg && (size_t)c.paramCount == argCount) {
            if (found) return nullptr;
            found = &c;
        }
    }
    if (found) return found;
    for (auto& c : constructors) {
        if (c.isVararg && argCount >= (size_t)(c.paramCount > 0 ? c.paramCount - 1 : 0)) {
            if (found) return nullptr;
            found = &c;
        }
    }
    return found;
}

const ClassConstructor* TzdClassDef::findConstructor(size_t argCount) const {
    const ClassConstructor* found = nullptr;
    for (const auto& c : constructors) {
        if (!c.isVararg && (size_t)c.paramCount == argCount) {
            if (found) return nullptr;
            found = &c;
        }
    }
    if (found) return found;
    for (const auto& c : constructors) {
        if (c.isVararg && argCount >= (size_t)(c.paramCount > 0 ? c.paramCount - 1 : 0)) {
            if (found) return nullptr;
            found = &c;
        }
    }
    return found;
}

TzdClassDef::TzdClassDef(const std::string& fqn) : fullName(fqn) {
    size_t lastDot = fqn.rfind('.');
    if (lastDot != std::string::npos) {
        packageName = fqn.substr(0, lastDot);
        simpleName = fqn.substr(lastDot + 1);
    }
    else {
        packageName = "";
        simpleName = fqn;
    }
}

struct TzdInstancePool {
    static constexpr size_t POOL_CAP = 16384;
    TzdInstance* slots[POOL_CAP];
    size_t count = 0;

    inline TzdInstance* get(TzdClassDef* def) {
        if (count > 0) {
            TzdInstance* inst = slots[--count];
            inst->definition = def;
            inst->refCount.store(0, std::memory_order_relaxed);
            inst->clearCompression();
            if (def) {
                const size_t n = def->defaultFieldValues.size();
                if (inst->fieldValues.size() != n) {
                    inst->fieldValues.resize(n);
                }
                for (size_t i = 0; i < n; ++i) {
                    const TzdValue& src = def->defaultFieldValues[i];
                    TzdValue& dst = inst->fieldValues[i];
                    if (src.type <= TzdValue::DOUBLE && !src.instanceVal && !src.extra && !src.ptrVal &&
                        dst.type <= TzdValue::DOUBLE && !dst.instanceVal && !dst.extra && !dst.ptrVal) {
                        dst.type = src.type;
                        dst.dVal = src.dVal;
                        dst.lVal = src.lVal;
                        dst.ulVal = src.ulVal;
                        dst.bVal = src.bVal;
                    } else {
                        dst = src;
                    }
                }
            } else {
                inst->fieldValues.clear();
            }
            return inst;
        }
        return new TzdInstance(def);
    }

    inline void put(TzdInstance* inst) {
        if (!inst) return;
        inst->clearCompression();
        inst->definition = nullptr;
        if (count < POOL_CAP) {
            for (auto& fv : inst->fieldValues) {
                if (fv.type <= TzdValue::DOUBLE && !fv.instanceVal && !fv.extra && !fv.ptrVal) {
                    fv.type = TzdValue::NONE;
                } else {
                    fv = TzdValue();
                }
            }
            slots[count++] = inst;
        } else {
            inst->fieldValues.clear();
            delete inst;
        }
    }
};

static thread_local TzdInstancePool s_instancePool;

TzdInstance* TzdInstance::create(TzdClassDef* def) {
    return s_instancePool.get(def);
}

extern void tzdOnRecycleByteBuffer(TzdInstance* inst);

void TzdInstance::recycle(TzdInstance* inst) {
    if (!inst) return;
    if (inst->definition && inst->definition->name == "ByteBuffer") {
        tzdOnRecycleByteBuffer(inst);
    }
    s_instancePool.put(inst);
}

void* TzdInstance::operator new(size_t size) {
    return std::malloc(size);
}

void TzdInstance::operator delete(void* ptr) {
    std::free(ptr);
}

// 【性能优化】：实例化对象时，直接拷贝已在类注册时展平计算好的默认字段模板，无需任何遍历
TzdInstance::TzdInstance(TzdClassDef* def) : definition(def) {
    if (def) {
        fieldValues = def->defaultFieldValues;
    }
    // Register with GC for mark-and-sweep tracking only if enabled
    if (TzdGarbageCollector::getInstance().isEnabled()) {
        TzdGarbageCollector::getInstance().registerInstance(this);
    }
}

enum class PackedFieldKind : uint8_t {
    EMPTY = 0,
    INT64,
    DOUBLE,
    BOOL,
    PTR_RAW,
    INSTANCE,
    STR_INLINE,  // length <= 11 bytes stored directly in-place! No heap allocation!
    STR_HEAP,    // const std::string* (interned in string pool)
    COMPLEX_BOX  // TzdValue*
};

#pragma pack(push, 1)
struct TzdPackedField {
    uint16_t index;       // 2 bytes: field index
    PackedFieldKind kind; // 1 byte: tag
    uint8_t subType;      // 1 byte: original ValueType
    union {
        int64_t iVal;
        double dVal;
        bool bVal;
        void* ptrVal;
        struct {
            uint8_t len;
            char buf[11];
        } strInline;
        const std::string* strHeap;
        TzdValue* complexVal;
    } payload;            // 12 bytes
};
#pragma pack(pop)
static_assert(sizeof(TzdPackedField) == 16, "TzdPackedField must be exactly 16 bytes for theoretical limit packing");

static inline void packTzdValue(uint16_t index, TzdValue&& val, TzdPackedField& out) {
    out.index = index;
    out.subType = (uint8_t)val.type;
    switch (val.type) {
    case TzdValue::INT: case TzdValue::LONG: case TzdValue::SHORT: case TzdValue::SBYTE:
    case TzdValue::BYTE: case TzdValue::UINT: case TzdValue::ULONG: case TzdValue::USHORT:
    case TzdValue::ENUM_VAL:
        out.kind = PackedFieldKind::INT64;
        out.payload.iVal = val.lVal;
        break;
    case TzdValue::FLOAT: case TzdValue::DOUBLE:
        out.kind = PackedFieldKind::DOUBLE;
        out.payload.dVal = val.dVal;
        break;
    case TzdValue::BOOL:
        out.kind = PackedFieldKind::BOOL;
        out.payload.bVal = val.bVal;
        break;
    case TzdValue::POINTER:
        out.kind = PackedFieldKind::PTR_RAW;
        out.payload.ptrVal = val.ptrVal;
        break;
    case TzdValue::INSTANCE:
        out.kind = PackedFieldKind::INSTANCE;
        out.payload.ptrVal = val.instanceVal;
        val.instanceVal = nullptr; // Take ownership without releasing ref
        break;
    case TzdValue::STRING:
        if (val.sVal.size() <= 11) {
            out.kind = PackedFieldKind::STR_INLINE;
            out.payload.strInline.len = (uint8_t)val.sVal.size();
            if (!val.sVal.empty()) {
                memcpy(out.payload.strInline.buf, val.sVal.data(), val.sVal.size());
            }
        } else {
            out.kind = PackedFieldKind::STR_HEAP;
            out.payload.strHeap = TzdDynamicCompressor::instance().internString(val.sVal);
        }
        break;
    default:
        out.kind = PackedFieldKind::COMPLEX_BOX;
        out.payload.complexVal = new TzdValue(std::move(val));
        break;
    }
}

static inline void unpackTzdValue(const TzdPackedField& pf, TzdValue& out) {
    out.type = (TzdValue::Type)pf.subType;
    switch (pf.kind) {
    case PackedFieldKind::INT64:
        out.lVal = pf.payload.iVal;
        out.dVal = (double)pf.payload.iVal;
        break;
    case PackedFieldKind::DOUBLE:
        out.dVal = pf.payload.dVal;
        break;
    case PackedFieldKind::BOOL:
        out.bVal = pf.payload.bVal;
        break;
    case PackedFieldKind::PTR_RAW:
        out.ptrVal = pf.payload.ptrVal;
        break;
    case PackedFieldKind::INSTANCE:
        out.instanceVal = (TzdInstance*)pf.payload.ptrVal;
        if (out.instanceVal) out.instanceVal->retain();
        break;
    case PackedFieldKind::STR_INLINE:
        out.sVal.assign(pf.payload.strInline.buf, pf.payload.strInline.len);
        break;
    case PackedFieldKind::STR_HEAP:
        if (pf.payload.strHeap) out.sVal = *pf.payload.strHeap;
        break;
    case PackedFieldKind::COMPLEX_BOX:
        if (pf.payload.complexVal) out = *pf.payload.complexVal;
        break;
    default:
        out.type = TzdValue::NONE;
        break;
    }
}

static inline void cleanupPackedField(TzdPackedField& pf) {
    if (pf.kind == PackedFieldKind::COMPLEX_BOX) {
        delete pf.payload.complexVal;
        pf.payload.complexVal = nullptr;
    } else if (pf.kind == PackedFieldKind::INSTANCE) {
        if (pf.payload.ptrVal) {
            ((TzdInstance*)pf.payload.ptrVal)->release();
            pf.payload.ptrVal = nullptr;
        }
    }
    pf.kind = PackedFieldKind::EMPTY;
}

struct TzdInstance::CompressedData {
    std::vector<TzdPackedField> fields;

    ~CompressedData() {
        for (auto& f : fields) {
            cleanupPackedField(f);
        }
        fields.clear();
    }
};

TzdInstance::~TzdInstance() {
    clearCompression();
    // Unregister from GC only if enabled
    if (TzdGarbageCollector::getInstance().isEnabled()) {
        TzdGarbageCollector::getInstance().unregisterInstance(this);
    }
}

void TzdInstance::clearCompression() {
    if (m_compressed) {
        delete m_compressed;
        m_compressed = nullptr;
    }
    m_isCompressed = false;
}

size_t TzdInstance::getCompressedMemoryBytes() const {
    if (!m_isCompressed) return 0;
    if (!m_compressed) return 0;
    size_t sz = sizeof(CompressedData) + m_compressed->fields.capacity() * sizeof(TzdPackedField);
    for (const auto& entry : m_compressed->fields) {
        if (entry.kind == PackedFieldKind::COMPLEX_BOX && entry.payload.complexVal) {
            sz += sizeof(TzdValue);
        }
    }
    return sz;
}

size_t TzdInstance::compress() {
    if (m_isCompressed) return 0;
    if (fieldValues.empty()) {
        m_isCompressed = true;
        return 0;
    }
    size_t beforeBytes = fieldValues.capacity() * sizeof(TzdValue);
    std::vector<TzdPackedField> packedFields;
    packedFields.reserve(fieldValues.size());

    for (size_t i = 0; i < fieldValues.size(); ++i) {
        bool isDefault = false;
        if (definition && i < definition->defaultFieldValues.size()) {
            const auto& defVal = definition->defaultFieldValues[i];
            if (fieldValues[i].type == defVal.type &&
                fieldValues[i].dVal == defVal.dVal &&
                fieldValues[i].lVal == defVal.lVal &&
                fieldValues[i].bVal == defVal.bVal &&
                fieldValues[i].ptrVal == defVal.ptrVal &&
                fieldValues[i].sVal == defVal.sVal) {
                isDefault = true;
            }
        } else if (fieldValues[i].type == TzdValue::NONE) {
            isDefault = true;
        }
        if (!isDefault) {
            TzdPackedField pf;
            packTzdValue((uint16_t)i, std::move(fieldValues[i]), pf);
            packedFields.push_back(pf);
        }
    }
    fieldValues.clear();
    fieldValues.shrink_to_fit();
    m_isCompressed = true;

    size_t afterBytes = 0;
    if (packedFields.empty()) {
        if (m_compressed) {
            delete m_compressed;
            m_compressed = nullptr;
        }
        afterBytes = 0; // Pure default instance occupies 0 extra heap bytes!
    } else {
        if (!m_compressed) {
            m_compressed = new CompressedData();
        } else {
            for (auto& f : m_compressed->fields) cleanupPackedField(f);
            m_compressed->fields.clear();
        }
        m_compressed->fields = std::move(packedFields);
        m_compressed->fields.shrink_to_fit();
        afterBytes = sizeof(CompressedData) + m_compressed->fields.capacity() * sizeof(TzdPackedField);
    }

    size_t saved = (beforeBytes > afterBytes) ? (beforeBytes - afterBytes) : 0;

    TzdDynamicCompressor::instance().notifyObjectCompressed(
        this,
        definition ? definition->fullName.c_str() : "Object",
        beforeBytes,
        afterBytes,
        saved,
        m_compressed ? m_compressed->fields.size() : 0
    );

    return saved;
}

void TzdInstance::decompress() {
    if (!m_isCompressed) return;
    if (definition) {
        fieldValues = definition->defaultFieldValues;
    }
    if (m_compressed) {
        for (auto& entry : m_compressed->fields) {
            if (entry.index >= fieldValues.size()) {
                fieldValues.resize(entry.index + 1);
            }
            unpackTzdValue(entry, fieldValues[entry.index]);
        }
        delete m_compressed;
        m_compressed = nullptr;
    }
    m_isCompressed = false;

    TzdDynamicCompressor::instance().notifyObjectDecompressed(
        this,
        definition ? definition->fullName.c_str() : "Object"
    );
}

void TzdInstance::gcMarkCompressedFields(const std::function<void(const struct TzdValue&)>& marker) const {
    if (!m_isCompressed || !m_compressed) return;
    for (const auto& entry : m_compressed->fields) {
        if (entry.kind == PackedFieldKind::INSTANCE && entry.payload.ptrVal) {
            TzdValue val((TzdInstance*)entry.payload.ptrVal);
            marker(val);
        } else if (entry.kind == PackedFieldKind::COMPLEX_BOX && entry.payload.complexVal) {
            marker(*entry.payload.complexVal);
        }
    }
}

TzdClassDef::~TzdClassDef() {
    for (auto& [name, m] : methods) {
        if (m.templateVal) {
            delete m.templateVal;
            m.templateVal = nullptr;
        }
    }
}


struct TzdValue TzdInstance::getMember(TzdSelector selector, const std::string& name) {
    if (selector == 0) {
        if (!name.empty()) selector = tzdInternSelector(name);
        else return TzdValue();
    }

    if (definition) {
        const TzdMemberSlot* slot = definition->tzdDispatch.find(selector);
        if (slot) {
            if (slot->fieldIndex >= 0) {
                if (isCompactLayout()) {
                    return getCompactSlotAsValue(slot->fieldIndex);
                }
                if (m_isCompressed) {
                    if (m_compressed) {
                        for (const auto& entry : m_compressed->fields) {
                            if (entry.index == (uint16_t)slot->fieldIndex) {
                                TzdValue res;
                                unpackTzdValue(entry, res);
                                return res;
                            }
                        }
                    }
                    if (definition && slot->fieldIndex < (int)definition->defaultFieldValues.size()) {
                        return definition->defaultFieldValues[slot->fieldIndex];
                    }
                    return TzdValue();
                }
                if (slot->fieldIndex < (int)fieldValues.size()) {
                    return fieldValues[slot->fieldIndex];
                }
                return TzdValue();
            }
            if (slot->method) {
                if (slot->method->templateVal) {
                    TzdValue funcVal = *(slot->method->templateVal);
                    funcVal.ensureExtra().jittedPtr = slot->method->jittedPtr;
                    funcVal.setInstance(this);
                    return funcVal;
                }
                TzdValue funcVal;
                if (slot->method->isNative) {
                    funcVal.type = TzdValue::NATIVE_FUNCTION;
                    funcVal.ensureExtra().nativeFunc = slot->method->nativeWrapper;
                } else {
                    funcVal.type = TzdValue::FUNCTION;
                    funcVal.ensureExtra().funcBody = slot->method->body;
                    funcVal.ensureExtra().params = slot->method->params;
                    funcVal.ensureExtra().paramTypes = slot->method->paramTypes;
                }
                funcVal.name = slot->method->name;
                funcVal.ensureExtra().isVararg = slot->method->isVararg;
                funcVal.ensureExtra().jittedPtr = slot->method->jittedPtr;
                funcVal.setInstance(this);
                return funcVal;
            }
            if (slot->staticValue) {
                return *slot->staticValue;
            }
        }

        // Fallback: search static value or method by name
        std::string memberName = name.empty() ? tzdGetSelectorName(selector) : name;
        if (!memberName.empty()) {
            if (TzdValue* staticVal = definition->findStaticValue(memberName)) {
                return *staticVal;
            }
            if (ClassMethod* method = definition->findMethod(memberName)) {
                if (method->templateVal) {
                    TzdValue funcVal = *(method->templateVal);
                    funcVal.ensureExtra().jittedPtr = method->jittedPtr;
                    funcVal.setInstance(this);
                    return funcVal;
                }
            }
            if (definition->findField(memberName)) {
                return TzdValue();
            }
        }
    }

    std::string errName = name.empty() ? tzdGetSelectorName(selector) : name;
    throw std::runtime_error(TzdRte::OOP_MEMBER_NOT_FOUND_PREFIX + errName + TzdRte::OOP_MEMBER_NOT_FOUND_MID + (definition ? definition->fullName : "<null>") + TzdRte::OOP_MEMBER_NOT_FOUND_SUFFIX);
}

struct TzdValue TzdInstance::getMember(const std::string& name) {
    TzdSelector sel = tzdInternSelector(name);
    return getMember(sel, name);
}

TzdValue* TzdInstance::getMemberPtr(TzdSelector selector) {
    if (!definition || selector == 0 || isCompactLayout()) return nullptr;
    if (m_isCompressed) ensureDecompressed();
    const TzdMemberSlot* slot = definition->tzdDispatch.find(selector);
    if (slot) {
        if (slot->fieldIndex >= 0 && slot->fieldIndex < (int)fieldValues.size()) {
            return &fieldValues[slot->fieldIndex];
        }
        if (slot->staticValue) {
            return slot->staticValue;
        }
    }
    return nullptr;
}

TzdValue* TzdInstance::getMemberPtr(const std::string& name) {
    TzdSelector sel = tzdInternSelector(name);
    if (TzdValue* ptr = getMemberPtr(sel)) return ptr;
    return definition ? definition->findStaticValue(name) : nullptr;
}

void TzdInstance::setMember(TzdSelector selector, const struct TzdValue& val) {
    setMember(selector, "", val);
}

std::string getTzdValueTypeName(const TzdValue& val) {
    switch (val.type) {
    case TzdValue::NONE: return "null";
    case TzdValue::INT: return "int";
    case TzdValue::LONG: return "long";
    case TzdValue::SHORT: return "short";
    case TzdValue::SBYTE: return "sbyte";
    case TzdValue::BYTE: return "byte";
    case TzdValue::UINT: return "uint";
    case TzdValue::ULONG: return "ulong";
    case TzdValue::USHORT: return "ushort";
    case TzdValue::FLOAT: return "float";
    case TzdValue::DOUBLE: return "double";
    case TzdValue::BOOL: return "bool";
    case TzdValue::STRING: return "string";
    case TzdValue::POINTER: return "ptr";
    case TzdValue::ARRAY: return "array";
    case TzdValue::MAP: return "map";
    case TzdValue::FUNCTION: case TzdValue::NATIVE_FUNCTION: return "function";
    case TzdValue::INSTANCE:
        return (val.instanceVal && val.instanceVal->definition) ? val.instanceVal->definition->fullName : "object";
    case TzdValue::CLASS_DEF:
        return val.classDefVal ? val.classDefVal->fullName : "class";
    case TzdValue::BIGINT: return "BigInt";
    case TzdValue::RATIONAL: return "Rational";
    case TzdValue::BIGFLOAT: return "BigFloat";
    case TzdValue::TENSOR: return "Tensor";
    case TzdValue::FUTURE: return "future";
    case TzdValue::ANY_REF: return "any";
    case TzdValue::ERROR_VAL: return "error";
    case TzdValue::ENUM_VAL: return "enum";
    default: return "unknown";
    }
}

bool isTzdValueCompatibleWithType(const std::string& expectedType, const TzdValue& val, TzdValue* outConverted) {
    if (outConverted) *outConverted = val;
    if (expectedType.empty() || expectedType == "var" || expectedType == "auto" ||
        expectedType == "any" || expectedType == "object") {
        return true;
    }

    // 1. Integer types
    if (expectedType == "int" || expectedType == "i32" || expectedType == "long" || expectedType == "i64" ||
        expectedType == "short" || expectedType == "byte" || expectedType == "u8" || expectedType == "sbyte" ||
        expectedType == "uint" || expectedType == "ulong" || expectedType == "ushort") {
        if (val.type >= TzdValue::SBYTE && val.type <= TzdValue::ULONG) {
            if (outConverted) {
                outConverted->dVal = (double)val.lVal;
                outConverted->lVal = val.lVal;
            }
            return true;
        }
        if (val.type == TzdValue::DOUBLE || val.type == TzdValue::FLOAT) {
            if (outConverted) {
                outConverted->type = (expectedType == "long" || expectedType == "i64" || expectedType == "ulong") ? TzdValue::LONG : TzdValue::INT;
                outConverted->lVal = (long long)val.dVal;
                outConverted->dVal = (double)outConverted->lVal;
            }
            return true;
        }
        if (val.type == TzdValue::BIGINT) {
            if (outConverted) {
                try {
                    long long parsed = std::stoll(val.sVal);
                    if (expectedType == "int" || expectedType == "i32") {
                        if (parsed >= INT32_MIN && parsed <= INT32_MAX) {
                            outConverted->type = TzdValue::INT;
                            outConverted->lVal = parsed;
                            outConverted->dVal = (double)parsed;
                        } else {
                            *outConverted = val;
                        }
                    } else {
                        outConverted->type = TzdValue::LONG;
                        outConverted->lVal = parsed;
                        outConverted->dVal = (double)parsed;
                    }
                } catch (...) {
                    *outConverted = val;
                }
            }
            return true;
        }
        return false;
    }

    // 2. Floating-point types
    if (expectedType == "float" || expectedType == "double") {
        if (val.type == TzdValue::FLOAT || val.type == TzdValue::DOUBLE) {
            if (outConverted) {
                outConverted->lVal = (long long)val.dVal;
            }
            return true;
        }
        if (val.type >= TzdValue::SBYTE && val.type <= TzdValue::ULONG) {
            if (outConverted) {
                outConverted->type = (expectedType == "float") ? TzdValue::FLOAT : TzdValue::DOUBLE;
                outConverted->dVal = (double)val.lVal;
                outConverted->lVal = val.lVal;
            }
            return true;
        }
        if (val.type == TzdValue::BIGINT || val.type == TzdValue::BIGFLOAT) {
            if (outConverted) {
                try {
                    outConverted->dVal = std::stod(val.sVal);
                    outConverted->lVal = (long long)outConverted->dVal;
                } catch (...) {
                    outConverted->dVal = std::numeric_limits<double>::infinity();
                }
                outConverted->type = (expectedType == "float") ? TzdValue::FLOAT : TzdValue::DOUBLE;
            }
            return true;
        }
        return false;
    }

    // 2.1 BigInt
    if (expectedType == "BigInt" || expectedType == "bigint") {
        if (val.type == TzdValue::INSTANCE && val.instanceVal && val.instanceVal->definition &&
            (val.instanceVal->definition->fullName == "BigInt" || val.instanceVal->definition->simpleName == "BigInt" ||
             val.instanceVal->definition->fullName == "math.BigInt")) {
            if (outConverted) *outConverted = val;
            return true;
        }
        if (val.type == TzdValue::BIGINT) {
            if (outConverted) *outConverted = val;
            return true;
        }
        if (val.type >= TzdValue::SBYTE && val.type <= TzdValue::ULONG) {
            if (outConverted) {
                *outConverted = val;
                outConverted->type = TzdValue::BIGINT;
                outConverted->sVal = std::to_string(val.lVal);
            }
            return true;
        }
        if (val.type == TzdValue::STRING) {
            if (outConverted) {
                *outConverted = val;
                outConverted->type = TzdValue::BIGINT;
            }
            return true;
        }
        if (val.type == TzdValue::DOUBLE || val.type == TzdValue::FLOAT) {
            if (outConverted) {
                *outConverted = val;
                outConverted->type = TzdValue::BIGINT;
                outConverted->sVal = std::to_string((long long)val.dVal);
            }
            return true;
        }
        return false;
    }

    // 2.2 Rational
    if (expectedType == "Rational" || expectedType == "rational") {
        if (val.type == TzdValue::INSTANCE && val.instanceVal && val.instanceVal->definition &&
            (val.instanceVal->definition->fullName == "Rational" || val.instanceVal->definition->simpleName == "Rational" ||
             val.instanceVal->definition->fullName == "math.Rational")) {
            if (outConverted) *outConverted = val;
            return true;
        }
        if (val.type == TzdValue::RATIONAL) {
            if (outConverted) *outConverted = val;
            return true;
        }
        if (val.type == TzdValue::BIGINT) {
            if (outConverted) {
                *outConverted = val;
                outConverted->type = TzdValue::RATIONAL;
                outConverted->sVal = val.sVal + "/1";
            }
            return true;
        }
        if (val.type >= TzdValue::SBYTE && val.type <= TzdValue::ULONG) {
            if (outConverted) {
                *outConverted = val;
                outConverted->type = TzdValue::RATIONAL;
                outConverted->sVal = std::to_string(val.lVal) + "/1";
            }
            return true;
        }
        return false;
    }

    // 2.3 BigFloat
    if (expectedType == "BigFloat" || expectedType == "bigfloat") {
        if (val.type == TzdValue::INSTANCE && val.instanceVal && val.instanceVal->definition &&
            (val.instanceVal->definition->fullName == "BigFloat" || val.instanceVal->definition->simpleName == "BigFloat" ||
             val.instanceVal->definition->fullName == "math.BigFloat")) {
            if (outConverted) *outConverted = val;
            return true;
        }
        if (val.type == TzdValue::BIGFLOAT) {
            if (outConverted) *outConverted = val;
            return true;
        }
        if (val.type == TzdValue::BIGINT || val.type == TzdValue::STRING) {
            if (outConverted) {
                *outConverted = val;
                outConverted->type = TzdValue::BIGFLOAT;
            }
            return true;
        }
        if (val.type == TzdValue::DOUBLE || val.type == TzdValue::FLOAT) {
            if (outConverted) {
                *outConverted = val;
                outConverted->type = TzdValue::BIGFLOAT;
                outConverted->sVal = std::to_string(val.dVal);
            }
            return true;
        }
        if (val.type >= TzdValue::SBYTE && val.type <= TzdValue::ULONG) {
            if (outConverted) {
                *outConverted = val;
                outConverted->type = TzdValue::BIGFLOAT;
                outConverted->sVal = std::to_string(val.lVal);
            }
            return true;
        }
        return false;
    }

    // 3. String
    if (expectedType == "string") {
        return val.type == TzdValue::STRING || val.type == TzdValue::NONE;
    }

    // 4. Bool
    if (expectedType == "bool") {
        return val.type == TzdValue::BOOL;
    }

    // 5. Pointer / Reference
    if (expectedType == "ptr" || expectedType == "pointer" || expectedType == "hwnd" || expectedType == "void") {
        if (val.type == TzdValue::POINTER || val.type == TzdValue::NONE ||
            val.type == TzdValue::INSTANCE || val.type == TzdValue::MAP ||
            val.type == TzdValue::ARRAY || val.type == TzdValue::TENSOR ||
            val.type == TzdValue::FUNCTION || val.type == TzdValue::NATIVE_FUNCTION) {
            return true;
        }
        if (val.type >= TzdValue::SBYTE && val.type <= TzdValue::ULONG) {
            if (outConverted) {
                outConverted->type = TzdValue::POINTER;
                outConverted->ptrVal = (void*)(uintptr_t)val.ulVal;
            }
            return true;
        }
        return false;
    }

    // 6. Function
    if (expectedType == "function" || expectedType == "fn") {
        return val.type == TzdValue::FUNCTION || val.type == TzdValue::NATIVE_FUNCTION || val.type == TzdValue::NONE;
    }

    // 7. Array
    if (expectedType == "array" || expectedType.find("[]") != std::string::npos) {
        return val.type == TzdValue::ARRAY || val.type == TzdValue::NONE;
    }

    // 8. Map
    if (expectedType == "map") {
        return val.type == TzdValue::MAP || val.type == TzdValue::NONE;
    }

    // 9. Class / OOP instance
    if (val.type == TzdValue::NONE) {
        return true;
    }
    if (val.type == TzdValue::INSTANCE && val.instanceVal && val.instanceVal->definition) {
        return val.instanceVal->definition->fullName == expectedType ||
               val.instanceVal->definition->simpleName == expectedType ||
               val.instanceVal->definition->isSubclassOf(expectedType);
    }
    if (val.type == TzdValue::CLASS_DEF && val.classDefVal) {
        return val.classDefVal->fullName == expectedType || val.classDefVal->simpleName == expectedType;
    }

    return false;
}

void TzdInstance::setMember(TzdSelector selector, const std::string& name, const struct TzdValue& val) {
    if (!definition) throw std::runtime_error("Instance definition is null");
    if (!isCompactLayout() && m_isCompressed) ensureDecompressed();
    if (selector == 0) {
        if (!name.empty()) selector = tzdInternSelector(name);
    }

    std::string memberName = name.empty() ? tzdGetSelectorName(selector) : name;
    ClassField* field = !memberName.empty() ? definition->findField(memberName) : nullptr;

    TzdValue finalVal = val;
    if (field && !field->type.empty() && field->type != "var" && field->type != "any" && field->type != "auto") {
        if (!isTzdValueCompatibleWithType(field->type, val, &finalVal)) {
            throw std::runtime_error("类型不匹配: 无法将 " + getTzdValueTypeName(val) + " 类型的值赋给 " + field->type + " 类型的成员 '" + memberName + "' (位于类 " + definition->fullName + " 中)");
        }
    }

    if (selector != 0) {
        const TzdMemberSlot* slot = definition->tzdDispatch.find(selector);
        if (slot) {
            if (slot->fieldIndex >= 0) {
                if (isCompactLayout()) {
                    setCompactSlotFromValue(slot->fieldIndex, finalVal);
                    return;
                }
                if (slot->fieldIndex < (int)fieldValues.size()) {
                    TzdGarbageCollector::getInstance().writeBarrier(this, &fieldValues[slot->fieldIndex], fieldValues[slot->fieldIndex]);
                    fieldValues[slot->fieldIndex] = finalVal;
                    return;
                }
            }
            if (slot->staticValue) {
                *slot->staticValue = finalVal;
                return;
            }
        }
    }

    if (!memberName.empty()) {
        if (TzdValue* staticVal = definition->findStaticValue(memberName)) {
            *staticVal = finalVal;
            return;
        }
    }
    throw std::runtime_error(TzdRte::OOP_ASSIGN_NOT_FOUND_PREFIX + memberName + TzdRte::OOP_ASSIGN_NOT_FOUND_MID + definition->fullName + ")");
}

void TzdInstance::setMember(const std::string& name, const struct TzdValue& val) {
    TzdSelector sel = tzdInternSelector(name);
    setMember(sel, name, val);
}


void injectNativeMethod(TzdClassDef* cls, const std::string& name, TzdValue::NativeFuncType func) {
    ClassMethod m;
    m.name = name;
    m.isNative = true;
    m.nativeWrapper = func;
    cls->methods[name] = m;
}

void TzdOopManager::registerClass(TzdClassDef* cls) {
    if (classMap.count(cls->fullName)) {
        throw std::runtime_error(TzdRte::CLASS_REDEFINED_PREFIX + cls->fullName + TzdRte::CLASS_REDEFINED_SUFFIX);
    }

    injectNativeMethod(cls, "getClassName", [cls](auto args) { return TzdValue(cls->fullName); });
    injectNativeMethod(cls, "getParentName", [cls](auto args) {
        return TzdValue(cls->parentName.empty() ? "" : cls->parentName);
        });
    injectNativeMethod(cls, "getFields", [cls](auto args) {
        std::vector<TzdValue> fieldNames;
        for (auto const& [name, field] : cls->fields) {
            fieldNames.push_back(TzdValue(name));
        }
        return TzdValue(fieldNames);
        });
    injectNativeMethod(cls, "getMethods", [cls](auto args) {
        std::vector<TzdValue> methodNames;
        for (auto const& [name, method] : cls->methods) {
            methodNames.push_back(TzdValue(name));
        }
        return TzdValue(methodNames);
        });
    injectNativeMethod(cls, "isSubclassOf", [cls](auto args) {
        if (args.empty() || args[0].type != TzdValue::STRING) return TzdValue(false);
        return TzdValue(cls->isSubclassOf(args[0].sVal));
        });

    // =========================================================================
    // 【核心性能优化步骤 1】在注册阶段就把类的默认字段模板预先构建好，省去实例化时的遍历
    // =========================================================================
    std::vector<TzdClassDef*> hierarchy;
    TzdClassDef* cur = cls;
    while (cur) {
        hierarchy.insert(hierarchy.begin(), cur);
        if (cur->parentName.empty()) break;
        std::string pName = cur->parentName;
        cur = TzdOopManager::getClass(pName);
        if (!cur) {
            throw std::runtime_error("找不到父类/基类定义: '" + pName + "'");
        }
    }

    auto makeDefaultValForField = [](const ClassField& field) -> TzdValue {
        const std::string& t = field.type;
        if (t == "int" || t == "i32") return TzdValue((int)0);
        if (t == "byte" || t == "u8") return TzdValue((unsigned char)0);
        if (t == "ptr" || t == "pointer" || t == "hwnd") return TzdValue((void*)nullptr);
        if (t == "ulong" || t == "u64") return TzdValue(0ULL);
        if (t == "float" || t == "double") return TzdValue(0.0);
        if (t == "bool") return TzdValue(false);
        if (t == "string") return TzdValue("");
        if (t.find("[]") != std::string::npos) return TzdValue(std::vector<TzdValue>{});
        if (t == "map") return TzdValue(std::unordered_map<std::string, TzdValue>{});
        return TzdValue();
    };

    if (!cls->fieldIndices.empty()) {
        std::sort(cls->fieldIndices.begin(), cls->fieldIndices.end(),
                  [](const auto& a, const auto& b) { return a.second < b.second; });
        cls->defaultFieldValues.clear();
        cls->defaultFieldValues.reserve(cls->fieldIndices.size());
        for (const auto& [fname, fidx] : cls->fieldIndices) {
            (void)fidx;
            ClassField* fld = cls->findField(fname);
            cls->defaultFieldValues.push_back(fld ? makeDefaultValForField(*fld) : TzdValue());
        }
    } else {
        int currentFieldIndex = 0; // 字段在数组中的物理位置
        for (auto* parentCls : hierarchy) {
            for (auto const& [name, field] : parentCls->fields) {
                if (field.isStatic) continue;
                cls->fieldIndices.push_back({ name, currentFieldIndex++ });
                cls->defaultFieldValues.push_back(makeDefaultValForField(field));
            }
        }
    }

    // =========================================================================
    // 【核心性能优化步骤 2】将 Method 初始化为 Template 以避免运行期拷贝 Vector
    // =========================================================================
    for (auto& [mName, m] : cls->methods) {
        if (m.declaringClass.empty()) m.declaringClass = cls->fullName;
        m.templateVal = new TzdValue(); // 动态分配指针，避开头文件限制

        if (m.isNative) {
            m.templateVal->type = TzdValue::NATIVE_FUNCTION;
            m.templateVal->ensureExtra().nativeFunc = m.nativeWrapper;
        }
        else {
            m.templateVal->type = TzdValue::FUNCTION;
            m.templateVal->ensureExtra().funcBody = m.body;
            m.templateVal->ensureExtra().params = m.params; // 这里仅发生一次 Vector 拷贝
            m.templateVal->ensureExtra().paramTypes = m.paramTypes;
            m.templateVal->ensureExtra().isVararg = m.isVararg;
        }
        m.templateVal->name = m.name;
    }

    // =========================================================================
    // 【vtable 优化步骤 3】：构建方法索引表 (vtable) 和字段名→索引映射
    // =========================================================================
    // Build field name → index map for O(1) lookup
    cls->fieldNameToIndex.clear();
    for (const auto& [fname, fidx] : cls->fieldIndices) {
        cls->fieldNameToIndex[fname] = fidx;
    }

    // Build method vtable: assign each method an index
    cls->methodTable.clear();
    cls->methodIndexMap.clear();
    cls->nextMethodIndex = 0;
    for (auto& [mName, m] : cls->methods) {
        int idx = cls->nextMethodIndex++;
        cls->methodIndexMap[mName] = idx;
        cls->methodTable.push_back(&cls->methods[mName]);
    }

    // =========================================================================
    // 【TzdDispatch 全域超平坦矩阵优化步骤 4】：构建全平坦选择子表 cls->tzdDispatch
    // =========================================================================
    cls->tzdDispatch.clear();

    // 1. 继承链静态变量展平
    for (auto* parentCls : hierarchy) {
        for (auto& [sName, sVal] : parentCls->staticValues) {
            TzdSelector sel = tzdInternSelector(sName);
            TzdMemberSlot& slot = cls->tzdDispatch.add(sel);
            slot.staticValue = &sVal;
            if (ClassField* f = parentCls->findField(sName)) {
                slot.isPrivate = f->isPrivate;
                slot.isProtected = f->isProtected;
                slot.declaringCls = (f->declaringClass.empty() || f->declaringClass == parentCls->fullName) ? parentCls : getClass(f->declaringClass);
            }
        }
    }

    // 2. 继承链方法全量展平（子类覆盖父类方法）
    for (auto* parentCls : hierarchy) {
        for (auto& [mName, m] : parentCls->methods) {
            TzdSelector sel = tzdInternSelector(mName);
            ClassMethod* targetMethod = cls->methods.count(mName) ? &cls->methods[mName] : &m;
            TzdMemberSlot& slot = cls->tzdDispatch.add(sel);
            slot.method = targetMethod;
            slot.isPrivate = targetMethod->isPrivate;
            slot.isProtected = targetMethod->isProtected;
            const TzdClassDef* ownerCls = (targetMethod == &m) ? parentCls : cls;
            slot.declaringCls = (targetMethod->declaringClass.empty() || targetMethod->declaringClass == ownerCls->fullName) ? ownerCls : getClass(targetMethod->declaringClass);
        }
    }

    // 3. 实例字段索引全量展平
    for (const auto& [fname, fidx] : cls->fieldIndices) {
        TzdSelector sel = tzdInternSelector(fname);
        TzdMemberSlot& slot = cls->tzdDispatch.add(sel);
        slot.fieldIndex = fidx;
        if (ClassField* f = cls->findField(fname)) {
            slot.isPrivate = f->isPrivate;
            slot.isProtected = f->isProtected;
            slot.declaringCls = (f->declaringClass.empty() || f->declaringClass == cls->fullName) ? cls : getClass(f->declaringClass);
        }
    }
    cls->rebuildFieldIndexMap();

    // 4. 当前类静态变量最终绑定
    for (auto& [sName, sVal] : cls->staticValues) {
        TzdSelector sel = tzdInternSelector(sName);
        TzdMemberSlot& slot = cls->tzdDispatch.add(sel);
        slot.staticValue = &sVal;
        if (ClassField* f = cls->findField(sName)) {
            slot.isPrivate = f->isPrivate;
            slot.isProtected = f->isProtected;
            slot.declaringCls = (f->declaringClass.empty() || f->declaringClass == cls->fullName) ? cls : getClass(f->declaringClass);
        }
    }

    // 注册到系统全局变量
    classMap[cls->fullName] = cls;
    simpleNameCache[cls->simpleName].push_back(cls);

    if (!cls->parentName.empty()) {
        TzdClassDef* parent = getClass(cls->parentName);
        if (parent) parent->derivedClasses.push_back(cls);
    }
}

void TzdOopManager::unregisterClass(const std::string& name) {
    auto it = classMap.find(name);
    if (it != classMap.end()) {
        std::string simple = it->second->simpleName;
        classMap.erase(it);
        auto sit = simpleNameCache.find(simple);
        if (sit != simpleNameCache.end()) {
            auto& vec = sit->second;
            vec.erase(std::remove_if(vec.begin(), vec.end(), [&](TzdClassDef* d){ return d->fullName == name; }), vec.end());
            if (vec.empty()) simpleNameCache.erase(sit);
        }
    }
}

// 【性能优化】：将递归的 isSubclassOf 修改为 Iteration，避免函数调用栈开销
bool TzdClassDef::isSubclassOf(const std::string& targetParentName) {
    if (this->fullName == targetParentName || this->simpleName == targetParentName) return true;

    TzdClassDef* cur = this;
    while (!cur->parentName.empty()) {
        cur = TzdOopManager::getClass(cur->parentName);
        if (!cur) break;
        if (cur->fullName == targetParentName || cur->simpleName == targetParentName) return true;
    }
    return false;
}

void TzdClassDef::getAllSubclasses(std::vector<TzdClassDef*>& outSubclasses) {
    for (auto* child : derivedClasses) {
        outSubclasses.push_back(child);
        child->getAllSubclasses(outSubclasses);
    }
}

std::vector<TzdClassDef*> TzdOopManager::getSubclassesOf(const std::string& parentName) {
    TzdClassDef* parent = getClass(parentName);
    std::vector<TzdClassDef*> result;
    if (parent) {
        parent->getAllSubclasses(result);
    }
    return result;
}

TzdClassDef* TzdOopManager::getClass(const std::string& name) {
    if (classMap.count(name)) {
        return classMap[name];
    }
    if (name.find('.') != std::string::npos) {
        return nullptr;
    }
    if (simpleNameCache.count(name)) {
        const auto& candidates = simpleNameCache[name];

        if (candidates.empty()) return nullptr;
        if (candidates.size() == 1) {
            return candidates[0];
        }
        std::string msg = TzdRte::OOP_DUPLICATE_CLASS_PREFIX + name + TzdRte::OOP_DUPLICATE_CLASS_SUFFIX;
        for (auto* c : candidates) {
            msg += "[" + c->fullName + "] ";
        }
        throw std::runtime_error(msg);
    }
    return nullptr;
}

bool TzdOopManager::isInstanceOf(TzdInstance* obj, const std::string& typeName) {
    if (!obj || !obj->definition) return false;
    return obj->definition->isSubclassOf(typeName);
}

// ============================================================================
// vtable + flat field access implementation
// ============================================================================

int TzdClassDef::registerMethodIndex(const std::string& methodName) {
    auto it = methodIndexMap.find(methodName);
    if (it != methodIndexMap.end()) return it->second;
    int idx = nextMethodIndex++;
    methodIndexMap[methodName] = idx;
    auto* m = findMethod(methodName);
    if (m) methodTable.push_back(m);
    return idx;
}

int TzdClassDef::getMethodIndex(const std::string& methodName) const {
    auto it = methodIndexMap.find(methodName);
    if (it != methodIndexMap.end()) return it->second;
    return -1;
}

ClassMethod* TzdClassDef::getMethodByIndex(int index) const {
    if (index >= 0 && index < (int)methodTable.size()) return methodTable[index];
    return nullptr;
}

void TzdClassDef::rebuildFieldIndexMap() {
    fieldNameToIndex.clear();
    compactSlotKinds.assign(fieldIndices.size(), (uint8_t)CompactSlotKind::VAL_PTR);
    for (const auto& [fname, fidx] : fieldIndices) {
        fieldNameToIndex[fname] = fidx;
        if (fidx >= 0 && fidx < (int)compactSlotKinds.size()) {
            ClassField* fld = findField(fname);
            if (fld) {
                if (fld->type == "float" || fld->type == "double")
                    compactSlotKinds[fidx] = (uint8_t)CompactSlotKind::DOUBLE;
                else if (fld->type == "int" || fld->type == "long" || fld->type == "i64" ||
                         fld->type == "i32" || fld->type == "short" || fld->type == "byte")
                    compactSlotKinds[fidx] = (uint8_t)CompactSlotKind::INT64;
                else if (fld->type == "bool" || fld->type == "boolean")
                    compactSlotKinds[fidx] = (uint8_t)CompactSlotKind::BOOL;
            }
        }
    }
}

int TzdClassDef::getFieldIndex(const std::string& fieldName) const {
    auto it = fieldNameToIndex.find(fieldName);
    if (it != fieldNameToIndex.end()) return it->second;
    return -1;
}

// ============================================================================
// TzdInstance flat field access implementation
// ============================================================================

TzdValue TzdInstance::getCompactSlotAsValue(int index) const {
    if (!definition || index < 0 || index >= (int)definition->fieldIndices.size())
        return TzdValue();
    if (isCompactNumeric()) {
        return TzdValue(compactDoubles()[index]);
    }
    uint8_t kind = (index < (int)definition->compactSlotKinds.size())
                       ? definition->compactSlotKinds[index]
                       : (uint8_t)TzdClassDef::CompactSlotKind::VAL_PTR;
    uint64_t raw = compactSlots()[index];
    if (kind == (uint8_t)TzdClassDef::CompactSlotKind::DOUBLE) {
        double d = 0.0;
        std::memcpy(&d, &raw, sizeof(double));
        return TzdValue(d);
    }
    if (kind == (uint8_t)TzdClassDef::CompactSlotKind::INT64) {
        return TzdValue((long long)(int64_t)raw);
    }
    if (kind == (uint8_t)TzdClassDef::CompactSlotKind::BOOL) {
        return TzdValue(raw != 0);
    }
    TzdValue* vp = reinterpret_cast<TzdValue*>(static_cast<uintptr_t>(raw));
    return vp ? *vp : TzdValue();
}

void TzdInstance::setCompactSlotFromValue(int index, const TzdValue& val) {
    if (!definition || index < 0 || index >= (int)definition->fieldIndices.size())
        return;
    if (isCompactNumeric()) {
        double d = (val.type == TzdValue::DOUBLE || val.type == TzdValue::FLOAT) ? val.dVal
                 : (val.type == TzdValue::ULONG || val.type == TzdValue::UINT) ? (double)val.ulVal
                 : (val.type == TzdValue::BOOL) ? (val.bVal ? 1.0 : 0.0)
                 : (double)val.lVal;
        compactDoubles()[index] = d;
        return;
    }
    uint8_t kind = (index < (int)definition->compactSlotKinds.size())
                       ? definition->compactSlotKinds[index]
                       : (uint8_t)TzdClassDef::CompactSlotKind::VAL_PTR;
    if (kind == (uint8_t)TzdClassDef::CompactSlotKind::DOUBLE) {
        double d = (val.type == TzdValue::DOUBLE || val.type == TzdValue::FLOAT) ? val.dVal
                 : (val.type == TzdValue::ULONG || val.type == TzdValue::UINT) ? (double)val.ulVal
                 : (val.type == TzdValue::BOOL) ? (val.bVal ? 1.0 : 0.0)
                 : (double)val.lVal;
        uint64_t raw = 0;
        std::memcpy(&raw, &d, sizeof(double));
        compactSlots()[index] = raw;
        return;
    }
    if (kind == (uint8_t)TzdClassDef::CompactSlotKind::INT64) {
        int64_t iv = (val.type == TzdValue::INT || val.type == TzdValue::LONG) ? (int64_t)val.lVal
                   : (val.type == TzdValue::DOUBLE || val.type == TzdValue::FLOAT) ? (int64_t)val.dVal
                   : (val.type == TzdValue::BOOL) ? (val.bVal ? 1 : 0)
                   : (int64_t)val.ulVal;
        compactSlots()[index] = (uint64_t)iv;
        return;
    }
    if (kind == (uint8_t)TzdClassDef::CompactSlotKind::BOOL) {
        bool bv = (val.type == TzdValue::BOOL) ? val.bVal
                : (val.type == TzdValue::DOUBLE || val.type == TzdValue::FLOAT) ? (val.dVal != 0.0)
                : (val.lVal != 0);
        compactSlots()[index] = bv ? 1ULL : 0ULL;
        return;
    }
    TzdValue* vp = reinterpret_cast<TzdValue*>(static_cast<uintptr_t>(compactSlots()[index]));
    if (vp) {
        *vp = val;
    } else {
        vp = new TzdValue(val);
        compactSlots()[index] = static_cast<uint64_t>(reinterpret_cast<uintptr_t>(vp));
    }
}

TzdValue* TzdInstance::getMemberPtrByIndex(int index) {
    if (isCompactLayout()) {
        if (isCompactMixed() && definition && index >= 0 && index < (int)definition->compactSlotKinds.size() &&
            definition->compactSlotKinds[index] == (uint8_t)TzdClassDef::CompactSlotKind::VAL_PTR) {
            return reinterpret_cast<TzdValue*>(static_cast<uintptr_t>(compactSlots()[index]));
        }
        return nullptr;
    }
    if (m_isCompressed) ensureDecompressed();
    if (index >= 0 && index < (int)fieldValues.size()) return &fieldValues[index];
    return nullptr;
}

TzdValue TzdInstance::getMemberByIndex(int index) {
    if (isCompactLayout()) {
        return getCompactSlotAsValue(index);
    }
    if (m_isCompressed) {
        if (m_compressed) {
            for (const auto& entry : m_compressed->fields) {
                if (entry.index == (uint16_t)index) {
                    TzdValue res;
                    unpackTzdValue(entry, res);
                    return res;
                }
            }
        }
        if (definition && index < (int)definition->defaultFieldValues.size()) {
            return definition->defaultFieldValues[index];
        }
        return TzdValue();
    }
    if (index >= 0 && index < (int)fieldValues.size()) return fieldValues[index];
    return TzdValue();
}

bool TzdClassDef::isSubclassOf(const std::string& baseName) const {
    const TzdClassDef* cur = this;
    int depth = 0;
    while (cur && depth++ < 64) {
        if (cur->fullName == baseName || cur->name == baseName || cur->simpleName == baseName)
            return true;
        if (cur->parentName.empty())
            break;
        cur = TzdOopManager::getClass(cur->parentName);
    }
    return false;
}

bool TzdClassDef::canAccessMember(bool isPrivate, bool isProtected, const TzdClassDef* declCls, const TzdClassDef* callerCls) {
    if (!isPrivate && !isProtected)
        return true;
    if (!callerCls || !declCls)
        return false;
    if (isPrivate)
        return callerCls == declCls || callerCls->fullName == declCls->fullName;
    return callerCls == declCls || callerCls->fullName == declCls->fullName || callerCls->isSubclassOf(declCls->fullName);
}

void TzdInstance::setMemberByIndex(int index, const TzdValue& val) {
    if (isCompactLayout()) {
        setCompactSlotFromValue(index, val);
        return;
    }
    if (m_isCompressed) ensureDecompressed();
    if (index >= 0 && index < (int)fieldValues.size() && definition) {
        TzdValue finalVal = val;
        if (index < (int)definition->fieldIndices.size()) {
            const std::string& fieldName = definition->fieldIndices[index].first;
            ClassField* field = definition->findField(fieldName);
            if (field && !field->type.empty() && field->type != "var" && field->type != "any" && field->type != "auto") {
                if (!isTzdValueCompatibleWithType(field->type, val, &finalVal)) {
                    throw std::runtime_error("类型不匹配: 无法将 " + getTzdValueTypeName(val) + " 类型的值赋给 " + field->type + " 类型的成员 '" + fieldName + "' (位于类 " + definition->fullName + " 中)");
                }
            }
        }
        // SATB write barrier: snapshot old value before overwrite
        TzdGarbageCollector::getInstance().writeBarrier(this, &fieldValues[index], fieldValues[index]);
        fieldValues[index] = finalVal;
    }
}