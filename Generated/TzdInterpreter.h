#pragma once

#include <any>
#include <map>
#include <unordered_map>
#include <string>
#include <vector>
#include <deque>
#include <iostream>
#include <cmath>
#include <functional>
#include <sstream>
#include <iomanip>
#include <ctime>
#include <chrono>
#include <thread>
#include <mutex>
#include <fstream>
#include <algorithm>
#include <filesystem>
#include <stddef.h>

#include <asmjit/asmjit.h>

#include "antlr4-runtime.h"
#include "TzdJitCache.h"
#include "TzdLangLexer.h"
#include "TzdLangParser.h"
#include "TzdLangBaseVisitor.h"
#include "../Plots/pbPlots.hpp"
#include "../Plots/supportLib.hpp"
#include "TzdNativeModule.h"
#include "TzdFFIAdapter.h"
#include "TzdOop.h"
#include "TzdJit.h"

#include <Eigen/Dense>
#include <matplot/matplot.h>

#ifdef _WIN32
#include <windows.h>
#include <gdiplus.h>
#include <mutex>
#pragma comment (lib, "Gdiplus.lib")
using namespace Gdiplus;
#endif

#if defined(__GNUC__) || defined(__clang__)
#define PREFETCH(addr) __builtin_prefetch(addr, 0, 1)
#elif defined(_MSC_VER)
#include <intrin.h>
#define PREFETCH(addr) _mm_prefetch((char*)(addr), _MM_HINT_T0)
#else
#define PREFETCH(addr) (void)0 
#endif

namespace fs = std::filesystem;

class TzdClassDef;
class TzdInstance;
struct ClassMethod; // forward-declared for callMethod(); fully defined in TzdOop.h

std::string Utf8ToAnsi(const std::string& str);

struct ScriptModule {
    std::string source;
    antlr4::ANTLRInputStream* input = nullptr;
    TzdLangLexer* lexer = nullptr;
    antlr4::CommonTokenStream* tokens = nullptr;
    TzdLangParser* parser = nullptr;
    TzdLangParser::ProgramContext* tree = nullptr;

    ~ScriptModule() {
        if (parser) delete parser;
        if (tokens) delete tokens;
        if (lexer) delete lexer;
        if (input) delete input;
    }
};


struct LastPlotState {
    bool active = false;
    std::vector<std::string> targetFuncNames;
    double start = 0.0;
    double end = 0.0;
    double step = 0.0;
};

struct TzdNativeBufferPool {
    static constexpr size_t POOL_CAP = 8;
    struct Block {
        void* ptr = nullptr;
        size_t bytes = 0;
    };
    Block blocks[POOL_CAP]{};
    size_t count = 0;
    std::mutex mtx;

    static TzdNativeBufferPool& get() {
        static TzdNativeBufferPool s_instance;
        return s_instance;
    }

    void* acquire(size_t bytes) {
        std::lock_guard<std::mutex> lock(mtx);
        for (size_t i = 0; i < count; ++i) {
            if (blocks[i].bytes >= bytes) {
                void* p = blocks[i].ptr;
                blocks[i] = blocks[count - 1];
                count--;
                return p;
            }
        }
        return nullptr;
    }

    void release(void* p, size_t bytes) {
        if (!p) return;
        if (bytes < 131072) {
            ::operator delete(p);
            return;
        }
        std::lock_guard<std::mutex> lock(mtx);
        if (count < POOL_CAP) {
            blocks[count++] = { p, bytes };
        } else {
            ::operator delete(p);
        }
    }

    void prewarm(size_t bytes) {
        void* p = ::operator new(bytes);
        volatile char* cp = (volatile char*)p;
        for (size_t i = 0; i < bytes; i += 4096) {
            cp[i] = 0;
        }
        release(p, bytes);
    }
};

template <typename T, typename A = std::allocator<T>>
class default_init_allocator : public A {
    typedef std::allocator_traits<A> a_t;
public:
    template <typename U> struct rebind {
        using other = default_init_allocator<U, typename a_t::template rebind_alloc<U>>;
    };
    using A::A;

    T* allocate(size_t n) {
        size_t bytes = n * sizeof(T);
        if (bytes >= 131072) {
            if (void* p = TzdNativeBufferPool::get().acquire(bytes)) {
                return static_cast<T*>(p);
            }
        }
        return static_cast<T*>(::operator new(bytes));
    }

    void deallocate(T* p, size_t n) noexcept {
        size_t bytes = n * sizeof(T);
        TzdNativeBufferPool::get().release(p, bytes);
    }

    template <typename U>
    void construct(U* ptr) noexcept(std::is_nothrow_default_constructible<U>::value) {
        ::new (static_cast<void*>(ptr)) U;
    }
    template <typename U, typename... Args>
    void construct(U* ptr, Args&&... args) {
        a_t::construct(static_cast<A&>(*this), ptr, std::forward<Args>(args)...);
    }
};

struct TzdFastDoubleMap {
    struct Data {
        std::string key;
        double val = 0.0;
    };
    std::vector<uint32_t> hashes;
    std::vector<Data> data;
    size_t count = 0;
    size_t mask = 0;

    TzdFastDoubleMap(size_t cap = 262144) {
        init(cap);
    }

    TzdFastDoubleMap(const TzdFastDoubleMap &other)
        : hashes(other.hashes), data(other.data), count(other.count), mask(other.mask) {}

    TzdFastDoubleMap(TzdFastDoubleMap &&other) noexcept
        : hashes(std::move(other.hashes)), data(std::move(other.data)), count(other.count), mask(other.mask) {
        other.count = 0;
        other.mask = 0;
    }

    TzdFastDoubleMap &operator=(const TzdFastDoubleMap &other) {
        if (this != &other) {
            hashes = other.hashes;
            data = other.data;
            count = other.count;
            mask = other.mask;
        }
        return *this;
    }

    TzdFastDoubleMap &operator=(TzdFastDoubleMap &&other) noexcept {
        if (this != &other) {
            hashes = std::move(other.hashes);
            data = std::move(other.data);
            count = other.count;
            mask = other.mask;
            other.count = 0;
            other.mask = 0;
        }
        return *this;
    }

    void init(size_t cap) {
        size_t sz = 16;
        while (sz < cap) sz <<= 1;
        hashes.assign(sz, 0);
        data.resize(sz);
        mask = sz - 1;
        count = 0;
    }

    static inline uint32_t hash_str(const std::string &s) {
        uint32_t h = 2166136261U;
        for (unsigned char c : s) {
            h = (h ^ c) * 16777619U;
        }
        return h == 0 ? 1 : h;
    }

    void reserve(size_t cap) {
        if (cap > hashes.size()) {
            rehash(cap * 2);
        }
    }

    void rehash(size_t newCap) {
        size_t sz = 16;
        while (sz < newCap) sz <<= 1;
        if (sz <= hashes.size()) return;
        std::vector<uint32_t> oldHashes = std::move(hashes);
        std::vector<Data> oldData = std::move(data);
        hashes.assign(sz, 0);
        data.resize(sz);
        mask = sz - 1;
        count = 0;
        for (size_t i = 0; i < oldHashes.size(); ++i) {
            if (oldHashes[i] != 0) {
                insert(std::move(oldData[i].key), oldData[i].val, oldHashes[i]);
            }
        }
    }

    void insert(const std::string &key, double val, uint32_t precomputedHash = 0) {
        if (count * 10 >= hashes.size() * 7) {
            rehash(hashes.size() * 2);
        }
        uint32_t h = precomputedHash ? precomputedHash : hash_str(key);
        size_t idx = (size_t)h & mask;
        while (hashes[idx] != 0) {
            if (hashes[idx] == h && data[idx].key == key) {
                data[idx].val = val;
                return;
            }
            idx = (idx + 1) & mask;
        }
        hashes[idx] = h;
        data[idx].key = key;
        data[idx].val = val;
        count++;
    }

    void insert(std::string &&key, double val, uint32_t precomputedHash = 0) {
        if (count * 10 >= hashes.size() * 7) {
            rehash(hashes.size() * 2);
        }
        uint32_t h = precomputedHash ? precomputedHash : hash_str(key);
        size_t idx = (size_t)h & mask;
        while (hashes[idx] != 0) {
            if (hashes[idx] == h && data[idx].key == key) {
                data[idx].val = val;
                return;
            }
            idx = (idx + 1) & mask;
        }
        hashes[idx] = h;
        data[idx].key = std::move(key);
        data[idx].val = val;
        count++;
    }

    bool find(const std::string &key, double &outVal, uint32_t precomputedHash = 0) const {
        if (count == 0 || hashes.empty()) return false;
        uint32_t h = precomputedHash ? precomputedHash : hash_str(key);
        size_t idx = (size_t)h & mask;
        while (hashes[idx] != 0) {
            if (hashes[idx] == h && data[idx].key == key) {
                outVal = data[idx].val;
                return true;
            }
            idx = (idx + 1) & mask;
        }
        return false;
    }

    bool empty() const {
        return count == 0;
    }

    size_t size() const {
        return count;
    }
};

struct TzdExtra {
    std::vector<std::string> params;
    std::vector<std::string> paramTypes;
    std::string returnType;
    std::string declaringClass;
    std::string declaredType;
    bool isVararg = false;
    TzdLangParser::BlockContext* funcBody = nullptr;
    using NativeFuncType = std::function<TzdValue(const std::vector<TzdValue>&)>;
    NativeFuncType nativeFunc;
    std::shared_ptr<std::unordered_map<std::string, TzdValue>> closureScope;
    std::string sourceFile;
    int line = 0;
    int column = 0;
    std::string jitInternalName;
    void (*jittedPtr)(void*, void*) = nullptr;
    std::vector<std::string> annotations;
};

struct TzdValue {
    double* fastBuf = nullptr;
    int64_t fastLen = 0;

    enum Type {
        NONE,            // Null / void / uninitialized
        SBYTE, BYTE,     // 8-bit signed / unsigned integer (char / uint8)
        SHORT, USHORT,   // 16-bit signed / unsigned integer (int16 / uint16)
        INT, UINT,       // 32-bit signed / unsigned integer (int32 / uint32)
        LONG, ULONG,     // 64-bit signed / unsigned integer (int64 / uint64)
        FLOAT, DOUBLE,   // Floating-point number (float32 / float64)
        BOOL,            // Boolean flag (true / false)
        STRING,          // String literal or dynamic text
        POINTER,         // Raw memory pointer (void*)
        ARRAY,           // Array / sequential dynamic list
        MAP,             // Hash map / dictionary (associative container)
        FUNCTION,        // User-defined / bytecode function
        NATIVE_FUNCTION, // Native C/C++ host callback function
        CLASS_DEF,       // Class definition / prototype metadata
        INSTANCE,        // Class object instance
        ENUM_VAL,        // Enumeration variant / constant value
        ERROR_VAL,       // Error object or status (similar to Go error)
        FUTURE,          // Asynchronous Future / Promise handle
        ANY_REF,         // Generic type-erased reference (std::any wrapper)
        TENSOR,          // PyTorch tensor (auto-managed VRAM lifecycle)
        BIGINT,          // Arbitrary-precision integer (stored as decimal string in sVal)
        RATIONAL,        // Exact fraction "num/den" stored in sVal (uses BIGINT arithmetic)
        BIGFLOAT         // Arbitrary-precision floating-point (stored as decimal string in sVal)
    };
    Type type = NONE;
    std::string name = "";

    inline const std::string& getDeclaredType() const {
        static const std::string s_empty = "";
        return extra ? extra->declaredType : s_empty;
    }
    inline void setDeclaredType(const std::string& dt) {
        if (!dt.empty()) ensureExtra().declaredType = dt;
    }

    double dVal = 0.0;
    long long lVal = 0;
    unsigned long long ulVal = 0;
    void* ptrVal = nullptr;
    std::string sVal = "";
    bool bVal = false;

    std::vector<TzdValue> arrVal;
    std::unordered_map<std::string, TzdValue> mapVal;

    std::shared_ptr<TzdExtra> extra;

    TzdClassDef* classDefVal = nullptr;
    TzdInstance* instanceVal = nullptr;

    std::vector<double, default_init_allocator<double>> nativeArr;  // Backing storage for unboxed double array (performance fast-path)
    std::vector<TzdInstance*> fastInstArr; // Unboxed TzdInstance* shadow storage for homogeneous object arrays
    bool isNativeDoubleArr = false; // Flag indicating if current array is a specialized native double array
    std::vector<std::vector<double>> soaCols; // AoS -> SoA shadow channels for compact numeric object arrays
    std::vector<double*> soaPtrs;             // Channel base pointers soaPtrs[fieldIdx]
    uint64_t soaDirtyMask = ~0ULL;            // Per-field dirty bitmask (1 = needs repack from fastInstArr)

    using NativeFuncType = std::function<TzdValue(const std::vector<TzdValue>&)>;

    inline TzdExtra& ensureExtra() {
        if (!extra) extra = std::make_shared<TzdExtra>();
        return *extra;
    }
    inline const TzdExtra* getExtra() const { return extra.get(); }
    inline TzdExtra* getExtra() { return extra.get(); }

    TzdValue() : type(NONE), lVal(0), dVal(0.0), bVal(false), instanceVal(nullptr) {}
    TzdValue(TzdClassDef* c) : type(CLASS_DEF), classDefVal(c) {}
    TzdValue(TzdInstance* i);

    TzdValue(const TzdValue& o);
    TzdValue(TzdValue&& o) noexcept;
    TzdValue& operator=(const TzdValue& o);
    TzdValue& operator=(TzdValue&& o) noexcept;
    ~TzdValue();
    void setInstance(TzdInstance* i);

    TzdValue(double v) : type(DOUBLE), dVal(v), lVal((long long)v) {}
    TzdValue(float v) : type(FLOAT), dVal((double)v), lVal((long long)v) {}

    TzdValue(long long v) : type(LONG), lVal(v), dVal((double)v) {}
    TzdValue(unsigned long long v) : type(ULONG), ulVal(v), dVal((double)v) {}
    TzdValue(int v) : type(INT), lVal((long long)v), dVal((double)v) {}
    TzdValue(unsigned int v) : type(UINT), ulVal((unsigned long long)v), dVal((double)v) {}
    TzdValue(short v) : type(SHORT), lVal((long long)v), dVal((double)v) {}

    TzdValue(char v) : type(SBYTE), lVal((long long)v), dVal((double)v) {}
    TzdValue(unsigned char v) : type(BYTE), ulVal((unsigned long long)v), dVal((double)v) {}

    TzdValue(void* v) : type(POINTER), ptrVal(v) {}
    TzdValue(std::string v) : type(STRING), sVal(std::move(v)) {}
    TzdValue(const char* v) : type(STRING), sVal(v ? v : "") {}
    TzdValue(bool v) : type(BOOL), bVal(v) {}

    TzdValue(const std::vector<TzdValue>& v) : type(ARRAY), arrVal(v) {}
    TzdValue(const std::unordered_map<std::string, TzdValue>& v) : type(MAP), mapVal(v) {}

    TzdValue(std::string n, std::vector<std::string> p, TzdLangParser::BlockContext* ctx, std::string retType = "")
        : type(FUNCTION), name(std::move(n)) {
        auto& ex = ensureExtra();
        ex.params = std::move(p);
        ex.funcBody = ctx;
        ex.returnType = std::move(retType);
    }

    TzdValue(NativeFuncType func, std::string n = "")
        : type(NATIVE_FUNCTION), name(std::move(n)) {
        ensureExtra().nativeFunc = std::move(func);
    }

    static TzdValue Error(std::string msg) {
        TzdValue ev;
        ev.type = ERROR_VAL;
        ev.sVal = std::move(msg);
        return ev;
    }

    void syncFastBuf() {
        if (isNativeDoubleArr && !nativeArr.empty()) {
            fastBuf = nativeArr.data();
            fastLen = (int64_t)nativeArr.size();
        } else if (type == ARRAY && !fastInstArr.empty()) {
            fastBuf = reinterpret_cast<double*>(fastInstArr.data());
            fastLen = (int64_t)fastInstArr.size();
        } else {
            fastBuf = nullptr;
            fastLen = 0;
        }
    }
};

bool isTzdValueCompatibleWithType(const std::string& expectedType, const TzdValue& val, TzdValue* outConverted = nullptr);
std::string getTzdValueTypeName(const TzdValue& val);

// Release the remaining instance references in the pool slot (refer to TzdInterpreter.cpp for details).
// Use out-of-line helpers to avoid inlining of next() in this case where the complete type of TzdInstance is required -
// TzdOop.cpp is compiled with circular includes and TzdInstance is not yet defined.
void tzdPoolSlotReleaseInstance(TzdValue* v);

// Stack overflow detection (defined in TzdInterpreter.cpp) is shared by the interpreter and the JIT call bridge.
bool tzdStackNearOverflow();

// --- BIGINT safety limits ---
// Maximum digits allowed in a BIGINT result. 10M digits ≈ 10MB per number.
// Operations that would produce results exceeding this return "inf" (or 0 for factorial).
// Configurable at runtime via setBigIntMaxDigits(n).
static const size_t BIGINT_DEFAULT_MAX_DIGITS = 10000000;
size_t getBigIntMaxDigits();
void setBigIntMaxDigits(size_t n);
bool bigint_too_large(size_t digitCount);

// --- Big integer (arbitrary precision) functions ---
// Defined in TzdInterpreter.cpp, usable from TzdNativeModule.cpp and bytecode VM.
std::string bigint_add(const std::string& a, const std::string& b);
std::string bigint_sub(const std::string& a, const std::string& b);
std::string bigint_mul(const std::string& a, const std::string& b);
std::string bigint_div(const std::string& a, const std::string& b);
std::string bigint_mod(const std::string& a, const std::string& b);
std::string bigint_pow(const std::string& base, const std::string& exp);
std::string bigint_powmod(const std::string& base, const std::string& exp, const std::string& mod);
std::string bigint_and(const std::string& a, const std::string& b);
std::string bigint_or(const std::string& a, const std::string& b);
std::string bigint_xor(const std::string& a, const std::string& b);
std::string bigint_not(const std::string& a);
std::string bigint_shl(const std::string& a, int64_t shift);
std::string bigint_shr(const std::string& a, int64_t shift);
std::string bigint_ushr(const std::string& a, int64_t shift);
std::string bigint_normalize(const std::string& s);
std::string bigint_abs(const std::string& s);
bool bigint_is_neg(const std::string& s);
int bigint_compare(const std::string& a, const std::string& b);
std::string bigint_divmod_abs(const std::string& a, const std::string& b, bool wantMod);
std::string to_bigint_str(const TzdValue& v);
TzdValue make_bigint(const std::string& digits);
bool is_bigint(const TzdValue& v);
bool needs_bigint(const TzdValue& a, const TzdValue& b);
bool is_bigint_like(const TzdValue& v);
bool is_rational_like(const TzdValue& v);
bool is_bigfloat_like(const TzdValue& v);
bool bigint_is_probable_prime(const std::string& n_str, int rounds = 20);

// FFT-based multiplication using ATen/libtorch (O(n log n) vs Karatsuba O(n^1.585))
// Implemented in TzdPyTorch.cpp. Used automatically by bigint_mul for large numbers.
std::string bigint_mul_fft(const std::string& a, const std::string& b);
std::string bigint_mul_gpu_ntt_str(const std::string& a, const std::string& b);
std::vector<uint64_t> bigint_mul_gpu_ntt_limbs(const std::vector<uint64_t>& la, const std::vector<uint64_t>& lb);
std::vector<uint64_t> limbs_from_str(const std::string& s);
std::string limbs_to_str(const std::vector<uint64_t>& limbs);
bool bigint_fft_available();
bool bigint_gpu_suitable(size_t digitCount = 0);
void bigint_gpu_warmup(int target_n = 2097152);
extern bool g_forceGPU;
extern bool g_forceCPU;
extern bool g_bigTime;
extern bool g_experimentalCompute;
std::string bigint_mul_experimental_cpu_str(const std::string& a, const std::string& b);
std::vector<uint64_t> bigint_mul_experimental_cpu_limbs(const std::vector<uint64_t>& la, const std::vector<uint64_t>& lb);

// --- Rational (exact fraction) functions ---
// Stored as "num/den" in sVal. Uses BIGINT arithmetic for numerator/denominator.
std::string rational_make(const std::string& num, const std::string& den);
std::string rational_add(const std::string& a, const std::string& b);
std::string rational_sub(const std::string& a, const std::string& b);
std::string rational_mul(const std::string& a, const std::string& b);
std::string rational_div(const std::string& a, const std::string& b);
std::string rational_pow(const std::string& base, const std::string& exp);
int rational_compare(const std::string& a, const std::string& b);
std::string to_rational_str(const TzdValue& v);
TzdValue make_rational(const std::string& num, const std::string& den);
bool needs_rational(const TzdValue& a, const TzdValue& b);
void rational_parse(const std::string& s, std::string& num, std::string& den);

// --- BigFloat (arbitrary precision floating-point) functions ---
size_t getBigFloatPrecision();
void setBigFloatPrecision(size_t bits);
size_t getBigFloatMaxPrecision();
void setBigFloatMaxPrecision(size_t maxBits);
std::string bigfloat_pi_digits(size_t digits);

std::string bigfloat_add(const std::string& a, const std::string& b, size_t prec = 0);
std::string bigfloat_sub(const std::string& a, const std::string& b, size_t prec = 0);
std::string bigfloat_mul(const std::string& a, const std::string& b, size_t prec = 0);
std::string bigfloat_div(const std::string& a, const std::string& b, size_t prec = 0);
std::string bigfloat_pow(const std::string& base, const std::string& exp, size_t prec = 0);
std::string bigfloat_sqrt(const std::string& a, size_t prec = 0);
std::string bigfloat_cbrt(const std::string& a, size_t prec = 0);
std::string bigfloat_hypot(const std::string& a, const std::string& b, size_t prec = 0);
std::string bigfloat_exp(const std::string& a, size_t prec = 0);
std::string bigfloat_log(const std::string& a, size_t prec = 0);
std::string bigfloat_log10(const std::string& a, size_t prec = 0);
std::string bigfloat_log2(const std::string& a, size_t prec = 0);
std::string bigfloat_sin(const std::string& a, size_t prec = 0);
std::string bigfloat_cos(const std::string& a, size_t prec = 0);
std::string bigfloat_tan(const std::string& a, size_t prec = 0);
std::string bigfloat_asin(const std::string& a, size_t prec = 0);
std::string bigfloat_acos(const std::string& a, size_t prec = 0);
std::string bigfloat_atan(const std::string& a, size_t prec = 0);
std::string bigfloat_atan2(const std::string& y, const std::string& x, size_t prec = 0);
std::string bigfloat_sinh(const std::string& a, size_t prec = 0);
std::string bigfloat_cosh(const std::string& a, size_t prec = 0);
std::string bigfloat_tanh(const std::string& a, size_t prec = 0);
std::string bigfloat_gamma(const std::string& a, size_t prec = 0);
std::string bigfloat_zeta(const std::string& a, size_t prec = 0);
std::string bigfloat_pi(size_t prec = 0);
std::string bigfloat_e(size_t prec = 0);
std::string bigfloat_floor(const std::string& a, size_t prec = 0);
std::string bigfloat_ceil(const std::string& a, size_t prec = 0);
std::string bigfloat_round(const std::string& a, size_t prec = 0);
std::string bigfloat_abs(const std::string& a);
int bigfloat_compare(const std::string& a, const std::string& b);

std::string to_bigfloat_str(const TzdValue& v);
TzdValue make_bigfloat(const std::string& s);
bool is_bigfloat(const TzdValue& v);
bool needs_bigfloat(const TzdValue& a, const TzdValue& b);

struct JitValuePool {
    static const size_t POOL_SIZE = 4096;
    std::vector<TzdValue> storage;
    size_t cursor = 0;

    inline TzdValue* next() {
        if (storage.empty()) storage.resize(POOL_SIZE);
        // Release older TENSOR slots (128 slots back) so large GPU/CPU tensors don't stay pinned for 4096 allocations and thrash VRAM.
        TzdValue* staleTensor = &storage[(cursor + POOL_SIZE - 128) & (POOL_SIZE - 1)];
        if (staleTensor->type == TzdValue::TENSOR && staleTensor->ptrVal) {
            tzdPoolSlotReleaseInstance(staleTensor);
            staleTensor->type = TzdValue::NONE;
        }
        size_t next_cursor = (cursor + 1) & (POOL_SIZE - 1);
        TzdValue* v = &storage[cursor];
        cursor = next_cursor;
        // Before reusing the slot, release the reference of the previous instance - the interception point for JIT hot path leaks
        tzdPoolSlotReleaseInstance(v);
        v->nativeArr.clear();
        v->isNativeDoubleArr = false;
        v->arrVal.clear();
        v->mapVal.clear();
        v->sVal.clear();
        v->fastBuf = nullptr;
        v->fastLen = 0;
        v->soaDirtyMask = ~0ULL;
        v->soaPtrs.clear();
        v->soaCols.clear();
        v->ptrVal = nullptr;
        v->type = TzdValue::NONE;
        return v;
    }

    inline bool contains(const void* ptr) const {
        if (storage.empty()) return false;
        const TzdValue* p = (const TzdValue*)ptr;
        return p >= storage.data() && p < storage.data() + storage.size();
    }

    void reset() {
        for (auto& item : storage) {
            tzdPoolSlotReleaseInstance(&item);
            item.nativeArr.clear();
            item.isNativeDoubleArr = false;
            item.arrVal.clear();
            item.mapVal.clear();
            item.sVal.clear();
            item.fastBuf = nullptr;
            item.fastLen = 0;
            item.soaDirtyMask = ~0ULL;
            item.soaPtrs.clear();
            item.soaCols.clear();
            item.ptrVal = nullptr;
            item.type = TzdValue::NONE;
        }
        cursor = 0;
    }

    ~JitValuePool() {
        reset();
    }
};

extern thread_local JitValuePool g_JitPool;

class TzdRuntimeException : public std::runtime_error {
public:
    size_t line;
    size_t column;
    std::string sourceFile;
    std::vector<std::string> stackTrace;
    TzdRuntimeException(const std::string& msg, antlr4::Token* token, std::vector<std::string> trace = {});
    TzdRuntimeException(const std::string& msg, size_t line = 0, size_t column = 0, std::vector<std::string> trace = {});
};

class TzdReturnException : public std::exception {
public:
    TzdValue value;
    TzdReturnException(TzdValue v) : value(v) {}
};

class TzdBreakException : public std::exception {};
class TzdContinueException : public std::exception {};

class TzdThrowException : public std::exception {
public:
    TzdValue value;
    std::vector<std::string> stackTrace;
    explicit TzdThrowException(TzdValue v, std::vector<std::string> trace = {});
};
class TzdErrorListener : public antlr4::BaseErrorListener {
public:
    virtual void syntaxError(antlr4::Recognizer* recognizer, antlr4::Token* offendingSymbol,
        size_t line, size_t charPositionInLine,
        const std::string& msg, std::exception_ptr e) override;
};

class TzdErrorHandler {
public:
    static void report(const std::string& type, size_t line, size_t column,
        const std::string& msg, const std::string& sourceCode,
        const std::vector<std::string>& stackTrace = {});
};

class TzdJitEngine;
#include "TzdJitCache.h"
class TzdCompiler;

// Forward declarations for bytecode VM (defined in TzdBytecode.h)
struct BytecodeModule;
class TzdBytecodeVM;

// Selector cache for a single AST member-access site. Keyed by the AST node
// pointer (stable for the lifetime of the loaded module). Only the selector
// and the member name are cached — never an unguarded receiver/method
// pointer, since the receiver type at a site may change between calls.
struct MemberAccessSiteCache {
    TzdSelector selector = 0;
    std::string name;
    bool resolved = false;
};

struct TzdCallFrame {
    TzdValue* thisPtr = nullptr;
    TzdValue* args = nullptr;
    int argCount = 0;
    std::shared_ptr<std::unordered_map<std::string, TzdValue>> sharedClosure;
};

class TzdInterpreter;
void tzd_invoke_native_onload(void* hLib, TzdInterpreter* interp);

class TzdInterpreter : public TzdLangBaseVisitor {
public:
    friend class TzdCompiler;
    LastPlotState m_lastPlot;
    std::unique_ptr<TzdJitEngine> m_jitEngine;
    std::unique_ptr<TzdCompiler> m_compiler;
    std::set<std::string> m_pendingJitFunctions;
    using FunctionRedefinedCallback = std::function<void(const std::string&, const TzdValue&, antlr4::ParserRuleContext*)>;
    std::deque<std::unordered_map<std::string, TzdValue>> scopes;
    bool m_isCompiling = false;
    bool m_inPhase1 = false;
    std::vector<ScriptModule*> loadedModules;
    std::string m_currentSource;
    std::set<std::string> m_importedFiles;
    std::set<std::string> m_importedModuleKeys;
    std::unordered_map<std::string, std::unordered_map<std::string, TzdValue>> m_moduleScopes;
    std::string m_activeImportFilterModule;
    bool m_suppressJitEmit = false;
    bool m_forceCacheNextLoad = false;
    bool m_isWorkerThread = false;
    std::vector<const TzdClassDef *> m_activeClassStack;

    void emitFunctionRedefined(const std::string& name, const TzdValue& newVal, antlr4::ParserRuleContext* ctx) {
        for (auto& callback : redefinitionListeners) {
            callback(name, newVal, ctx);
        }
    }

    std::vector<std::string> m_includePaths;
    std::vector<fs::path> m_scriptPathStack;
   
    std::string resolveImportPath(const std::string& inputPath);
    TzdInterpreter();
    ~TzdInterpreter(); // defined in .cpp (needs BytecodeModule complete type)

    void compileScriptToMemory(const std::string& code);

    void compileFunctionToMemory(const std::string& funcName);

    TzdValue getVariable(const std::string& name, antlr4::ParserRuleContext* ctx);
    void setVariable(const std::string& name, TzdValue val);

    void loadScript(std::string code);
    void loadScriptFromFile(const std::string& filePath);

    // Compile script to bytecode file (implementation in .cpp uses TzdBytecode.h)
    bool compileToBytecodeFile(const std::string& code, const std::string& outPath);
    // Load and execute bytecode file
    bool executeBytecodeFile(const std::string& bcPath);

    void addIncludePath(const std::string& path) {
        m_includePaths.push_back(path);
    }
    
    const TzdValue& getLastEvalValue() const { return m_lastEvalValue; }
    void setLastEvalValue(const TzdValue& v) { m_lastEvalValue = v; }

    void tryJitCompile(TzdValue& funcVal);
    // Background compilation: compile from copied data without touching
    // interpreter scopes. Returns JIT pointer or nullptr on failure.
    // Safe to call from a worker thread — uses independent LLVMContext.
    void* compileFunctionInBackground(const std::string& funcName,
                                       TzdLangParser::BlockContext* funcBody,
                                       const std::vector<std::string>& params,
                                       const std::string& explicitReturnType = "");

    void initNativeFunctions();
    void registerNativeFunction(const std::string& name, TzdValue::NativeFuncType func) {
        if (!scopes.empty()) {
            scopes[0][name] = TzdValue(func);
        }
    }

    virtual std::any visit(antlr4::tree::ParseTree *tree) override;
    virtual std::any visitProgram(TzdLangParser::ProgramContext* ctx) override;

    void prepareForScript();
    void jitAllFunctions();
    void jitPendingModule(const std::string& cacheKey = "", const std::string& cacheSource = "", bool saveToCache = false, const TzdCachedModuleMeta* moduleMeta = nullptr);
    TzdCachedModuleMeta buildCachedModuleMeta(TzdLangParser::ProgramContext* tree);
    void applyCachedModuleMeta(const TzdCachedModuleMeta& meta);
    void bindJitSymbol(const std::string& symbol, const std::string& userName, void* addr);

    virtual std::any visitFunctionDeclaration(TzdLangParser::FunctionDeclarationContext* ctx) override;
    virtual std::any visitReturnStmt(TzdLangParser::ReturnStmtContext* ctx) override;

    virtual std::any visitFunDeclStmt(TzdLangParser::FunDeclStmtContext* ctx) override;
    virtual std::any visitNativeFunDeclStmt(TzdLangParser::NativeFunDeclStmtContext* ctx) override;
    virtual std::any visitClassDeclStmt(TzdLangParser::ClassDeclStmtContext* ctx) override;
    virtual std::any visitExprStmt(TzdLangParser::ExprStmtContext* ctx) override;
    virtual std::any visitVarDeclStmt(TzdLangParser::VarDeclStmtContext* ctx) override;
    virtual std::any visitTupleUnpackStmt(TzdLangParser::TupleUnpackStmtContext* ctx) override;
    virtual std::any visitVariableDeclaration(TzdLangParser::VariableDeclarationContext* ctx) override;
    virtual std::any visitBlock(TzdLangParser::BlockContext* ctx) override;
    virtual std::any visitArrayLiteralExpr(TzdLangParser::ArrayLiteralExprContext* ctx) override;
    virtual std::any visitTupleLiteralExpr(TzdLangParser::TupleLiteralExprContext* ctx) override;
    virtual std::any visitMapLiteralExpr(TzdLangParser::MapLiteralExprContext* ctx) override;
    virtual std::any visitIndexExpr(TzdLangParser::IndexExprContext* ctx) override;
    virtual std::any visitLambdaExpr(TzdLangParser::LambdaExprContext* ctx) override;

    void internalRenderPlot(const std::vector<TzdValue>& functions, double start, double end, double step);

    void setGlobalVariable(const std::string& name, const TzdValue& val);

    void mapJitSymbolsToValue();

    TzdValue callFunction(const TzdValue& func, const std::vector<TzdValue>& args);

    // Direct method call that avoids building (and copying) a bound TzdValue.
    // `method` is the resolved ClassMethod entry; `receiver` is the actual
    // instance (nullptr for static methods). Preserves arg/type checks, stack
    // traces, debugger fallback and JIT behaviour. Native methods invoke
    // their native wrapper; script methods go through JIT or tree-walk.
    TzdValue callMethod(ClassMethod& method, TzdInstance* receiver,
        const std::vector<TzdValue>& args);

    TzdValue executeFunction(const TzdValue& funcVal, const std::vector<TzdValue>& args);

    virtual std::any visitAdditiveExpr(TzdLangParser::AdditiveExprContext* ctx) override;
    virtual std::any visitShiftExpr(TzdLangParser::ShiftExprContext* ctx) override;
    virtual std::any visitBitAndExpr(TzdLangParser::BitAndExprContext* ctx) override;
    virtual std::any visitBitXorExpr(TzdLangParser::BitXorExprContext* ctx) override;
    virtual std::any visitBitOrExpr(TzdLangParser::BitOrExprContext* ctx) override;
    virtual std::any visitMultiplicativeExpr(TzdLangParser::MultiplicativeExprContext* ctx) override;
    virtual std::any visitPowerExpr(TzdLangParser::PowerExprContext* ctx) override;
    virtual std::any visitUnaryExpr(TzdLangParser::UnaryExprContext* ctx) override;

    virtual std::any visitPostfixExpr(TzdLangParser::PostfixExprContext* ctx) override;
    virtual std::any visitForStmt(TzdLangParser::ForStmtContext* ctx) override;
    virtual std::any visitForEachStmt(TzdLangParser::ForEachStmtContext* ctx) override;
    virtual std::any visitForEachInit(TzdLangParser::ForEachInitContext* ctx) override;

    virtual std::any visitPrefixExpr(TzdLangParser::PrefixExprContext* ctx) override;

    virtual std::any visitWhileStmt(TzdLangParser::WhileStmtContext* ctx) override;
    virtual std::any visitBreakStmt(TzdLangParser::BreakStmtContext* ctx) override;
    virtual std::any visitContinueStmt(TzdLangParser::ContinueStmtContext* ctx) override;
    virtual std::any visitSwitchStmt(TzdLangParser::SwitchStmtContext* ctx) override;
    virtual std::any visitTryCatchStmt(TzdLangParser::TryCatchStmtContext* ctx) override;
    virtual std::any visitThrowStmt(TzdLangParser::ThrowStmtContext* ctx) override;

    virtual std::any visitIfStmt(TzdLangParser::IfStmtContext* ctx) override;
    virtual std::any visitForInit(TzdLangParser::ForInitContext* ctx) override;

    virtual std::any visitRelationalExpr(TzdLangParser::RelationalExprContext* ctx) override;
    virtual std::any visitEqualityExpr(TzdLangParser::EqualityExprContext* ctx) override;
    virtual std::any visitLogicalAndExpr(TzdLangParser::LogicalAndExprContext* ctx) override;
    virtual std::any visitLogicalOrExpr(TzdLangParser::LogicalOrExprContext* ctx) override;
    virtual std::any visitParenExpr(TzdLangParser::ParenExprContext* ctx) override;

    virtual std::any visitCastExpr(TzdLangParser::CastExprContext* ctx) override;

    virtual std::any visitAssignmentExpr(TzdLangParser::AssignmentExprContext* ctx) override;
    virtual std::any visitIdExpr(TzdLangParser::IdExprContext* ctx) override;
    virtual std::any visitIntExpr(TzdLangParser::IntExprContext* ctx) override;
    virtual std::any visitFloatExpr(TzdLangParser::FloatExprContext* ctx) override;
    virtual std::any visitStringExpr(TzdLangParser::StringExprContext* ctx) override;
    virtual std::any visitBoolTrueExpr(TzdLangParser::BoolTrueExprContext* ctx) override;
    virtual std::any visitBoolFalseExpr(TzdLangParser::BoolFalseExprContext* ctx) override;
    virtual std::any visitImportStmt(TzdLangParser::ImportStmtContext* ctx) override;
    virtual std::any visitModuleDeclStmt(TzdLangParser::ModuleDeclStmtContext* ctx) override;
    virtual std::any visitPrintFunExpr(TzdLangParser::PrintFunExprContext* ctx) override;

    virtual std::any visitClassDeclaration(TzdLangParser::ClassDeclarationContext* ctx) override;
    void validateAnnotationUsage(TzdLangParser::AnnotationUsageContext* ctx);
    bool isTypeValid(const std::string& typeName);
    bool checkParamValueType(const std::string& typeName, const TzdValue& val, TzdValue* outConverted = nullptr);
    virtual std::any visitNewExpr(TzdLangParser::NewExprContext* ctx) override;
    virtual std::any visitMemberAccessExpr(TzdLangParser::MemberAccessExprContext* ctx) override;
    virtual std::any visitTypeCheckExpr(TzdLangParser::TypeCheckExprContext* ctx) override;
    void checkSymbolCollision(const std::string& name, antlr4::ParserRuleContext* ctx);
    virtual std::any visitAnnotationDeclaration(TzdLangParser::AnnotationDeclarationContext* ctx) override;
    virtual std::any visitEnumDeclaration(TzdLangParser::EnumDeclarationContext* ctx) override;
    virtual std::any visitSuperExpr(TzdLangParser::SuperExprContext* ctx) override;
    virtual std::any visitCallExpr(TzdLangParser::CallExprContext* ctx) override;
    virtual std::any visitGpuLaunchExpr(TzdLangParser::GpuLaunchExprContext* ctx) override;

    virtual std::any visitNullExpr(TzdLangParser::NullExprContext* ctx) override;
    std::vector<FunctionRedefinedCallback> redefinitionListeners;

    void onFunctionRedefined(FunctionRedefinedCallback cb) {
        redefinitionListeners.push_back(cb);
    }
    static double getAsDouble(std::any value);
    static double getAsDoubleInternal(const TzdValue& v);
    static int64_t getAsInt64(std::any value);
    static int64_t getAsInt64Internal(const TzdValue& v);
    static bool isTruthy(const TzdValue& v);
    static bool valuesEqual(const TzdValue& l, const TzdValue& r);
    static std::string getAsString(const TzdValue& value);
    static std::string getAsString(std::any value);
    static void appendValueToString(std::string& out, const TzdValue& v);

    void compileCurrentContext();

    void* trackJitValue(TzdValue* ptr) {
        m_jitGarbage.push_back(ptr);
        return ptr;
    }

    void clearJitMemory() {
        for (auto p : m_jitGarbage) delete p;
        m_jitGarbage.clear();
    }

    void clearJitError() {
        m_hasJitError = false;
        m_lastJitError.clear();
        m_jitErrorFile.clear();
        m_callDepth = 0;
    }

    void reportJitError(const std::string& msg, size_t line = 0, size_t col = 0, const std::vector<std::string>& trace = {}) {
        if (!m_hasJitError) {
            m_hasJitError = true;
            m_lastJitError = msg;
            if (line > 0) {
                m_jitLine = line;
                m_jitColumn = col;
            }
            if (!m_jitFrameMetaStack.empty() && m_jitFrameMetaStack.back().file && m_jitFrameMetaStack.back().file[0] != '\0') {
                m_jitErrorFile = m_jitFrameMetaStack.back().file;
            } else {
                m_jitErrorFile = !m_debugFileStack.empty() ? m_debugFileStack.back() : "";
            }
            if (!trace.empty()) {
                m_jitErrorTrace = trace;
            } else if (!m_jitFrameMetaStack.empty()) {
                std::vector<std::string> built;
                for (int i = (int)m_jitFrameMetaStack.size() - 1; i >= 0; --i) {
                    const auto& fm = m_jitFrameMetaStack[i];
                    std::string fn = (fm.className && fm.className[0])
                        ? (std::string(fm.className) + "." + (fm.funcName ? fm.funcName : ""))
                        : (fm.funcName ? fm.funcName : "<jit>");
                    size_t ln = (i == (int)m_jitFrameMetaStack.size() - 1)
                        ? (m_jitLine > 0 ? m_jitLine : (size_t)fm.defLine)
                        : (m_jitFrameMetaStack[i + 1].callSiteLine > 0 ? m_jitFrameMetaStack[i + 1].callSiteLine : (size_t)fm.defLine);
                    std::string fpath = (fm.file && fm.file[0]) ? fm.file : "memory";
                    built.push_back(fn + " (" + fpath + (ln > 0 ? ":" + std::to_string(ln) : "") + ") (JIT Compiled)");
                }
                for (int i = (int)m_callStackFrames.size() - 1; i >= 0; --i) {
                    std::string frame = m_callStackFrames[i];
                    if (i == (int)m_callStackFrames.size() - 1 && m_jitFrameMetaStack[0].callSiteLine > 0) {
                        size_t lp = frame.find(") (");
                        size_t cp = (lp != std::string::npos) ? frame.rfind(':', lp) : std::string::npos;
                        if (cp != std::string::npos && lp != std::string::npos && cp < lp) {
                            frame.replace(cp + 1, lp - cp - 1, std::to_string(m_jitFrameMetaStack[0].callSiteLine));
                        }
                    }
                    built.push_back(std::move(frame));
                }
                m_jitErrorTrace = std::move(built);
            } else {
                m_jitErrorTrace = m_callStackFrames;
                if (!m_jitErrorTrace.empty() && m_jitLine > 0) {
                    std::string& top = m_jitErrorTrace.back();
                    size_t lp = top.find(") (");
                    size_t cp = (lp != std::string::npos) ? top.rfind(':', lp) : std::string::npos;
                    if (cp != std::string::npos && lp != std::string::npos && cp < lp) {
                        top.replace(cp + 1, lp - cp - 1, std::to_string(m_jitLine));
                    }
                }
            }
        }
    }

    struct JitFrameMeta {
        const char* funcName = nullptr;
        const char* className = nullptr;
        const char* file = nullptr;
        int defLine = 0;
        size_t callSiteLine = 0;
    };
    std::vector<JitFrameMeta> m_jitFrameMetaStack;

    std::string m_lastJitError;
    std::string m_jitErrorFile;
    bool m_hasJitError = false;
    size_t m_jitLine = 0;
    size_t m_jitColumn = 0;
    std::vector<std::string> m_jitErrorTrace;
    std::unique_ptr<TzdThrowException> m_jitUnhandledThrow;

    std::vector<TzdValue*> m_jitGarbage;
    std::vector<TzdValue> m_currentArgs;
    std::unordered_map<std::string, std::string> m_jitNameToUserMap;
    uint64_t m_funcVersion = 0;
    TzdValue m_lastEvalValue;

    std::vector<std::vector<TzdValue>> m_argFrameStack;
    std::vector<TzdValue*> m_argPtrStack;
    std::vector<TzdCallFrame> m_callFrameStack;

    size_t m_callDepth = 0;
    size_t m_maxCallDepth = 4096;
    bool m_hadRuntimeError = false;
    std::vector<std::string> m_callStackFrames;
    std::vector<std::string> m_debugFileStack;
    mutable std::mutex m_stackTraceMutex;

    void pushCallStack(const std::string& frame, const std::string& sourceFile) {
        std::lock_guard<std::mutex> lock(m_stackTraceMutex);
        m_callStackFrames.push_back(frame);
        m_debugFileStack.push_back(sourceFile);
    }

    void popCallStack() {
        std::lock_guard<std::mutex> lock(m_stackTraceMutex);
        if (!m_callStackFrames.empty()) m_callStackFrames.pop_back();
        if (!m_debugFileStack.empty()) m_debugFileStack.pop_back();
    }

    std::vector<std::string> getCallStackSnapshot() const {
        std::lock_guard<std::mutex> lock(m_stackTraceMutex);
        return m_callStackFrames;
    }

    void checkThreadPause();
    std::string m_currentExecutingFile;
    bool m_silentMode = false;
    bool m_noJit = false; // When true, disable all JIT compilation (interpreter-only mode)
    bool m_antlrTiming = false; // --antlrTime: print ANTLR4 parse timings per script
    bool m_bigTime = false;     // --bigTime: print BIGINT operation phase timings
    bool m_forceGPU = false;    // --forceGPU: force GPU usage for BIGINT ops
    bool m_forceCPU = false;    // --forceCPU: force CPU-only BIGINT ops (no GPU)
    bool m_experimentalCompute = false; // --experimental-compute: use ultra-fast CPU Montgomery NTT engine

    // Bytecode VM integration: when set, script functions are executed
    // via the bytecode VM instead of tree-walking interpretation.
    std::unique_ptr<BytecodeModule> m_bytecodeModule;
    std::unique_ptr<TzdBytecodeVM> m_bytecodeVM;
    bool m_useBytecodeVM = false;

    // When true (--interpreter / --tree-walk), force pure tree-walk: disable
    // JIT (m_noJit) and prevent the bytecode VM from engaging. loadScript()
    // must not re-enable the bytecode VM while this flag is set.
    bool m_forceInterpreter = false;

    // Per-AST-site selector cache. Keyed by the MemberAccessExpr AST node
    // pointer (stable for the lifetime of the loaded module).
    std::unordered_map<const antlr4::ParserRuleContext*, MemberAccessSiteCache> m_memberSelectorCache;

private:
    // Common core shared by callFunction() (script branch) and callMethod()
    // (script branch). Takes the actual receiver separately rather than
    // embedding it in a bound TzdValue, and reads function metadata by
    // reference — no template TzdValue copy. Preserves arg/type checks,
    // stack traces, debugger fallback (skip JIT when g_DebugActive), and JIT
    // behaviour. Scope unwinding is exception-safe for every path.
    TzdValue callScriptFunction(const std::string& name,
        const std::vector<std::string>& params,
        const std::vector<std::string>& paramTypes,
        TzdLangParser::BlockContext* funcBody,
        void (*jittedPtr)(void*, void*),
        TzdInstance* receiver,
        const std::vector<TzdValue>& args,
        const std::string& sourceFile,
        int line,
        std::shared_ptr<std::unordered_map<std::string, TzdValue>> closureScope = nullptr,
        bool isVararg = false,
        const std::string& declaringClass = "");

    // Resolve (and cache) the TzdSelector + member name for a member-access
    // AST site. The cache is keyed by the AST node pointer and is stable for
    // the lifetime of the loaded module; the selector/name are immutable once
    // interned.
    MemberAccessSiteCache& resolveMemberAccessSite(
        antlr4::ParserRuleContext* ctx, const std::string& memberName);
};

extern thread_local TzdInterpreter* g_CurrentInterpreter;

inline TzdRuntimeException::TzdRuntimeException(const std::string& msg, antlr4::Token* token, std::vector<std::string> trace)
    : std::runtime_error(msg),
    line(token ? token->getLine() : 0),
    column(token ? token->getCharPositionInLine() : 0)
{
    if (trace.empty() && g_CurrentInterpreter) {
        stackTrace = g_CurrentInterpreter->getCallStackSnapshot();
    } else {
        stackTrace = std::move(trace);
    }
}

inline TzdRuntimeException::TzdRuntimeException(const std::string& msg, size_t line, size_t column, std::vector<std::string> trace)
    : std::runtime_error(msg),
    line(line),
    column(column)
{
    if (trace.empty() && g_CurrentInterpreter) {
        stackTrace = g_CurrentInterpreter->getCallStackSnapshot();
    } else {
        stackTrace = std::move(trace);
    }
}

inline TzdThrowException::TzdThrowException(TzdValue v, std::vector<std::string> trace)
    : value(std::move(v))
{
    if (trace.empty() && g_CurrentInterpreter) {
        stackTrace = g_CurrentInterpreter->getCallStackSnapshot();
    } else {
        stackTrace = std::move(trace);
    }
}

// ============================================================================
// Tensor lifecycle management hooks (implemented in TzdPyTorch.cpp)
// These are weak/no-op when PyTorch is not linked; TzdValue copy control
// calls them for TENSOR-type values to guarantee zero VRAM leaks.
// ============================================================================
extern "C" void tzdTensorRetain(void* ptr);
extern "C" void tzdTensorRelease(void* ptr);
