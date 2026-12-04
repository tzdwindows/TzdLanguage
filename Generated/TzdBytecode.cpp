// ============================================================================
// TzdBytecode.cpp - Bytecode VM compiler and virtual machine
// Full implementation: AST -> Bytecode compiler (ANTLR visitor) + stack VM.
// ============================================================================

#include "TzdBytecode.h"
#include "TzdBytecodeJIT.h"
#include "../src/TzdGpuJit.h"
#include <iostream>
#include <fstream>
#include <cmath>
#include <stdexcept>
#include <algorithm>
#include <sstream>
#include <iomanip>
#include <chrono>

namespace {

// Local copy of the interpreter's string unescape (the original has internal
// linkage in TzdInterpreter.cpp and is not declared in any header).
std::string bcUnescapeString(const std::string& input) {
    std::string result;
    result.reserve(input.size());
    for (size_t i = 0; i < input.size(); ++i) {
        if (input[i] == '\\' && i + 1 < input.size()) {
            switch (input[i + 1]) {
            case 'n':  result += '\n'; break;
            case 'r':  result += '\r'; break;
            case 't':  result += '\t'; break;
            case '\\': result += '\\'; break;
            case '"':  result += '"';  break;
            case '\'': result += '\''; break;
            case '0':  result += '\0'; break;
            default:   result += input[i + 1]; break;
            }
            ++i;
        } else {
            result += input[i];
        }
    }
    return result;
}

// Strip surrounding quotes from a string literal token's text.
std::string bcStripQuotes(const std::string& s) {
    if (s.size() >= 2 && (s.front() == '"' || s.front() == '\'')) {
        return s.substr(1, s.size() - 2);
    }
    return s;
}

// Convert a TzdValue to its display string, reusing the interpreter's logic
// (which handles arrays/maps/instances/number formatting identically).
std::string bcValueToString(const TzdValue& v) {
    return TzdInterpreter::getAsString(std::any(v));
}

double bcAsDouble(const TzdValue& v) {
    return TzdInterpreter::getAsDoubleInternal(v);
}

bool bcIsIntLike(const TzdValue& v) {
    return v.type >= TzdValue::SBYTE && v.type <= TzdValue::LONG;
}

inline bool vmIsIntLike(const TzdValue& v) {
    return v.type >= TzdValue::SBYTE && v.type <= TzdValue::LONG;
}

inline void vmRelease(VMVal& v) {
    if (v.tag == VMVal::V_INSTANCE) {
        if (v.inst) v.inst->release();
    } else if (v.tag == VMVal::V_BOXED) {
        if (v.boxed && --v.boxed->refCount == 0) {
            delete v.boxed;
        }
    }
    v.tag = VMVal::V_NONE;
}

inline void vmPushCopy(VMVal* sp, const VMVal& src) {
    *sp = src;
    if (src.tag == VMVal::V_INSTANCE) {
        if (src.inst) src.inst->retain();
    } else if (src.tag == VMVal::V_BOXED) {
        if (src.boxed) ++src.boxed->refCount;
    }
}

inline void vmStoreMove(VMVal& dst, VMVal& src) {
    if (dst.tag >= VMVal::V_INSTANCE) vmRelease(dst);
    dst = src;
    src.tag = VMVal::V_NONE;
}

inline VMVal tzdToVM(const TzdValue& v) {
    VMVal r;
    switch (v.type) {
    case TzdValue::INT: case TzdValue::LONG: case TzdValue::SHORT: case TzdValue::SBYTE:
        r.tag = VMVal::V_INT;
        r.iVal = v.lVal;
        break;
    case TzdValue::DOUBLE: case TzdValue::FLOAT:
        r.tag = VMVal::V_DOUBLE;
        r.dVal = v.dVal;
        break;
    case TzdValue::BOOL:
        r.tag = VMVal::V_BOOL;
        r.bVal = v.bVal;
        break;
    case TzdValue::NONE:
        r.tag = VMVal::V_NONE;
        r.iVal = 0;
        break;
    case TzdValue::INSTANCE:
        r.tag = VMVal::V_INSTANCE;
        r.inst = v.instanceVal;
        if (r.inst) r.inst->retain();
        break;
    default:
        r.tag = VMVal::V_BOXED;
        r.boxed = new BoxedVal(v);
        break;
    }
    return r;
}

inline VMVal tzdMoveToVM(TzdValue&& v) {
    VMVal r;
    switch (v.type) {
    case TzdValue::INT: case TzdValue::LONG: case TzdValue::SHORT: case TzdValue::SBYTE:
        r.tag = VMVal::V_INT;
        r.iVal = v.lVal;
        break;
    case TzdValue::DOUBLE: case TzdValue::FLOAT:
        r.tag = VMVal::V_DOUBLE;
        r.dVal = v.dVal;
        break;
    case TzdValue::BOOL:
        r.tag = VMVal::V_BOOL;
        r.bVal = v.bVal;
        break;
    case TzdValue::NONE:
        r.tag = VMVal::V_NONE;
        r.iVal = 0;
        break;
    case TzdValue::INSTANCE:
        r.tag = VMVal::V_INSTANCE;
        r.inst = v.instanceVal;
        v.instanceVal = nullptr;
        v.type = TzdValue::NONE;
        break;
    default:
        r.tag = VMVal::V_BOXED;
        r.boxed = new BoxedVal(std::move(v));
        break;
    }
    return r;
}

inline TzdValue vmToTzd(const VMVal& v) {
    switch (v.tag) {
    case VMVal::V_INT: {
        TzdValue tv;
        tv.type = TzdValue::INT;
        tv.lVal = v.iVal;
        tv.dVal = (double)v.iVal;
        return tv;
    }
    case VMVal::V_DOUBLE:
        return TzdValue(v.dVal);
    case VMVal::V_BOOL:
        return TzdValue(v.bVal);
    case VMVal::V_NONE:
        return TzdValue();
    case VMVal::V_INSTANCE:
        return TzdValue(v.inst);
    case VMVal::V_BOXED:
        return v.boxed ? v.boxed->val : TzdValue();
    }
    return TzdValue();
}

inline TzdValue vmMoveToTzd(VMVal& v) {
    switch (v.tag) {
    case VMVal::V_INT: {
        TzdValue tv;
        tv.type = TzdValue::INT;
        tv.lVal = v.iVal;
        tv.dVal = (double)v.iVal;
        v.tag = VMVal::V_NONE;
        return tv;
    }
    case VMVal::V_DOUBLE: {
        double d = v.dVal;
        v.tag = VMVal::V_NONE;
        return TzdValue(d);
    }
    case VMVal::V_BOOL: {
        bool b = v.bVal;
        v.tag = VMVal::V_NONE;
        return TzdValue(b);
    }
    case VMVal::V_NONE:
        return TzdValue();
    case VMVal::V_INSTANCE: {
        TzdValue tv;
        tv.type = TzdValue::INSTANCE;
        tv.instanceVal = v.inst;
        v.inst = nullptr;
        v.tag = VMVal::V_NONE;
        return tv;
    }
    case VMVal::V_BOXED: {
        if (!v.boxed) { v.tag = VMVal::V_NONE; return TzdValue(); }
        if (v.boxed->refCount == 1) {
            TzdValue tv = std::move(v.boxed->val);
            delete v.boxed;
            v.tag = VMVal::V_NONE;
            return tv;
        }
        TzdValue tv = v.boxed->val;
        --v.boxed->refCount;
        v.tag = VMVal::V_NONE;
        return tv;
    }
    }
    return TzdValue();
}

inline double vmAsDouble(const VMVal& v) {
    switch (v.tag) {
    case VMVal::V_INT: return (double)v.iVal;
    case VMVal::V_DOUBLE: return v.dVal;
    case VMVal::V_BOOL: return v.bVal ? 1.0 : 0.0;
    case VMVal::V_NONE: return 0.0;
    case VMVal::V_BOXED: return v.boxed ? TzdInterpreter::getAsDoubleInternal(v.boxed->val) : 0.0;
    default: return 0.0;
    }
}

inline int64_t vmAsInt64(const VMVal& v) {
    switch (v.tag) {
    case VMVal::V_INT: return v.iVal;
    case VMVal::V_DOUBLE: return (int64_t)v.dVal;
    case VMVal::V_BOOL: return v.bVal ? 1 : 0;
    case VMVal::V_NONE: return 0;
    case VMVal::V_BOXED: return v.boxed ? TzdInterpreter::getAsInt64Internal(v.boxed->val) : 0;
    default: return 0;
    }
}

inline bool vmIsTruthy(const VMVal& v) {
    switch (v.tag) {
    case VMVal::V_BOOL: return v.bVal;
    case VMVal::V_INT: return v.iVal != 0;
    case VMVal::V_DOUBLE: return v.dVal != 0.0;
    case VMVal::V_NONE: return false;
    case VMVal::V_INSTANCE: return v.inst != nullptr;
    case VMVal::V_BOXED: return v.boxed && TzdInterpreter::isTruthy(v.boxed->val);
    }
    return false;
}

inline std::string vmToString(const VMVal& v) {
    switch (v.tag) {
    case VMVal::V_INT: return std::to_string(v.iVal);
    case VMVal::V_BOOL: return v.bVal ? "true" : "false";
    case VMVal::V_NONE: return "null";
    case VMVal::V_DOUBLE: return TzdInterpreter::getAsString(std::any(TzdValue(v.dVal)));
    case VMVal::V_INSTANCE: return TzdInterpreter::getAsString(std::any(TzdValue(v.inst)));
    case VMVal::V_BOXED: return v.boxed ? TzdInterpreter::getAsString(std::any(v.boxed->val)) : "null";
    }
    return "null";
}

// Unwrap ParenExprContext to inner expression
static TzdLangParser::ExpressionContext* unwrapExpr(TzdLangParser::ExpressionContext* expr) {
    while (expr) {
        if (auto p = dynamic_cast<TzdLangParser::ParenExprContext*>(expr)) {
            expr = p->expression();
        } else {
            break;
        }
    }
    return expr;
}

// Try to extract an integer constant from an expression (e.g. 1, -1, 100)
static bool tryGetIntLiteral(TzdLangParser::ExpressionContext* expr, int64_t& outVal) {
    expr = unwrapExpr(expr);
    if (!expr) return false;
    if (auto atomExpr = dynamic_cast<TzdLangParser::AtomExprContext*>(expr)) {
        if (auto intCtx = dynamic_cast<TzdLangParser::IntExprContext*>(atomExpr->atom())) {
            std::string raw = intCtx->getText();
            try {
                outVal = std::stoll(raw, nullptr, 0);
                return true;
            } catch (...) {
                return false;
            }
        }
    }
    return false;
}

// Check if an expression is an identifier referring to the specified variable name
static bool isSameVarId(TzdLangParser::ExpressionContext* expr, const std::string& varName) {
    expr = unwrapExpr(expr);
    if (!expr) return false;
    if (auto atomExpr = dynamic_cast<TzdLangParser::AtomExprContext*>(expr)) {
        if (auto idCtx = dynamic_cast<TzdLangParser::IdExprContext*>(atomExpr->atom())) {
            return idCtx->IDENTIFIER()->getText() == varName;
        }
    }
    return false;
}

// Check if either operand requires BIGFLOAT/BIGINT/RATIONAL arithmetic
static bool bcNeedsBigint(const TzdValue& a, const TzdValue& b) {
    return a.type == TzdValue::BIGINT || b.type == TzdValue::BIGINT ||
           a.type == TzdValue::RATIONAL || b.type == TzdValue::RATIONAL ||
           a.type == TzdValue::BIGFLOAT || b.type == TzdValue::BIGFLOAT;
}

// Perform BIGFLOAT/BIGINT/RATIONAL binary arithmetic: op is '+','-','*','/','%'
static TzdValue bcBigintArith(const TzdValue& a, const TzdValue& b, char op) {
    if (needs_bigfloat(a, b)) {
        std::string sa = to_bigfloat_str(a), sb = to_bigfloat_str(b);
        switch (op) {
            case '+': return make_bigfloat(bigfloat_add(sa, sb));
            case '-': return make_bigfloat(bigfloat_sub(sa, sb));
            case '*': return make_bigfloat(bigfloat_mul(sa, sb));
            case '/': return make_bigfloat(bigfloat_div(sa, sb));
            default: {
                std::string q = bigfloat_floor(bigfloat_div(sa, sb));
                std::string rem = bigfloat_sub(sa, bigfloat_mul(q, sb));
                return make_bigfloat(rem);
            }
        }
    }
    bool useRational = needs_rational(a, b);
    std::string r;
    if (useRational) {
        std::string sa = to_rational_str(a), sb = to_rational_str(b);
        switch (op) {
            case '+': r = rational_add(sa, sb); break;
            case '-': r = rational_sub(sa, sb); break;
            case '*': r = rational_mul(sa, sb); break;
            case '/': {
                std::string bn, bd; rational_parse(sb, bn, bd);
                if (bn == "0") return TzdValue(0LL);
                r = rational_div(sa, sb); break;
            }
            default: r = bigint_mod(to_bigint_str(a), to_bigint_str(b)); break;
        }
    } else {
        std::string sa = to_bigint_str(a), sb = to_bigint_str(b);
        switch (op) {
            case '+': r = bigint_add(sa, sb); break;
            case '-': r = bigint_sub(sa, sb); break;
            case '*': r = bigint_mul(sa, sb); break;
            case '/': if (sb == "0" || sb == "-0") return TzdValue(0LL);
                      r = bigint_div(sa, sb); break;
            case '%': if (sb == "0" || sb == "-0") return TzdValue(0LL);
                      r = bigint_mod(sa, sb); break;
        }
    }
    if (r == "inf") return TzdValue(std::numeric_limits<double>::infinity());
    TzdValue v;
    v.type = (r.find('/') != std::string::npos) ? TzdValue::RATIONAL : TzdValue::BIGINT;
    v.sVal = std::move(r);
    return v;
}

} // namespace

// ============================================================================
// TzdBytecodeCompiler
// ============================================================================
TzdBytecodeCompiler::TzdBytecodeCompiler() : m_localIndex(0) {}

int TzdBytecodeCompiler::addConstant(double v) {
    ConstEntry e;
    e.type = ConstEntry::DOUBLE;
    e.dVal = v;
    m_module.constants.push_back(e);
    return (int)m_module.constants.size() - 1;
}

int TzdBytecodeCompiler::addConstant(const std::string& v) {
    for (size_t i = 0; i < m_module.constants.size(); ++i) {
        if (m_module.constants[i].type == ConstEntry::STRING &&
            m_module.constants[i].sVal == v) {
            return (int)i;
        }
    }
    ConstEntry e;
    e.type = ConstEntry::STRING;
    e.sVal = v;
    m_module.constants.push_back(e);
    return (int)m_module.constants.size() - 1;
}

int TzdBytecodeCompiler::addConstant(int64_t v) {
    ConstEntry e;
    e.type = ConstEntry::INT;
    e.iVal = v;
    m_module.constants.push_back(e);
    return (int)m_module.constants.size() - 1;
}

int TzdBytecodeCompiler::addConstant(bool v) {
    ConstEntry e;
    e.type = ConstEntry::BOOL;
    e.bVal = v;
    m_module.constants.push_back(e);
    return (int)m_module.constants.size() - 1;
}

int TzdBytecodeCompiler::addConstant(const ConstEntry& e) {
    m_module.constants.push_back(e);
    return (int)m_module.constants.size() - 1;
}

void TzdBytecodeCompiler::emit(OpCode op, int32_t arg1, int32_t arg2) {
    if (!m_currentFunc) return;
    auto& code = m_currentFunc->code;
    // Peephole optimization for POP
    if (op == OpCode::POP && code.size() >= 2) {
        // Pattern 1: DUP, STORE_LOCAL -> STORE_LOCAL
        if (code.back().op == OpCode::STORE_LOCAL && code[code.size() - 2].op == OpCode::DUP) {
            Instruction store = code.back();
            code.pop_back();
            code.pop_back();
            code.push_back(store);
            return;
        }
        // Pattern 2: DUP, STORE_VAR -> STORE_VAR
        if (code.back().op == OpCode::STORE_VAR && code[code.size() - 2].op == OpCode::DUP) {
            Instruction store = code.back();
            code.pop_back();
            code.pop_back();
            code.push_back(store);
            return;
        }
        // Pattern 3: INC_LOCAL, LOAD_LOCAL -> INC_LOCAL
        if (code.back().op == OpCode::LOAD_LOCAL && code[code.size() - 2].op == OpCode::INC_LOCAL &&
            code.back().arg1 == code[code.size() - 2].arg1) {
            code.pop_back();
            return;
        }
        // Pattern 4: LOAD_LOCAL, INC_LOCAL -> INC_LOCAL
        if (code.back().op == OpCode::INC_LOCAL && code[code.size() - 2].op == OpCode::LOAD_LOCAL &&
            code.back().arg1 == code[code.size() - 2].arg1) {
            Instruction inc = code.back();
            code.pop_back();
            code.pop_back();
            code.push_back(inc);
            return;
        }
    }
    Instruction instr;
    instr.op = op;
    instr.arg1 = arg1;
    instr.arg2 = arg2;
    code.push_back(instr);
}

size_t TzdBytecodeCompiler::here() const {
    return m_currentFunc ? m_currentFunc->code.size() : 0;
}

size_t TzdBytecodeCompiler::emitJump(OpCode op) {
    size_t idx = here();
    emit(op, 0);
    return idx;
}

void TzdBytecodeCompiler::patchJump(size_t instrIdx, int32_t target) {
    if (!m_currentFunc || instrIdx >= m_currentFunc->code.size()) return;
    m_currentFunc->code[instrIdx].arg1 = target;
}

int TzdBytecodeCompiler::resolveLocal(const std::string& name) const {
    for (auto it = m_scopeStack.rbegin(); it != m_scopeStack.rend(); ++it) {
        auto f = it->find(name);
        if (f != it->end()) return f->second;
    }
    return -1;
}

int TzdBytecodeCompiler::declareLocal(const std::string& name) {
    int slot = m_localIndex++;
    if (m_scopeStack.empty()) m_scopeStack.push_back({});
    m_scopeStack.back()[name] = slot;
    if (m_currentFunc) {
        if ((int)m_currentFunc->localNames.size() <= slot)
            m_currentFunc->localNames.resize(slot + 1);
        m_currentFunc->localNames[slot] = name;
    }
    return slot;
}

void TzdBytecodeCompiler::setLocalType(int slot, LocalType type) {
    if (!m_currentFunc) return;
    // Grow localTypes if needed
    if ((int)m_currentFunc->localTypes.size() <= slot)
        m_currentFunc->localTypes.resize(slot + 1, LocalType::Unknown);
    m_currentFunc->localTypes[slot] = type;
}

void TzdBytecodeCompiler::setLocalDeclaredType(int slot, const std::string& name, const std::string& declaredType) {
    if (!m_currentFunc) return;
    if ((int)m_currentFunc->localDeclaredTypes.size() <= slot) {
        m_currentFunc->localDeclaredTypes.resize(slot + 1);
        m_currentFunc->localNames.resize(slot + 1);
    }
    m_currentFunc->localDeclaredTypes[slot] = declaredType;
    m_currentFunc->localNames[slot] = name;
    if (!declaredType.empty()) m_currentFunc->hasDeclaredTypes = true;
}

void TzdBytecodeCompiler::pushScope() {
    m_scopeStack.push_back({});
}

void TzdBytecodeCompiler::popScope() {
    if (!m_scopeStack.empty()) m_scopeStack.pop_back();
}

void TzdBytecodeCompiler::beginFunction(const std::string& name, int paramCount) {
    m_module.functions.push_back(BytecodeFunc{});
    m_currentFuncIdx = m_module.functions.size() - 1;
    m_currentFunc = &m_module.functions.back();
    m_currentFunc->name = name;
    m_currentFunc->paramCount = paramCount;
    m_currentFunc->localCount = 0;
    m_localIndex = 0;
    m_scopeStack.clear();
    m_scopeStack.push_back({}); // function scope
    m_moduleFuncNames[name] = m_currentFuncIdx;
    m_module.funcIndex[name] = m_currentFuncIdx;
}

void TzdBytecodeCompiler::endFunction(bool /*emitReturn*/) {
    if (m_currentFunc) {
        // Guarantee every function ends with an explicit return.
        if (m_currentFunc->code.empty() ||
            m_currentFunc->code.back().op != OpCode::RET_VOID) {
            emit(OpCode::RET_VOID);
        }
        m_currentFunc->localCount = m_localIndex;
    }
    m_currentFunc = nullptr;
    m_currentFuncIdx = (size_t)-1;
    m_scopeStack.clear();
}

bool TzdBytecodeCompiler::isModuleFunction(const std::string& name) const {
    return m_moduleFuncNames.find(name) != m_moduleFuncNames.end();
}

std::string TzdBytecodeCompiler::getQualifiedName(
    TzdLangParser::QualifiedNameContext* ctx) const {
    return ctx ? ctx->getText() : "";
}

std::vector<std::string> TzdBytecodeCompiler::extractParamNames(
    TzdLangParser::ParamListContext* pl) const {
    std::vector<std::string> names;
    if (!pl) return names;
    for (auto p : pl->param()) {
        if (p->ELLIPSIS()) {
            throw std::runtime_error("Bytecode compiler does not support varargs");
        }
        if (p->IDENTIFIER()) names.push_back(p->IDENTIFIER()->getText());
        else names.push_back(p->getText());
    }
    return names;
}

BytecodeModule TzdBytecodeCompiler::compile(TzdLangParser::ProgramContext* tree, const std::string& sourceCode) {
    BytecodeModule mod;
    mod.name = "main";
    mod.sourceCode = sourceCode;
    compileInto(mod, tree, sourceCode);
    return mod;
}

void TzdBytecodeCompiler::compileInto(BytecodeModule& targetMod, TzdLangParser::ProgramContext* tree, const std::string& sourceCode) {
    const size_t prevFuncCount = targetMod.functions.size();
    const size_t prevConstCount = targetMod.constants.size();
    const auto prevFuncIndex = targetMod.funcIndex;
    const std::string prevSourceCode = targetMod.sourceCode;

    m_module = std::move(targetMod);
    if (m_module.name.empty()) m_module.name = "main";
    if (!sourceCode.empty()) {
        if (m_module.sourceCode.empty()) m_module.sourceCode = sourceCode;
        else m_module.sourceCode += "\n" + sourceCode;
    }

    m_moduleFuncNames.clear();
    for (const auto& kv : m_module.funcIndex) {
        m_moduleFuncNames[kv.first] = kv.second;
    }

    try {
    std::vector<TzdLangParser::StatementContext*> declStmts;
    if (tree) {
        for (auto stmt : tree->statement()) {
            if (auto modStmt = dynamic_cast<TzdLangParser::ModuleDeclStmtContext*>(stmt)) {
                if (modStmt->moduleDeclaration() && modStmt->moduleDeclaration()->block()) {
                    for (auto mstmt : modStmt->moduleDeclaration()->block()->statement()) {
                        declStmts.push_back(mstmt);
                    }
                }
            } else {
                declStmts.push_back(stmt);
            }
        }
    }

    // Pre-register all top-level function names so forward references resolve.
    for (auto stmt : declStmts) {
        if (auto funStmt = dynamic_cast<TzdLangParser::FunDeclStmtContext*>(stmt)) {
            auto fdecl = funStmt->functionDeclaration();
            if (!fdecl || tzd_gpu::TzdGpuJitManager::isJitToGpuFunction(fdecl)) continue;
            if (fdecl->paramList()) {
                for (auto p : fdecl->paramList()->param()) {
                    if (p->ELLIPSIS()) {
                        throw std::runtime_error("Bytecode compiler does not support varargs");
                    }
                }
            }
            std::string fname = fdecl->IDENTIFIER()->getText();
            m_moduleFuncNames[fname] = (size_t)-1; // placeholder
        }
    }

    // Phase 1: emit top-level code into __main__.
    beginFunction("__main__", 0);
    if (tree) visit(tree);
    endFunction(true);

    // Phase 2: compile each function body and class methods/constructors into their own BytecodeFunc.
    for (auto stmt : declStmts) {
            if (auto funStmt = dynamic_cast<TzdLangParser::FunDeclStmtContext*>(stmt)) {
                visit(funStmt);
            } else if (auto clsStmt = dynamic_cast<TzdLangParser::ClassDeclStmtContext*>(stmt)) {
                auto* clsDecl = clsStmt->classDeclaration();
                if (!clsDecl || !clsDecl->qualifiedName(0) || !clsDecl->classBody()) continue;
                std::string clsName = clsDecl->qualifiedName(0)->getText();
                for (auto* mem : clsDecl->classBody()->classMember()) {
                    auto* memberDecl = mem ? mem->memberDecl() : nullptr;
                    if (!memberDecl) continue;
                    if (auto* ctor = dynamic_cast<TzdLangParser::ConstructorDeclContext*>(memberDecl)) {
                        if (!ctor->block() || ctor->block()->getText().find("super(") != std::string::npos) continue;
                        auto params = extractParamNames(ctor->paramList());
                        std::string fnName = clsName + "::ctor_" + std::to_string(params.size());
                        size_t savedFuncIdx = m_currentFuncIdx;
                        int savedLocal = m_localIndex;
                        auto savedScopes = m_scopeStack;
                        auto savedLoops = m_loops;
                        beginFunction(fnName, 1 + (int)params.size());
                        declareLocal("this");
                        std::vector<std::string> allParams = {"this"};
                        for (size_t i = 0; i < params.size(); ++i) {
                            int pSlot = declareLocal(params[i]);
                            allParams.push_back(params[i]);
                            if (ctor->paramList() && i < ctor->paramList()->param().size()) {
                                auto pCtx = ctor->paramList()->param(i);
                                if (pCtx->typeType()) setLocalDeclaredType(pSlot, params[i], pCtx->typeType()->getText());
                            }
                        }
                        m_currentFunc->paramNames = allParams;
                        visit(ctor->block());
                        emit(OpCode::LOAD_LOCAL, 0);
                        emit(OpCode::RET);
                        endFunction(false);
                        m_currentFuncIdx = savedFuncIdx;
                        m_currentFunc = (savedFuncIdx != (size_t)-1) ? &m_module.functions[savedFuncIdx] : nullptr;
                        m_localIndex = savedLocal;
                        m_scopeStack = std::move(savedScopes);
                        m_loops = std::move(savedLoops);
                    } else if (auto* meth = dynamic_cast<TzdLangParser::MethodDeclContext*>(memberDecl)) {
                        if (!meth->block() || !meth->IDENTIFIER()) continue;
                        std::string mName = meth->IDENTIFIER()->getText();
                        auto params = extractParamNames(meth->paramList());
                        std::string fnName = clsName + "::" + mName;
                        size_t savedFuncIdx = m_currentFuncIdx;
                        int savedLocal = m_localIndex;
                        auto savedScopes = m_scopeStack;
                        auto savedLoops = m_loops;
                        beginFunction(fnName, 1 + (int)params.size());
                        if (meth->typeType()) m_currentFunc->returnType = meth->typeType()->getText();
                        declareLocal("this");
                        std::vector<std::string> allParams = {"this"};
                        for (size_t i = 0; i < params.size(); ++i) {
                            int pSlot = declareLocal(params[i]);
                            allParams.push_back(params[i]);
                            if (meth->paramList() && i < meth->paramList()->param().size()) {
                                auto pCtx = meth->paramList()->param(i);
                                if (pCtx->typeType()) setLocalDeclaredType(pSlot, params[i], pCtx->typeType()->getText());
                            }
                        }
                        m_currentFunc->paramNames = allParams;
                        visit(meth->block());
                        endFunction(true);
                        m_currentFuncIdx = savedFuncIdx;
                        m_currentFunc = (savedFuncIdx != (size_t)-1) ? &m_module.functions[savedFuncIdx] : nullptr;
                        m_localIndex = savedLocal;
                        m_scopeStack = std::move(savedScopes);
                        m_loops = std::move(savedLoops);
                    }
                }
            }
        }

    // Phase 3: verify bytecode and compute maxStackDepth (only newly compiled functions)
    std::string verifyErr;
    if (!verifyModule(m_module, &verifyErr, prevFuncCount)) {
        std::cerr << "[Bytecode Verifier] " << verifyErr << std::endl;
        throw std::runtime_error(verifyErr);
    }

    // Phase 4: peephole optimization & superinstruction fusion (only newly compiled functions)
    peepholeOptimize(m_module, prevFuncCount);

    targetMod = std::move(m_module);
    } catch (...) {
        m_module.functions.resize(prevFuncCount);
        m_module.constants.resize(prevConstCount);
        m_module.funcIndex = std::move(prevFuncIndex);
        m_module.sourceCode = prevSourceCode;
        targetMod = std::move(m_module);
        throw;
    }
}

void TzdBytecodeCompiler::peepholeOptimize(BytecodeModule& mod, size_t startFuncIdx) {
    auto isJumpOp = [](OpCode op) {
        return op == OpCode::JMP || op == OpCode::JMP_FALSE || op == OpCode::JMP_TRUE ||
               op == OpCode::TRY ||
               (op >= OpCode::LT_JMP_FALSE && op <= OpCode::NE_JMP_FALSE);
    };
    auto isLocalJumpOp = [](OpCode op) {
        return op >= OpCode::LOCAL_LT_IMM_JF && op <= OpCode::LOCAL_GE_LOCAL_JF;
    };

    for (size_t fi = startFuncIdx; fi < mod.functions.size(); ++fi) {
        auto& f = mod.functions[fi];
        f.hasDeclaredTypes = false;
        for (const auto& dt : f.localDeclaredTypes) {
            if (!dt.empty()) { f.hasDeclaredTypes = true; break; }
        }

        // Pass 1: Promote int32 PUSH_INT -> PUSH_I32 and pre-resolve CALL_FUNC
        for (auto& ins : f.code) {
            if (ins.op == OpCode::PUSH_INT && ins.arg1 >= 0 && ins.arg1 < (int32_t)mod.constants.size()) {
                const ConstEntry& c = mod.constants[ins.arg1];
                if (c.type == ConstEntry::INT && c.iVal >= INT32_MIN && c.iVal <= INT32_MAX) {
                    ins.op = OpCode::PUSH_I32;
                    ins.arg1 = (int32_t)c.iVal;
                }
            } else if (ins.op == OpCode::CALL_FUNC && ins.arg1 >= 0 && ins.arg1 < (int32_t)mod.constants.size()) {
                const std::string& name = mod.constants[ins.arg1].sVal;
                if (name == "clock" && ins.arg2 == 0) {
                    ins.cache = -3;
                } else if (name == "toString" && ins.arg2 == 1) {
                    ins.cache = -4;
                } else {
                    auto it = mod.funcIndex.find(name);
                    if (it != mod.funcIndex.end()) {
                        ins.cache = (int32_t)it->second;
                    }
                }
            }
        }

        // Pass 2 & 3: Fuse patterns without crossing jump targets
        for (int pass = 0; pass < 2; ++pass) {
            size_t n = f.code.size();
            if (n < 2) break;

            std::vector<bool> isTarget(n + 1, false);
            for (size_t i = 0; i < n; ++i) {
                const auto& ins = f.code[i];
                if (isJumpOp(ins.op) && ins.arg1 >= 0 && ins.arg1 <= (int32_t)n) {
                    isTarget[ins.arg1] = true;
                } else if (isLocalJumpOp(ins.op) && ins.cache >= 0 && ins.cache <= (int32_t)n) {
                    isTarget[ins.cache] = true;
                }
            }

            std::vector<Instruction> out;
            out.reserve(n);
            std::vector<int32_t> oldToNew(n + 1, 0);

            size_t i = 0;
            while (i < n) {
                oldToNew[i] = (int32_t)out.size();
                const Instruction& c0 = f.code[i];

                // 4-instruction patterns
                if (i + 3 < n && !isTarget[i + 1] && !isTarget[i + 2] && !isTarget[i + 3]) {
                    const Instruction& c1 = f.code[i + 1];
                    const Instruction& c2 = f.code[i + 2];
                    const Instruction& c3 = f.code[i + 3];

                    if (c0.op == OpCode::LOAD_LOCAL && c1.op == OpCode::PUSH_I32 && c3.op == OpCode::JMP_FALSE &&
                        (c2.op >= OpCode::EQ && c2.op <= OpCode::GE)) {
                        OpCode fusedOp = OpCode::LOCAL_LT_IMM_JF;
                        bool ok = true;
                        switch (c2.op) {
                        case OpCode::LT: fusedOp = OpCode::LOCAL_LT_IMM_JF; break;
                        case OpCode::LE: fusedOp = OpCode::LOCAL_LE_IMM_JF; break;
                        case OpCode::GT: fusedOp = OpCode::LOCAL_GT_IMM_JF; break;
                        case OpCode::GE: fusedOp = OpCode::LOCAL_GE_IMM_JF; break;
                        case OpCode::EQ: fusedOp = OpCode::LOCAL_EQ_IMM_JF; break;
                        case OpCode::NE: fusedOp = OpCode::LOCAL_NE_IMM_JF; break;
                        default: ok = false; break;
                        }
                        if (ok) {
                            Instruction fused{fusedOp, c0.arg1, c1.arg1, c3.arg1, nullptr, -1};
                            out.push_back(fused);
                            i += 4;
                            continue;
                        }
                    }

                    if (c0.op == OpCode::LOAD_LOCAL && c1.op == OpCode::LOAD_LOCAL && c3.op == OpCode::JMP_FALSE &&
                        (c2.op >= OpCode::LT && c2.op <= OpCode::GE)) {
                        OpCode fusedOp = OpCode::LOCAL_LT_LOCAL_JF;
                        switch (c2.op) {
                        case OpCode::LT: fusedOp = OpCode::LOCAL_LT_LOCAL_JF; break;
                        case OpCode::LE: fusedOp = OpCode::LOCAL_LE_LOCAL_JF; break;
                        case OpCode::GT: fusedOp = OpCode::LOCAL_GT_LOCAL_JF; break;
                        case OpCode::GE: fusedOp = OpCode::LOCAL_GE_LOCAL_JF; break;
                        default: break;
                        }
                        Instruction fused{fusedOp, c0.arg1, c1.arg1, c3.arg1, nullptr, -1};
                        out.push_back(fused);
                        i += 4;
                        continue;
                    }

                    if (!f.hasDeclaredTypes &&
                        c0.op == OpCode::LOAD_LOCAL && c1.op == OpCode::LOAD_LOCAL &&
                        c2.op == OpCode::ADD && c3.op == OpCode::STORE_LOCAL &&
                        c0.arg1 == c3.arg1) {
                        Instruction fused{OpCode::ADD_LOCAL_TO_LOCAL, c0.arg1, c1.arg1, -1, nullptr, -1};
                        out.push_back(fused);
                        i += 4;
                        continue;
                    }
                    if (c0.op == OpCode::LOAD_LOCAL && c1.op == OpCode::LOAD_LOCAL &&
                        c2.op == OpCode::STORE_MEMBER && c3.op == OpCode::POP) {
                        Instruction fused{OpCode::STORE_LOCAL_MEMBER_LOCAL, c0.arg1, c1.arg1, c2.arg1, nullptr, -1};
                        out.push_back(fused);
                        i += 4;
                        continue;
                    }
                }

                // 3-instruction patterns
                if (i + 2 < n && !isTarget[i + 1] && !isTarget[i + 2]) {
                    const Instruction& c1 = f.code[i + 1];
                    const Instruction& c2 = f.code[i + 2];

                    if (c0.op == OpCode::DUP && c1.op == OpCode::STORE_LOCAL && c2.op == OpCode::POP) {
                        out.push_back(c1);
                        i += 3;
                        continue;
                    }
                    if (c0.op == OpCode::LOAD_LOCAL && c1.op == OpCode::PUSH_I32 && c2.op == OpCode::SUB) {
                        Instruction fused{OpCode::LOCAL_SUB_IMM, c0.arg1, c1.arg1, -1, nullptr, -1};
                        out.push_back(fused);
                        i += 3;
                        continue;
                    }
                    if (c0.op == OpCode::LOAD_LOCAL && c1.op == OpCode::PUSH_I32 && c2.op == OpCode::ADD) {
                        Instruction fused{OpCode::LOCAL_ADD_IMM, c0.arg1, c1.arg1, -1, nullptr, -1};
                        out.push_back(fused);
                        i += 3;
                        continue;
                    }
                }

                // 2-instruction patterns
                if (i + 1 < n && !isTarget[i + 1]) {
                    const Instruction& c1 = f.code[i + 1];
                    if (c0.op == OpCode::LOAD_LOCAL && c1.op == OpCode::POP) {
                        i += 2;
                        continue;
                    }
                    if (c0.op == OpCode::LOAD_LOCAL && c1.op == OpCode::LOAD_MEMBER) {
                        Instruction fused{OpCode::LOAD_LOCAL_MEMBER, c0.arg1, c1.arg1, -1, nullptr, -1};
                        out.push_back(fused);
                        i += 2;
                        continue;
                    }
                    if (c0.op == OpCode::LOAD_LOCAL && c1.op == OpCode::RET) {
                        Instruction fused{OpCode::RET_LOCAL, c0.arg1, 0, -1, nullptr, -1};
                        out.push_back(fused);
                        i += 2;
                        continue;
                    }
                    if (c1.op == OpCode::JMP_FALSE && (c0.op >= OpCode::EQ && c0.op <= OpCode::GE)) {
                        OpCode fusedOp = OpCode::LT_JMP_FALSE;
                        switch (c0.op) {
                        case OpCode::LT: fusedOp = OpCode::LT_JMP_FALSE; break;
                        case OpCode::LE: fusedOp = OpCode::LE_JMP_FALSE; break;
                        case OpCode::GT: fusedOp = OpCode::GT_JMP_FALSE; break;
                        case OpCode::GE: fusedOp = OpCode::GE_JMP_FALSE; break;
                        case OpCode::EQ: fusedOp = OpCode::EQ_JMP_FALSE; break;
                        case OpCode::NE: fusedOp = OpCode::NE_JMP_FALSE; break;
                        default: break;
                        }
                        Instruction fused{fusedOp, c1.arg1, 0, -1, nullptr, -1};
                        out.push_back(fused);
                        i += 2;
                        continue;
                    }
                }

                out.push_back(c0);
                ++i;
            }
            oldToNew[n] = (int32_t)out.size();

            // Remap jump targets
            for (auto& ins : out) {
                if (isJumpOp(ins.op) && ins.arg1 >= 0 && ins.arg1 <= (int32_t)n) {
                    ins.arg1 = oldToNew[ins.arg1];
                } else if (isLocalJumpOp(ins.op) && ins.cache >= 0 && ins.cache <= (int32_t)n) {
                    ins.cache = oldToNew[ins.cache];
                }
            }
            f.code = std::move(out);
        }
    }
}

// ============================================================================
// Bytecode Verifier — validates jump targets, constant indices, stack underflow,
// and computes maxStackDepth for each function.
// ============================================================================
static int stackDelta(OpCode op, int32_t arg1, int32_t arg2) {
    switch (op) {
    // Constants: +1
    case OpCode::PUSH_DOUBLE: case OpCode::PUSH_INT:
    case OpCode::PUSH_STRING: case OpCode::PUSH_BOOL:
    case OpCode::PUSH_NULL:
        return 1;

    // Variables: LOAD +1, STORE -1
    case OpCode::LOAD_LOCAL: case OpCode::LOAD_VAR:
        return 1;
    case OpCode::STORE_LOCAL: case OpCode::STORE_VAR:
        return -1;

    // Binary arithmetic/comparison: -1 (pop 2, push 1)
    case OpCode::ADD: case OpCode::SUB: case OpCode::MUL: case OpCode::DIV:
    case OpCode::MOD: case OpCode::POW:
    case OpCode::EQ: case OpCode::NE: case OpCode::LT: case OpCode::LE:
    case OpCode::GT: case OpCode::GE:
    case OpCode::AND: case OpCode::OR:
        return -1;

    // Unary: 0 (pop 1, push 1)
    case OpCode::NEG: case OpCode::NOT:
        return 0;

    // Control flow: JMP_FALSE/JMP_TRUE pop 1
    case OpCode::JMP:
        return 0;
    case OpCode::JMP_FALSE: case OpCode::JMP_TRUE:
        return -1;

    // Calls: pop argc, pop callee/obj, push result = -argc (CALL_FUNC) or -argc-1+1 = -argc (CALL_METHOD)
    case OpCode::CALL_FUNC:
        return -arg2 + 1;  // pop argc args, push result
    case OpCode::CALL_NATIVE:
        return -arg2 + 1;
    case OpCode::CALL_METHOD:
        return -arg2 - 1 + 1;  // pop argc args + receiver, push result
    case OpCode::CALL_VALUE:
        return -arg1 - 1 + 1;  // pop argc args + callee, push result

    // RET: pop 1, RET_VOID: 0
    case OpCode::RET:
        return -1;
    case OpCode::RET_VOID:
        return 0;

    // Stack ops: POP -1, DUP +1
    case OpCode::POP:
        return -1;
    case OpCode::DUP:
        return 1;

    // PRINT: pop argc, push null = -argc + 1
    case OpCode::PRINT:
        return -arg1 + 1;

    // THROW: pop 1
    case OpCode::THROW:
        return -1;

    // SCOPE: no effect
    case OpCode::SCOPE_PUSH: case OpCode::SCOPE_POP:
        return 0;

    // Member: LOAD pops 1 pushes 1 = 0; STORE pops 2 pushes 1 = -1
    case OpCode::LOAD_MEMBER:
        return 0;
    case OpCode::STORE_MEMBER:
        return -1;
    case OpCode::LOAD_LOCAL_MEMBER:
        return 1;
    case OpCode::STORE_LOCAL_MEMBER_LOCAL:
        return 0;

    // Index: LOAD pops 2 pushes 1 = -1; STORE pops 3 pushes 2 = -1
    case OpCode::LOAD_INDEX:
        return -1;
    case OpCode::STORE_INDEX:
        return -1;  // pops val, idx, container; pushes val + container

    // NEW_OBJECT: pop argc, push instance
    case OpCode::NEW_OBJECT:
        return -arg2 + 1;

    // MAKE_ARRAY: pop count, push array
    case OpCode::MAKE_ARRAY:
        return -arg1 + 1;
    case OpCode::MAKE_MAP:
        return -(arg1 * 2) + 1;

    // TRY/TRY_END: no stack effect
    case OpCode::TRY: case OpCode::TRY_END:
        return 0;

    case OpCode::INC_LOCAL:
        return 0;
    case OpCode::GPU_LAUNCH:
        return -arg2 - 2 + 1;

    case OpCode::HALT:
        return 0;
    }
    return 0;
}

static bool isJumpOp(OpCode op) {
    return op == OpCode::JMP || op == OpCode::JMP_FALSE || op == OpCode::JMP_TRUE;
}

static bool usesConstantOp(OpCode op) {
    switch (op) {
    case OpCode::PUSH_DOUBLE: case OpCode::PUSH_INT:
    case OpCode::PUSH_STRING: case OpCode::PUSH_BOOL:
    case OpCode::LOAD_VAR: case OpCode::STORE_VAR:
    case OpCode::CALL_FUNC: case OpCode::CALL_NATIVE: case OpCode::CALL_METHOD:
    case OpCode::LOAD_MEMBER: case OpCode::STORE_MEMBER:
    case OpCode::NEW_OBJECT: case OpCode::GPU_LAUNCH:
        return true;
    default:
        return false;
    }
}

static bool usesLocalOp(OpCode op) {
    return op == OpCode::LOAD_LOCAL || op == OpCode::STORE_LOCAL || op == OpCode::INC_LOCAL;
}

bool TzdBytecodeCompiler::verifyModule(BytecodeModule& mod, std::string* errMsg, size_t startFuncIdx) {
    for (size_t fi = startFuncIdx; fi < mod.functions.size(); ++fi) {
        BytecodeFunc& f = mod.functions[fi];
        int32_t stackDepth = 0;
        int32_t maxDepth = 0;
        int32_t localLimit = (f.localCount > f.paramCount ? f.localCount : f.paramCount);
        std::unordered_set<size_t> catchTargets;

        for (size_t i = 0; i < f.code.size(); ++i) {
            const Instruction& ins = f.code[i];
            if (ins.op == OpCode::TRY && ins.arg1 >= 0) {
                catchTargets.insert((size_t)ins.arg1);
            }
            if (catchTargets.count(i)) {
                stackDepth += 1;
                if (stackDepth > maxDepth) maxDepth = stackDepth;
            }

            // 1. Constant index bounds check
            if (usesConstantOp(ins.op) && ins.arg1 >= (int32_t)mod.constants.size()) {
                if (errMsg) *errMsg = "Bytecode verification failed: constant index " +
                    std::to_string(ins.arg1) + " out of bounds in function " + f.name;
                return false;
            }

            // 2. Jump target bounds check
            if (isJumpOp(ins.op) && (ins.arg1 < 0 || ins.arg1 >= (int32_t)f.code.size())) {
                if (errMsg) *errMsg = "Bytecode verification failed: jump target " +
                    std::to_string(ins.arg1) + " out of bounds in function " + f.name;
                return false;
            }

            // 3. Local slot index bounds check
            if (usesLocalOp(ins.op) && ins.arg1 >= localLimit) {
                if (errMsg) *errMsg = "Bytecode verification failed: local slot " +
                    std::to_string(ins.arg1) + " out of bounds in function " + f.name;
                return false;
            }

            // 4. Stack underflow check
            int delta = stackDelta(ins.op, ins.arg1, ins.arg2);
            stackDepth += delta;
            if (stackDepth < 0) {
                if (errMsg) *errMsg = "Bytecode verification failed: stack underflow at " +
                    f.name + ":" + std::to_string(i);
                return false;
            }
            if (stackDepth > maxDepth) maxDepth = stackDepth;
        }

        // 5. Compute and store maxStackDepth
        f.maxStackDepth = maxDepth;

        // 6. Initialize localTypes with Unknown
        if (f.localTypes.empty() && localLimit > 0) {
            f.localTypes.resize(localLimit, LocalType::Unknown);
        }
    }
    return true;
}
std::any TzdBytecodeCompiler::visitProgram(TzdLangParser::ProgramContext* ctx) {
    for (auto stmt : ctx->statement()) {
        // Skip declaration statements — they're handled by the interpreter
        // during executeBytecodeFile (via sourceCode re-parsing).
        if (dynamic_cast<TzdLangParser::FunDeclStmtContext*>(stmt)) continue;
        if (dynamic_cast<TzdLangParser::ClassDeclStmtContext*>(stmt)) continue;
        if (dynamic_cast<TzdLangParser::EnumDeclStmtContext*>(stmt)) continue;
        if (dynamic_cast<TzdLangParser::AnnotationDeclStmtContext*>(stmt)) continue;
        if (dynamic_cast<TzdLangParser::NativeFunDeclStmtContext*>(stmt)) continue;
        if (dynamic_cast<TzdLangParser::ImportStmtContext*>(stmt)) continue;
        visit(stmt);
    }
    return std::any();
}

std::any TzdBytecodeCompiler::visitBlockStmt(TzdLangParser::BlockStmtContext* ctx) {
    if (ctx->block()) visit(ctx->block());
    return std::any();
}

std::any TzdBytecodeCompiler::visitModuleDeclStmt(TzdLangParser::ModuleDeclStmtContext* ctx) {
    if (ctx && ctx->moduleDeclaration() && ctx->moduleDeclaration()->block()) {
        for (auto stmt : ctx->moduleDeclaration()->block()->statement()) {
            if (dynamic_cast<TzdLangParser::FunDeclStmtContext*>(stmt) ||
                dynamic_cast<TzdLangParser::ClassDeclStmtContext*>(stmt)) {
                continue;
            }
            visit(stmt);
        }
    }
    return std::any();
}

std::any TzdBytecodeCompiler::visitBlock(TzdLangParser::BlockContext* ctx) {
    pushScope();
    for (auto stmt : ctx->statement()) {
        visit(stmt);
    }
    popScope();
    return std::any();
}

std::any TzdBytecodeCompiler::visitFunDeclStmt(TzdLangParser::FunDeclStmtContext* ctx) {
    auto fdecl = ctx->functionDeclaration();
    if (!fdecl || tzd_gpu::TzdGpuJitManager::isJitToGpuFunction(fdecl)) return std::any();

    std::string fname = fdecl->IDENTIFIER()->getText();
    auto params = extractParamNames(fdecl->paramList());

    // Save the caller's compilation context (use index, not pointer,
    // because beginFunction may push_back and invalidate the pointer).
    size_t savedFuncIdx = m_currentFuncIdx;
    int savedLocal = m_localIndex;
    auto savedScopes = m_scopeStack;
    auto savedLoops = m_loops;

    beginFunction(fname, (int)params.size());
    if (fdecl->typeType()) m_currentFunc->returnType = fdecl->typeType()->getText();
    for (size_t i = 0; i < params.size(); ++i) {
        int pSlot = declareLocal(params[i]);
        if (fdecl->paramList() && i < fdecl->paramList()->param().size()) {
            auto pCtx = fdecl->paramList()->param(i);
            if (pCtx->typeType()) {
                setLocalDeclaredType(pSlot, params[i], pCtx->typeType()->getText());
            }
        }
    }
    m_currentFunc->paramNames = params; // for closure scope storage

    if (fdecl->block()) visit(fdecl->block());

    endFunction(true);

    // Restore caller context (re-fetch pointer from stable index).
    m_currentFuncIdx = savedFuncIdx;
    m_currentFunc = (savedFuncIdx != (size_t)-1) ? &m_module.functions[savedFuncIdx] : nullptr;
    m_localIndex = savedLocal;
    m_scopeStack = std::move(savedScopes);
    m_loops = std::move(savedLoops);
    return std::any();
}

std::any TzdBytecodeCompiler::visitVarDeclStmt(TzdLangParser::VarDeclStmtContext* ctx) {
    return visit(ctx->variableDeclaration());
}

std::any TzdBytecodeCompiler::visitTupleUnpackStmt(TzdLangParser::TupleUnpackStmtContext* ctx) {
    visit(ctx->expression());
    auto ids = ctx->IDENTIFIER();
    for (size_t i = 0; i < ids.size(); ++i) {
        std::string name = ids[i]->getText();
        emit(OpCode::DUP);
        emit(OpCode::PUSH_INT, addConstant((int64_t)i));
        emit(OpCode::LOAD_INDEX);
        if (m_currentFunc && m_currentFunc->name == "__main__") {
            emit(OpCode::STORE_VAR, addConstant(name));
        } else {
            int slot = ctx->KW_VAR() ? -1 : resolveLocal(name);
            if (slot < 0) {
                slot = declareLocal(name);
                setLocalType(slot, LocalType::Unknown);
            }
            emit(OpCode::DUP);
            emit(OpCode::STORE_LOCAL, slot);
            emit(OpCode::STORE_VAR, addConstant(name));
        }
    }
    emit(OpCode::POP);
    return std::any();
}

std::any TzdBytecodeCompiler::visitVariableDeclaration(
    TzdLangParser::VariableDeclarationContext* ctx) {
    std::string name = ctx->IDENTIFIER()->getText();

    // In __main__ function, use global storage so all functions can access
    if (m_currentFunc && m_currentFunc->name == "__main__") {
        if (ctx->expression()) {
            visit(ctx->expression());
            emit(OpCode::STORE_VAR, addConstant(name));
        }
        return std::any();
    }

    int slot = declareLocal(name);

    // Type inference: infer local variable type from declared type annotation
    if (ctx->typeType()) {
        std::string typeName = ctx->typeType()->getText();
        setLocalDeclaredType(slot, name, typeName);
        if (typeName == "int" || typeName == "long" || typeName == "i32" || typeName == "i64")
            setLocalType(slot, LocalType::Int64);
        else if (typeName == "float" || typeName == "double" || typeName == "f32" || typeName == "f64")
            setLocalType(slot, LocalType::Float64);
        else
            setLocalType(slot, LocalType::ObjRef);
    } else {
        // Implicit `var` — will be inferred at runtime; mark as Unknown
        setLocalType(slot, LocalType::Unknown);
    }

    if (ctx->expression()) {
        visit(ctx->expression());          // push init value
        emit(OpCode::DUP);                 // duplicate: one for local, one for scope
        emit(OpCode::STORE_LOCAL, slot);   // fast local access
        emit(OpCode::STORE_VAR, addConstant(name)); // for nested function access
    }
    return std::any();
}

std::any TzdBytecodeCompiler::visitForInit(TzdLangParser::ForInitContext* ctx) {
    if (ctx->variableDeclaration()) return visit(ctx->variableDeclaration());
    if (ctx->expression()) return visit(ctx->expression());
    return std::any();
}

std::any TzdBytecodeCompiler::visitExprStmt(TzdLangParser::ExprStmtContext* ctx) {
    visit(ctx->expression());
    emit(OpCode::POP); // expression statements discard their result
    return std::any();
}

std::any TzdBytecodeCompiler::visitEmptyStmt(TzdLangParser::EmptyStmtContext* /*ctx*/) {
    return std::any();
}

std::any TzdBytecodeCompiler::visitIfStmt(TzdLangParser::IfStmtContext* ctx) {
    visit(ctx->expression());                    // condition
    size_t jmpToElse = emitJump(OpCode::JMP_FALSE);

    visit(ctx->statement(0));                   // then-branch

    size_t jmpToEnd = emitJump(OpCode::JMP);
    patchJump(jmpToElse, (int32_t)here());       // else-branch start

    if (ctx->KW_ELSE()) {
        visit(ctx->statement(1));
    }
    patchJump(jmpToEnd, (int32_t)here());
    return std::any();
}

std::any TzdBytecodeCompiler::visitWhileStmt(TzdLangParser::WhileStmtContext* ctx) {
    size_t condIp = here();
    visit(ctx->expression());                    // condition
    size_t exitJmp = emitJump(OpCode::JMP_FALSE);

    LoopContext lc;
    lc.continueTarget = (int)condIp;             // continue -> re-test condition
    m_loops.push_back(std::move(lc));

    visit(ctx->statement());                     // body

    emit(OpCode::JMP, (int32_t)condIp);          // loop back
    size_t endIp = here();

    for (size_t j : m_loops.back().breakJumps) patchJump(j, (int32_t)endIp);
    for (size_t j : m_loops.back().continueJumps) patchJump(j, (int32_t)condIp);
    m_loops.pop_back();
    patchJump(exitJmp, (int32_t)endIp);
    return std::any();
}

std::any TzdBytecodeCompiler::visitForStmt(TzdLangParser::ForStmtContext* ctx) {
    pushScope();
    if (ctx->forInit()) visit(ctx->forInit());

    size_t condIp = here();
    size_t exitJmp = (size_t)-1;
    if (ctx->cond) {
        visit(ctx->cond);
        exitJmp = emitJump(OpCode::JMP_FALSE);
    }

    LoopContext lc;
    lc.continueTarget = -1;                      // resolved after the body
    m_loops.push_back(std::move(lc));

    if (ctx->statement()) visit(ctx->statement());

    size_t stepIp = here();                       // continue jumps here
    m_loops.back().continueTarget = (int)stepIp;
    if (ctx->step) visit(ctx->step);
    emit(OpCode::JMP, (int32_t)condIp);

    size_t endIp = here();
    for (size_t j : m_loops.back().breakJumps) patchJump(j, (int32_t)endIp);
    for (size_t j : m_loops.back().continueJumps) patchJump(j, (int32_t)stepIp);
    m_loops.pop_back();
    if (exitJmp != (size_t)-1) patchJump(exitJmp, (int32_t)endIp);

    popScope();
    return std::any();
}

std::any TzdBytecodeCompiler::visitForEachStmt(TzdLangParser::ForEachStmtContext* ctx) {
    throw std::runtime_error("Bytecode compiler does not support forEach statement");
}

std::any TzdBytecodeCompiler::visitReturnStmt(TzdLangParser::ReturnStmtContext* ctx) {
    if (ctx->expression()) {
        visit(ctx->expression());
        emit(OpCode::RET);
    } else {
        emit(OpCode::RET_VOID);
    }
    return std::any();
}

std::any TzdBytecodeCompiler::visitBreakStmt(TzdLangParser::BreakStmtContext* /*ctx*/) {
    if (m_loops.empty()) return std::any();
    size_t j = emitJump(OpCode::JMP);
    m_loops.back().breakJumps.push_back(j);
    return std::any();
}

std::any TzdBytecodeCompiler::visitContinueStmt(TzdLangParser::ContinueStmtContext* /*ctx*/) {
    if (m_loops.empty()) return std::any();
    size_t j = emitJump(OpCode::JMP);
    m_loops.back().continueJumps.push_back(j);
    return std::any();
}

std::any TzdBytecodeCompiler::visitSwitchStmt(TzdLangParser::SwitchStmtContext* ctx) {
    // Compile switch as if/else chain
    visit(ctx->expression());           // push switch value
    std::vector<size_t> endJumps;
    for (auto sc : ctx->switchCase()) {
        // if (value == caseValue) { body }
        emit(OpCode::DUP);              // duplicate switch value
        visit(sc->expression());         // push case value
        emit(OpCode::EQ);               // compare
        size_t skipBody = emitJump(OpCode::JMP_FALSE);
        emit(OpCode::POP);              // remove duplicated switch value
        for (auto stmt : sc->statement()) visit(stmt);
        endJumps.push_back(emitJump(OpCode::JMP));
        patchJump(skipBody, (int32_t)here());
    }
    // default case
    if (ctx->switchDefault()) {
        emit(OpCode::POP);              // remove switch value
        for (auto stmt : ctx->switchDefault()->statement()) visit(stmt);
    } else {
        emit(OpCode::POP);              // remove switch value
    }
    for (size_t j : endJumps) patchJump(j, (int32_t)here());
    return std::any();
}

std::any TzdBytecodeCompiler::visitLambdaExpr(TzdLangParser::LambdaExprContext* ctx) {
    // Compile lambda as anonymous function
    static int lambdaCounter = 0;
    std::string lambdaName = "__lambda_" + std::to_string(lambdaCounter++);

    auto params = extractParamNames(ctx->paramList());

    size_t savedFuncIdx = m_currentFuncIdx;
    int savedLocal = m_localIndex;
    auto savedScopes = m_scopeStack;
    auto savedLoops = m_loops;

    beginFunction(lambdaName, (int)params.size());
    for (auto& p : params) declareLocal(p);
    m_currentFunc->paramNames = params;

    if (ctx->block()) visit(ctx->block());

    endFunction(true);

    m_currentFuncIdx = savedFuncIdx;
    m_currentFunc = (savedFuncIdx != (size_t)-1) ? &m_module.functions[savedFuncIdx] : nullptr;
    m_localIndex = savedLocal;
    m_scopeStack = std::move(savedScopes);
    m_loops = std::move(savedLoops);

    // Push function value onto stack
    emit(OpCode::LOAD_VAR, addConstant(lambdaName));
    return std::any();
}

std::any TzdBytecodeCompiler::visitSuperExpr(TzdLangParser::SuperExprContext* ctx) {
    // super(args) -> call parent constructor via interpreter
    int argCount = ctx->exprList() ? (int)ctx->exprList()->expression().size() : 0;
    if (ctx->exprList())
        for (auto e : ctx->exprList()->expression()) visit(e);
    // Emit CALL_FUNC "super" which falls through to interpreter
    emit(OpCode::CALL_FUNC, addConstant("super"), argCount);
    return std::any();
}

std::any TzdBytecodeCompiler::visitTypeCheckExpr(TzdLangParser::TypeCheckExprContext* ctx) {
    // x in Type -> call native "isType"
    visit(ctx->expression());  // push value
    // Push type name as string
    std::string typeName = ctx->qualifiedName() ? ctx->qualifiedName()->getText()
                                                  : ctx->typeType()->getText();
    emit(OpCode::PUSH_STRING, addConstant(typeName));
    emit(OpCode::CALL_FUNC, addConstant("isType"), 2);
    return std::any();
}

std::any TzdBytecodeCompiler::visitThrowStmt(TzdLangParser::ThrowStmtContext* ctx) {
    visit(ctx->expression());
    emit(OpCode::THROW);
    return std::any();
}

std::any TzdBytecodeCompiler::visitTryCatchStmt(TzdLangParser::TryCatchStmtContext* ctx) {
    // Layout:
    //   TRY <catchIp> <catchSlot>     (forward-ref, patched below)
    //   <try-block>
    //   TRY_END
    //   JMP <end>
    // catch:
    //   STORE_LOCAL <catchSlot>        (binds thrown value)
    //   <catch-block>
    // end:
    size_t tryInstr = emitJump(OpCode::TRY);

    if (ctx->block(0)) visit(ctx->block(0));  // try block

    emit(OpCode::TRY_END);
    size_t jmpPastCatch = emitJump(OpCode::JMP);

    size_t catchIp = here();
    pushScope();
    std::string catchVar = ctx->IDENTIFIER() ? ctx->IDENTIFIER()->getText() : "__ex";
    int catchSlot = declareLocal(catchVar);
    emit(OpCode::STORE_LOCAL, catchSlot);      // bind thrown value at entry

    if (ctx->block(1)) visit(ctx->block(1));  // catch block
    popScope();

    size_t endIp = here();
    patchJump(tryInstr, (int32_t)catchIp);
    if (m_currentFunc && tryInstr < m_currentFunc->code.size()) {
        m_currentFunc->code[tryInstr].arg2 = catchSlot;
    }
    patchJump(jmpPastCatch, (int32_t)endIp);
    return std::any();
}

// ============================================================================
// Expression visitors
// ============================================================================
std::any TzdBytecodeCompiler::visitIntExpr(TzdLangParser::IntExprContext* ctx) {
    std::string raw = ctx->getText();
    // Fast path: skip stoll for >19 digit numbers (stoll reads the WHOLE string before throwing)
    size_t digitStart = (raw.size() > 0 && (raw[0] == '-' || raw[0] == '+')) ? 1 : 0;
    bool isHex = (raw.size() > 2 + digitStart && raw[digitStart] == '0' &&
                  (raw[digitStart+1] == 'x' || raw[digitStart+1] == 'X'));
    if (!isHex && raw.size() - digitStart > 19) {
        // Directly store as BIGINT constant — no stoll, no validation loop
        ConstEntry ce;
        ce.type = ConstEntry::BIGINT;
        ce.sVal = std::move(raw);
        ce.iVal = 0;
        ce.dVal = 0;
        ce.bVal = false;
        emit(OpCode::PUSH_INT, addConstant(ce));
        return std::any();
    }
    int64_t val = 0;
    try {
        val = std::stoll(raw, nullptr, 0);
        emit(OpCode::PUSH_INT, addConstant(val));
    } catch (...) {
        // Overflow: check if it's a valid big integer (all digits, optional leading -)
        bool valid = true;
        size_t start = (raw[0] == '-') ? 1 : 0;
        for (size_t i = start; i < raw.size(); ++i) {
            if (raw[i] < '0' || raw[i] > '9') { valid = false; break; }
        }
        if (valid && raw.size() > start + 1) {
            ConstEntry ce;
            ce.type = ConstEntry::BIGINT;
            ce.sVal = raw;
            ce.iVal = 0;
            ce.dVal = 0;
            ce.bVal = false;
            emit(OpCode::PUSH_INT, addConstant(ce));
        } else {
            try { val = (int64_t)std::stod(raw); } catch (...) { val = 0; }
            emit(OpCode::PUSH_INT, addConstant(val));
        }
    }
    return std::any();
}

std::any TzdBytecodeCompiler::visitFloatExpr(TzdLangParser::FloatExprContext* ctx) {
    double v = 0.0;
    try { v = std::stod(ctx->getText()); } catch (...) {}
    emit(OpCode::PUSH_DOUBLE, addConstant(v));
    return std::any();
}

std::any TzdBytecodeCompiler::visitStringExpr(TzdLangParser::StringExprContext* ctx) {
    std::string s = bcUnescapeString(bcStripQuotes(ctx->getText()));
    emit(OpCode::PUSH_STRING, addConstant(s));
    return std::any();
}

std::any TzdBytecodeCompiler::visitBoolTrueExpr(TzdLangParser::BoolTrueExprContext* /*ctx*/) {
    emit(OpCode::PUSH_BOOL, addConstant(true));
    return std::any();
}

std::any TzdBytecodeCompiler::visitBoolFalseExpr(TzdLangParser::BoolFalseExprContext* /*ctx*/) {
    emit(OpCode::PUSH_BOOL, addConstant(false));
    return std::any();
}

std::any TzdBytecodeCompiler::visitNullExpr(TzdLangParser::NullExprContext* /*ctx*/) {
    emit(OpCode::PUSH_NULL);
    return std::any();
}

std::any TzdBytecodeCompiler::visitIdExpr(TzdLangParser::IdExprContext* ctx) {
    std::string name = ctx->IDENTIFIER()->getText();
    int slot = resolveLocal(name);
    if (slot >= 0) {
        emit(OpCode::LOAD_LOCAL, slot);
    } else {
        emit(OpCode::LOAD_VAR, addConstant(name));
    }
    return std::any();
}

std::any TzdBytecodeCompiler::visitParenExpr(TzdLangParser::ParenExprContext* ctx) {
    return visit(ctx->expression());
}

std::any TzdBytecodeCompiler::visitAtomExpr(TzdLangParser::AtomExprContext* ctx) {
    return visit(ctx->atom());
}

std::any TzdBytecodeCompiler::visitCastExpr(TzdLangParser::CastExprContext* ctx) {
    // Casts are dynamically typed at the bytecode level; just evaluate the
    // inner expression. (Type coercion is handled by the runtime values.)
    return visit(ctx->expression());
}

std::any TzdBytecodeCompiler::visitAdditiveExpr(TzdLangParser::AdditiveExprContext* ctx) {
    visit(ctx->expression(0));
    visit(ctx->expression(1));
    emit(ctx->PLUS() ? OpCode::ADD : OpCode::SUB);
    return std::any();
}

std::any TzdBytecodeCompiler::visitMultiplicativeExpr(
    TzdLangParser::MultiplicativeExprContext* ctx) {
    visit(ctx->expression(0));
    visit(ctx->expression(1));
    if (ctx->MUL()) emit(OpCode::MUL);
    else if (ctx->DIV()) emit(OpCode::DIV);
    else emit(OpCode::MOD);
    return std::any();
}

std::any TzdBytecodeCompiler::visitPowerExpr(TzdLangParser::PowerExprContext* ctx) {
    visit(ctx->expression(0));
    visit(ctx->expression(1));
    emit(OpCode::POW);
    return std::any();
}

std::any TzdBytecodeCompiler::visitShiftExpr(TzdLangParser::ShiftExprContext* ctx) {
    visit(ctx->expression(0));
    visit(ctx->expression(1));
    if (ctx->SHL()) emit(OpCode::SHL);
    else if (ctx->SHR()) emit(OpCode::SHR);
    else emit(OpCode::USHR);
    return std::any();
}

std::any TzdBytecodeCompiler::visitBitAndExpr(TzdLangParser::BitAndExprContext* ctx) {
    visit(ctx->expression(0));
    visit(ctx->expression(1));
    emit(OpCode::BIT_AND);
    return std::any();
}

std::any TzdBytecodeCompiler::visitBitXorExpr(TzdLangParser::BitXorExprContext* ctx) {
    visit(ctx->expression(0));
    visit(ctx->expression(1));
    emit(OpCode::BIT_XOR);
    return std::any();
}

std::any TzdBytecodeCompiler::visitBitOrExpr(TzdLangParser::BitOrExprContext* ctx) {
    visit(ctx->expression(0));
    visit(ctx->expression(1));
    emit(OpCode::BIT_OR);
    return std::any();
}

std::any TzdBytecodeCompiler::visitUnaryExpr(TzdLangParser::UnaryExprContext* ctx) {
    visit(ctx->expression());
    if (ctx->PLUS()) {
        // unary plus: no-op
    }
    else if (ctx->MINUS()) emit(OpCode::NEG);
    else if (ctx->NOT()) emit(OpCode::NOT);
    else if (ctx->BIT_NOT()) emit(OpCode::BIT_NOT);
    else if (ctx->GXXX()) {
        // gxxx = square root; approximate via POW of 0.5.
        emit(OpCode::PUSH_DOUBLE, addConstant(0.5));
        emit(OpCode::POW);
    }
    return std::any();
}

std::any TzdBytecodeCompiler::visitRelationalExpr(
    TzdLangParser::RelationalExprContext* ctx) {
    visit(ctx->expression(0));
    visit(ctx->expression(1));
    if (ctx->GT()) emit(OpCode::GT);
    else if (ctx->LT()) emit(OpCode::LT);
    else if (ctx->GE()) emit(OpCode::GE);
    else emit(OpCode::LE);
    return std::any();
}

std::any TzdBytecodeCompiler::visitEqualityExpr(TzdLangParser::EqualityExprContext* ctx) {
    visit(ctx->expression(0));
    visit(ctx->expression(1));
    emit(ctx->EEQ() ? OpCode::EQ : OpCode::NE);
    return std::any();
}

std::any TzdBytecodeCompiler::visitLogicalAndExpr(
    TzdLangParser::LogicalAndExprContext* ctx) {
    visit(ctx->expression(0));
    size_t jf1 = emitJump(OpCode::JMP_FALSE); // short-circuit if left is false
    visit(ctx->expression(1));
    size_t jf2 = emitJump(OpCode::JMP_FALSE);
    emit(OpCode::PUSH_BOOL, addConstant(true));
    size_t skip = emitJump(OpCode::JMP);
    size_t falseLabel = here();
    patchJump(jf1, (int32_t)falseLabel);
    patchJump(jf2, (int32_t)falseLabel);
    emit(OpCode::PUSH_BOOL, addConstant(false));
    patchJump(skip, (int32_t)here());
    return std::any();
}

std::any TzdBytecodeCompiler::visitLogicalOrExpr(
    TzdLangParser::LogicalOrExprContext* ctx) {
    visit(ctx->expression(0));
    size_t jt1 = emitJump(OpCode::JMP_TRUE); // short-circuit if left is true
    visit(ctx->expression(1));
    size_t jt2 = emitJump(OpCode::JMP_TRUE);
    emit(OpCode::PUSH_BOOL, addConstant(false));
    size_t skip = emitJump(OpCode::JMP);
    size_t trueLabel = here();
    patchJump(jt1, (int32_t)trueLabel);
    patchJump(jt2, (int32_t)trueLabel);
    emit(OpCode::PUSH_BOOL, addConstant(true));
    patchJump(skip, (int32_t)here());
    return std::any();
}

std::any TzdBytecodeCompiler::visitAssignmentExpr(
    TzdLangParser::AssignmentExprContext* ctx) {
    auto lhs = ctx->expression(0);
    bool isCompound = !ctx->ASSIGN();
    OpCode compoundOp = OpCode::ADD;
    if (ctx->PLUS_ASSIGN()) compoundOp = OpCode::ADD;
    else if (ctx->MIN_ASSIGN()) compoundOp = OpCode::SUB;
    else if (ctx->MUL_ASSIGN()) compoundOp = OpCode::MUL;
    else if (ctx->DIV_ASSIGN()) compoundOp = OpCode::DIV;
    else if (ctx->MOD_ASSIGN()) compoundOp = OpCode::MOD;
    else if (ctx->AND_ASSIGN()) compoundOp = OpCode::BIT_AND;
    else if (ctx->OR_ASSIGN()) compoundOp = OpCode::BIT_OR;
    else if (ctx->XOR_ASSIGN()) compoundOp = OpCode::BIT_XOR;
    else if (ctx->SHL_ASSIGN()) compoundOp = OpCode::SHL;
    else if (ctx->SHR_ASSIGN()) compoundOp = OpCode::SHR;
    else if (ctx->USHR_ASSIGN()) compoundOp = OpCode::USHR;

    // --- Index assignment: arr[i] = v ---
    if (auto idx = dynamic_cast<TzdLangParser::IndexExprContext*>(lhs)) {
        // Extract container variable name (may be wrapped in AtomExpr)
        std::string containerName;
        auto containerExpr = idx->expression(0);
        // Unwrap AtomExpr to get the inner atom
        if (auto atomWrapper = dynamic_cast<TzdLangParser::AtomExprContext*>(containerExpr)) {
            auto innerAtom = atomWrapper->atom();
            if (auto containerId = dynamic_cast<TzdLangParser::IdExprContext*>(innerAtom)) {
                containerName = containerId->IDENTIFIER()->getText();
            }
        }
        int containerSlot = !containerName.empty() ? resolveLocal(containerName) : -1;

        if (isCompound) {
            visit(idx->expression(0));
            visit(idx->expression(1));
            emit(OpCode::LOAD_INDEX);
            int t = declareLocal("__t_assign");
            emit(OpCode::STORE_LOCAL, t);
            visit(idx->expression(0));
            visit(idx->expression(1));
            emit(OpCode::LOAD_LOCAL, t);
            visit(ctx->expression(1));
            emit(compoundOp);
            emit(OpCode::STORE_INDEX);
        } else {
            visit(idx->expression(0));
            visit(idx->expression(1));
            visit(ctx->expression(1));
            emit(OpCode::STORE_INDEX);
        }
        // After STORE_INDEX, stack has: [value, modified_container]
        // Store modified container back to variable
        if (containerSlot >= 0) {
            emit(OpCode::STORE_LOCAL, containerSlot);
        } else if (!containerName.empty()) {
            emit(OpCode::STORE_VAR, addConstant(containerName));
        } else {
            emit(OpCode::POP);
        }
        return std::any();
    }

    // --- Member / identifier assignment via AtomExpr ---
    if (auto atomExpr = dynamic_cast<TzdLangParser::AtomExprContext*>(lhs)) {
        auto atom = atomExpr->atom();
        if (auto mem = dynamic_cast<TzdLangParser::MemberAccessExprContext*>(atom)) {
            int nameIdx = addConstant(mem->IDENTIFIER()->getText());
            visit(mem->atom());                   // object
            if (isCompound) {
                emit(OpCode::DUP);                    // keep object for store
                emit(OpCode::LOAD_MEMBER, nameIdx);   // old
                visit(ctx->expression(1));            // rhs
                emit(compoundOp);                     // new
            } else {
                visit(ctx->expression(1));            // value
            }
            emit(OpCode::STORE_MEMBER, nameIdx);
            return std::any();
        }
        if (auto id = dynamic_cast<TzdLangParser::IdExprContext*>(atom)) {
            std::string name = id->IDENTIFIER()->getText();
            int slot = resolveLocal(name);

            // Fast path: i += delta or i -= delta on local slot
            int64_t delta = 0;
            if (slot >= 0 && isCompound && (ctx->PLUS_ASSIGN() || ctx->MIN_ASSIGN())) {
                if (tryGetIntLiteral(ctx->expression(1), delta)) {
                    int32_t d = ctx->PLUS_ASSIGN() ? (int32_t)delta : -(int32_t)delta;
                    emit(OpCode::INC_LOCAL, slot, d);
                    emit(OpCode::LOAD_LOCAL, slot);
                    return std::any();
                }
            }

            // Fast path: i = i + delta or i = i - delta (or i = delta + i) on local slot
            if (slot >= 0 && !isCompound) {
                if (auto addCtx = dynamic_cast<TzdLangParser::AdditiveExprContext*>(ctx->expression(1))) {
                    if (addCtx->PLUS()) {
                        if (isSameVarId(addCtx->expression(0), name) && tryGetIntLiteral(addCtx->expression(1), delta)) {
                            emit(OpCode::INC_LOCAL, slot, (int32_t)delta);
                            emit(OpCode::LOAD_LOCAL, slot);
                            return std::any();
                        } else if (isSameVarId(addCtx->expression(1), name) && tryGetIntLiteral(addCtx->expression(0), delta)) {
                            emit(OpCode::INC_LOCAL, slot, (int32_t)delta);
                            emit(OpCode::LOAD_LOCAL, slot);
                            return std::any();
                        }
                    } else if (addCtx->MINUS()) {
                        if (isSameVarId(addCtx->expression(0), name) && tryGetIntLiteral(addCtx->expression(1), delta)) {
                            emit(OpCode::INC_LOCAL, slot, -(int32_t)delta);
                            emit(OpCode::LOAD_LOCAL, slot);
                            return std::any();
                        }
                    }
                }
            }

            if (isCompound) {
                if (slot >= 0) emit(OpCode::LOAD_LOCAL, slot);
                else emit(OpCode::LOAD_VAR, addConstant(name));
                visit(ctx->expression(1));
                emit(compoundOp);
            } else {
                visit(ctx->expression(1));
            }
            emit(OpCode::DUP);
            if (slot >= 0) emit(OpCode::STORE_LOCAL, slot);
            else emit(OpCode::STORE_VAR, addConstant(name));
            return std::any();
        }
    }

    // Fallback: evaluate RHS and leave on stack (best effort).
    visit(ctx->expression(1));
    return std::any();
}

std::any TzdBytecodeCompiler::visitGpuLaunchExpr(TzdLangParser::GpuLaunchExprContext* ctx) {
    std::string funcName = ctx->atom() ? ctx->atom()->getText() : "";
    int argc = 0;
    if (ctx->exprList()) {
        for (auto* e : ctx->exprList()->expression()) {
            visit(e);
            ++argc;
        }
    }
    TzdLangParser::ExpressionContext* gridExpr = nullptr;
    TzdLangParser::ExpressionContext* blockExpr = nullptr;
    if (auto* cfg = ctx->gpuLaunchConfig()) {
        if (cfg->mapEntryList()) {
            for (auto* entry : cfg->mapEntryList()->mapEntry()) {
                std::string k = entry->mapKey()->getText();
                if (k.size() >= 2 && (k.front() == '"' || k.front() == '\''))
                    k = k.substr(1, k.size() - 2);
                if (k == "grid" || k == "blocks") gridExpr = entry->expression();
                else if (k == "block" || k == "threads") blockExpr = entry->expression();
            }
        } else if (cfg->exprList()) {
            const auto& exprs = cfg->exprList()->expression();
            if (exprs.size() >= 1) gridExpr = exprs[0];
            if (exprs.size() >= 2) blockExpr = exprs[1];
        }
    }
    if (gridExpr) visit(gridExpr); else emit(OpCode::PUSH_INT, addConstant((int64_t)0));
    if (blockExpr) visit(blockExpr); else emit(OpCode::PUSH_INT, addConstant((int64_t)0));
    emit(OpCode::GPU_LAUNCH, addConstant(funcName), argc);
    return std::any();
}

std::any TzdBytecodeCompiler::visitCallExpr(TzdLangParser::CallExprContext* ctx) {
    auto atom = ctx->atom();
    int argCount = ctx->exprList() ? (int)ctx->exprList()->expression().size() : 0;

    // obj.method(args) -> method call
    if (auto mem = dynamic_cast<TzdLangParser::MemberAccessExprContext*>(atom)) {
        visit(mem->atom());                       // receiver
        if (ctx->exprList())
            for (auto e : ctx->exprList()->expression()) visit(e);
        emit(OpCode::CALL_METHOD, addConstant(mem->IDENTIFIER()->getText()), argCount);
        return std::any();
    }

    // plain name(args) -> local variable/param callback or named function call
    if (auto id = dynamic_cast<TzdLangParser::IdExprContext*>(atom)) {
        const std::string varName = id->IDENTIFIER()->getText();
        int localSlot = resolveLocal(varName);
        if (localSlot >= 0) {
            emit(OpCode::LOAD_LOCAL, localSlot);
            if (ctx->exprList())
                for (auto e : ctx->exprList()->expression()) visit(e);
            emit(OpCode::CALL_VALUE, argCount);
            return std::any();
        }
        if (ctx->exprList())
            for (auto e : ctx->exprList()->expression()) visit(e);
        emit(OpCode::CALL_FUNC, addConstant(varName), argCount);
        return std::any();
    }

    // (callee-expr)(args) -> call value on stack
    visit(atom);                                 // callee value
    if (ctx->exprList())
        for (auto e : ctx->exprList()->expression()) visit(e);
    emit(OpCode::CALL_VALUE, argCount);
    return std::any();
}

std::any TzdBytecodeCompiler::visitMemberAccessExpr(
    TzdLangParser::MemberAccessExprContext* ctx) {
    visit(ctx->atom());
    emit(OpCode::LOAD_MEMBER, addConstant(ctx->IDENTIFIER()->getText()));
    return std::any();
}

std::any TzdBytecodeCompiler::visitIndexExpr(TzdLangParser::IndexExprContext* ctx) {
    visit(ctx->expression(0));                    // container
    visit(ctx->expression(1));                    // index
    emit(OpCode::LOAD_INDEX);
    return std::any();
}

std::any TzdBytecodeCompiler::visitArrayLiteralExpr(
    TzdLangParser::ArrayLiteralExprContext* ctx) {
    int count = 0;
    if (ctx->exprList()) {
        count = (int)ctx->exprList()->expression().size();
        for (auto e : ctx->exprList()->expression()) visit(e);
    }
    emit(OpCode::MAKE_ARRAY, count);
    return std::any();
}

std::any TzdBytecodeCompiler::visitTupleLiteralExpr(
    TzdLangParser::TupleLiteralExprContext* ctx) {
    auto exprs = ctx->expression();
    for (auto e : exprs) visit(e);
    emit(OpCode::MAKE_ARRAY, (int)exprs.size());
    return std::any();
}

std::any TzdBytecodeCompiler::visitMapLiteralExpr(
    TzdLangParser::MapLiteralExprContext* ctx) {
    int count = 0;
    if (ctx->mapEntryList()) {
        for (auto* entry : ctx->mapEntryList()->mapEntry()) {
            auto* mk = entry->mapKey();
            if (mk->STRING()) {
                std::string k = bcUnescapeString(bcStripQuotes(mk->STRING()->getText()));
                emit(OpCode::PUSH_STRING, addConstant(k));
            } else if (mk->IDENTIFIER()) {
                emit(OpCode::PUSH_STRING, addConstant(mk->IDENTIFIER()->getText()));
            } else if (mk->INTEGER()) {
                emit(OpCode::PUSH_STRING, addConstant(mk->INTEGER()->getText()));
            } else if (mk->expression()) {
                visit(mk->expression());
            } else {
                emit(OpCode::PUSH_STRING, addConstant(mk->getText()));
            }
            visit(entry->expression());
            ++count;
        }
    }
    emit(OpCode::MAKE_MAP, count);
    return std::any();
}

std::any TzdBytecodeCompiler::visitNewExpr(TzdLangParser::NewExprContext* ctx) {
    std::string className = ctx->qualifiedName()->getText();
    int argCount = ctx->exprList() ? (int)ctx->exprList()->expression().size() : 0;
    if (ctx->exprList())
        for (auto e : ctx->exprList()->expression()) visit(e);
    emit(OpCode::NEW_OBJECT, addConstant(className), argCount);
    return std::any();
}

std::any TzdBytecodeCompiler::visitPrintFunExpr(TzdLangParser::PrintFunExprContext* ctx) {
    int count = 0;
    auto pf = ctx->printFunction();
    if (pf && pf->exprList()) {
        count = (int)pf->exprList()->expression().size();
        for (auto e : pf->exprList()->expression()) visit(e);
    }
    emit(OpCode::PRINT, count);
    return std::any();
}

std::any TzdBytecodeCompiler::visitPrefixExpr(TzdLangParser::PrefixExprContext* ctx) {
    bool isInc = ctx->INC() != nullptr;
    auto lhs = ctx->expression();

    if (auto idx = dynamic_cast<TzdLangParser::IndexExprContext*>(lhs)) {
        // ++arr[i] -> load old, +/-1, store, result new
        visit(idx->expression(0));
        visit(idx->expression(1));
        emit(OpCode::LOAD_INDEX);
        emit(OpCode::PUSH_INT, addConstant((int64_t)1));
        emit(isInc ? OpCode::ADD : OpCode::SUB);
        int t = declareLocal("__t_pre");
        emit(OpCode::STORE_LOCAL, t);
        visit(idx->expression(0));
        visit(idx->expression(1));
        emit(OpCode::LOAD_LOCAL, t);
        emit(OpCode::STORE_INDEX);
        emit(OpCode::LOAD_LOCAL, t);
        return std::any();
    }
    if (auto atomExpr = dynamic_cast<TzdLangParser::AtomExprContext*>(lhs)) {
        auto atom = atomExpr->atom();
        if (auto mem = dynamic_cast<TzdLangParser::MemberAccessExprContext*>(atom)) {
            int nameIdx = addConstant(mem->IDENTIFIER()->getText());
            visit(mem->atom());
            emit(OpCode::DUP);
            emit(OpCode::LOAD_MEMBER, nameIdx);
            emit(OpCode::PUSH_INT, addConstant((int64_t)1));
            emit(isInc ? OpCode::ADD : OpCode::SUB);
            emit(OpCode::STORE_MEMBER, nameIdx);
            return std::any();
        }
        if (auto id = dynamic_cast<TzdLangParser::IdExprContext*>(atom)) {
            std::string name = id->IDENTIFIER()->getText();
            int slot = resolveLocal(name);
            if (slot >= 0) {
                emit(OpCode::INC_LOCAL, slot, isInc ? 1 : -1);
                emit(OpCode::LOAD_LOCAL, slot);
                return std::any();
            }
            emit(OpCode::LOAD_VAR, addConstant(name));
            emit(OpCode::PUSH_INT, addConstant((int64_t)1));
            emit(isInc ? OpCode::ADD : OpCode::SUB);
            emit(OpCode::DUP);
            emit(OpCode::STORE_VAR, addConstant(name));
            return std::any();
        }
    }
    throw std::runtime_error("无效的自增/自减操作目标: '" + lhs->getText() + "'。操作数必须是可赋值的变量、对象属性或数组元素 (需要左值)");
}

std::any TzdBytecodeCompiler::visitPostfixExpr(TzdLangParser::PostfixExprContext* ctx) {
    bool isInc = ctx->INC() != nullptr;
    auto lhs = ctx->expression();

    if (auto idx = dynamic_cast<TzdLangParser::IndexExprContext*>(lhs)) {
        // arr[i]++ -> result old; arr[i] = old+/-1
        visit(idx->expression(0));
        visit(idx->expression(1));
        emit(OpCode::LOAD_INDEX);
        int t = declareLocal("__t_post");
        emit(OpCode::STORE_LOCAL, t);            // save old
        visit(idx->expression(0));
        visit(idx->expression(1));
        emit(OpCode::LOAD_LOCAL, t);
        emit(OpCode::PUSH_INT, addConstant((int64_t)1));
        emit(isInc ? OpCode::ADD : OpCode::SUB);
        emit(OpCode::STORE_INDEX);
        emit(OpCode::LOAD_LOCAL, t);             // result = old
        return std::any();
    }
    if (auto atomExpr = dynamic_cast<TzdLangParser::AtomExprContext*>(lhs)) {
        auto atom = atomExpr->atom();
        if (auto mem = dynamic_cast<TzdLangParser::MemberAccessExprContext*>(atom)) {
            int nameIdx = addConstant(mem->IDENTIFIER()->getText());
            visit(mem->atom());
            emit(OpCode::DUP);
            emit(OpCode::LOAD_MEMBER, nameIdx);  // old
            emit(OpCode::DUP);                    // keep old as result
            emit(OpCode::PUSH_INT, addConstant((int64_t)1));
            emit(isInc ? OpCode::ADD : OpCode::SUB);
            emit(OpCode::STORE_MEMBER, nameIdx);
            return std::any();
        }
        if (auto id = dynamic_cast<TzdLangParser::IdExprContext*>(atom)) {
            std::string name = id->IDENTIFIER()->getText();
            int slot = resolveLocal(name);
            if (slot >= 0) {
                emit(OpCode::LOAD_LOCAL, slot);
                emit(OpCode::INC_LOCAL, slot, isInc ? 1 : -1);
                return std::any();
            }
            emit(OpCode::LOAD_VAR, addConstant(name));
            emit(OpCode::DUP);                   // keep old as result
            emit(OpCode::PUSH_INT, addConstant((int64_t)1));
            emit(isInc ? OpCode::ADD : OpCode::SUB);
            emit(OpCode::STORE_VAR, addConstant(name));
            return std::any();
        }
    }
    throw std::runtime_error("无效的自增/自减操作目标: '" + lhs->getText() + "'。操作数必须是可赋值的变量、对象属性或数组元素 (需要左值)");
}

// ----------------------------------------------------------------------------
// .tzdc file serialization (preserved from the original stub).
// ----------------------------------------------------------------------------
bool TzdBytecodeCompiler::saveToFile(const BytecodeModule& module, const std::string& path) {
    std::ofstream file(path, std::ios::binary);
    if (!file) return false;

    uint32_t magic = BytecodeModule::MAGIC;
    uint32_t version = BytecodeModule::VERSION;
    file.write(reinterpret_cast<const char*>(&magic), sizeof(magic));
    file.write(reinterpret_cast<const char*>(&version), sizeof(version));

    // Save source code for class/enum/annotation declarations
    uint32_t srcLen = (uint32_t)module.sourceCode.size();
    file.write(reinterpret_cast<const char*>(&srcLen), sizeof(srcLen));
    if (srcLen > 0) file.write(module.sourceCode.data(), srcLen);

    uint32_t constCount = (uint32_t)module.constants.size();
    file.write(reinterpret_cast<const char*>(&constCount), sizeof(constCount));
    for (const auto& c : module.constants) {
        uint8_t type = (uint8_t)c.type;
        file.write(reinterpret_cast<const char*>(&type), sizeof(type));
        if (c.type == ConstEntry::DOUBLE) {
            file.write(reinterpret_cast<const char*>(&c.dVal), sizeof(c.dVal));
        } else if (c.type == ConstEntry::STRING) {
            uint32_t len = (uint32_t)c.sVal.size();
            file.write(reinterpret_cast<const char*>(&len), sizeof(len));
            file.write(c.sVal.data(), len);
        } else if (c.type == ConstEntry::INT) {
            file.write(reinterpret_cast<const char*>(&c.iVal), sizeof(c.iVal));
        } else if (c.type == ConstEntry::BOOL) {
            uint8_t b = c.bVal ? 1 : 0;
            file.write(reinterpret_cast<const char*>(&b), sizeof(b));
        }
    }

    uint32_t funcCount = (uint32_t)module.functions.size();
    file.write(reinterpret_cast<const char*>(&funcCount), sizeof(funcCount));
    for (const auto& f : module.functions) {
        uint32_t nameLen = (uint32_t)f.name.size();
        file.write(reinterpret_cast<const char*>(&nameLen), sizeof(nameLen));
        file.write(f.name.data(), nameLen);
        file.write(reinterpret_cast<const char*>(&f.paramCount), sizeof(f.paramCount));
        file.write(reinterpret_cast<const char*>(&f.localCount), sizeof(f.localCount));
        file.write(reinterpret_cast<const char*>(&f.maxStackDepth), sizeof(f.maxStackDepth));
        // Save param names for closure scope support
        uint32_t pnCount = (uint32_t)f.paramNames.size();
        file.write(reinterpret_cast<const char*>(&pnCount), sizeof(pnCount));
        for (const auto& pn : f.paramNames) {
            uint32_t pnl = (uint32_t)pn.size();
            file.write(reinterpret_cast<const char*>(&pnl), sizeof(pnl));
            file.write(pn.data(), pnl);
        }
        uint32_t codeLen = (uint32_t)f.code.size();
        file.write(reinterpret_cast<const char*>(&codeLen), sizeof(codeLen));
        for (const auto& instr : f.code) {
            file.write(reinterpret_cast<const char*>(&instr.op), sizeof(instr.op));
            file.write(reinterpret_cast<const char*>(&instr.arg1), sizeof(instr.arg1));
            file.write(reinterpret_cast<const char*>(&instr.arg2), sizeof(instr.arg2));
        }
    }
    return true;
}

BytecodeModule TzdBytecodeCompiler::loadFromFile(const std::string& path) {
    BytecodeModule module;
    std::ifstream file(path, std::ios::binary);
    if (!file) return module;

    uint32_t magic, version;
    file.read(reinterpret_cast<char*>(&magic), sizeof(magic));
    file.read(reinterpret_cast<char*>(&version), sizeof(version));
    if (magic != BytecodeModule::MAGIC) return module;

    // Load source code (for class/enum/annotation declarations)
    if (version >= 2) {
        uint32_t srcLen;
        file.read(reinterpret_cast<char*>(&srcLen), sizeof(srcLen));
        if (srcLen > 0) {
            module.sourceCode.resize(srcLen);
            file.read(&module.sourceCode[0], srcLen);
        }
    }

    uint32_t constCount;
    file.read(reinterpret_cast<char*>(&constCount), sizeof(constCount));
    for (uint32_t i = 0; i < constCount; i++) {
        ConstEntry c;
        uint8_t type;
        file.read(reinterpret_cast<char*>(&type), sizeof(type));
        c.type = (ConstEntry::Type)type;
        if (c.type == ConstEntry::DOUBLE) {
            file.read(reinterpret_cast<char*>(&c.dVal), sizeof(c.dVal));
        } else if (c.type == ConstEntry::STRING) {
            uint32_t len;
            file.read(reinterpret_cast<char*>(&len), sizeof(len));
            c.sVal.resize(len);
            file.read(&c.sVal[0], len);
        } else if (c.type == ConstEntry::INT) {
            file.read(reinterpret_cast<char*>(&c.iVal), sizeof(c.iVal));
        } else if (c.type == ConstEntry::BOOL) {
            uint8_t b;
            file.read(reinterpret_cast<char*>(&b), sizeof(b));
            c.bVal = b != 0;
        }
        module.constants.push_back(c);
    }

    uint32_t funcCount;
    file.read(reinterpret_cast<char*>(&funcCount), sizeof(funcCount));
    for (uint32_t i = 0; i < funcCount; i++) {
        BytecodeFunc f;
        uint32_t nameLen;
        file.read(reinterpret_cast<char*>(&nameLen), sizeof(nameLen));
        f.name.resize(nameLen);
        file.read(&f.name[0], nameLen);
        file.read(reinterpret_cast<char*>(&f.paramCount), sizeof(f.paramCount));
        file.read(reinterpret_cast<char*>(&f.localCount), sizeof(f.localCount));
        file.read(reinterpret_cast<char*>(&f.maxStackDepth), sizeof(f.maxStackDepth));
        // Load param names for closure scope support
        uint32_t pnCount;
        file.read(reinterpret_cast<char*>(&pnCount), sizeof(pnCount));
        for (uint32_t p = 0; p < pnCount; p++) {
            uint32_t pnl;
            file.read(reinterpret_cast<char*>(&pnl), sizeof(pnl));
            std::string pn;
            pn.resize(pnl);
            file.read(&pn[0], pnl);
            f.paramNames.push_back(pn);
        }
        uint32_t codeLen;
        file.read(reinterpret_cast<char*>(&codeLen), sizeof(codeLen));
        f.code.resize(codeLen);
        for (uint32_t j = 0; j < codeLen; j++) {
            file.read(reinterpret_cast<char*>(&f.code[j].op), sizeof(f.code[j].op));
            file.read(reinterpret_cast<char*>(&f.code[j].arg1), sizeof(f.code[j].arg1));
            file.read(reinterpret_cast<char*>(&f.code[j].arg2), sizeof(f.code[j].arg2));
        }
        module.funcIndex[f.name] = i;
        module.functions.push_back(f);
    }

    peepholeOptimize(module);
    return module;
}

// ============================================================================
// TzdBytecodeVM
// ============================================================================
TzdBytecodeVM::TzdBytecodeVM(TzdInterpreter* interp) : m_interp(interp) {
    m_vmStack.resize(65536);
    m_vmLocals.resize(16384);
    m_frames.reserve(256);
    m_sp = 0;
    m_localTop = 0;
}

TzdBytecodeVM::~TzdBytecodeVM() {
    for (size_t i = 0; i < m_sp; ++i) {
        if (m_vmStack[i].tag >= VMVal::V_INSTANCE) vmRelease(m_vmStack[i]);
    }
    for (size_t i = 0; i < m_localTop; ++i) {
        if (m_vmLocals[i].tag >= VMVal::V_INSTANCE) vmRelease(m_vmLocals[i]);
    }
}

TzdValue TzdBytecodeVM::execute(const BytecodeModule& module) {
    if (module.functions.empty()) return TzdValue();
    m_module = &module;
    for (size_t i = 0; i < m_sp; ++i) {
        if (m_vmStack[i].tag >= VMVal::V_INSTANCE) vmRelease(m_vmStack[i]);
        else m_vmStack[i].tag = VMVal::V_NONE;
    }
    m_sp = 0;
    for (size_t i = 0; i < m_localTop; ++i) {
        if (m_vmLocals[i].tag >= VMVal::V_INSTANCE) vmRelease(m_vmLocals[i]);
        else m_vmLocals[i].tag = VMVal::V_NONE;
    }
    m_localTop = 0;
    m_handlers.clear();
    try {
        return runBytecodeFunc(module, 0, {});
    } catch (const TzdThrowException& e) {
        if (m_interp) throw;
        std::cerr << "Exception in thread \"main\" Tzd: " << bcValueToString(e.value)
                  << std::endl;
        return TzdValue();
    } catch (const std::exception& e) {
        if (m_interp) throw;
        std::cerr << "Exception in thread \"main\" Tzd: " << e.what() << std::endl;
        return TzdValue();
    }
}

TzdValue TzdBytecodeVM::callFunction(const BytecodeModule& module,
                                     const std::string& funcName,
                                     const std::vector<TzdValue>& args) {
    m_module = &module;
    auto it = module.funcIndex.find(funcName);
    if (it == module.funcIndex.end()) {
        if (m_interp) {
            try {
                TzdValue fv = m_interp->getVariable(funcName, nullptr);
                return m_interp->callFunction(fv, args);
            } catch (...) {
                return TzdValue();
            }
        }
        return TzdValue();
    }
    try {
        return runBytecodeFunc(module, it->second, args);
    } catch (const TzdThrowException& e) {
        if (m_interp) throw;
        std::cerr << "Exception in thread \"main\" Tzd: " << bcValueToString(e.value)
                  << std::endl;
        return TzdValue();
    } catch (const std::exception& e) {
        if (m_interp) throw;
        std::cerr << "Exception in thread \"main\" Tzd: " << e.what() << std::endl;
        return TzdValue();
    }
}

TzdValue TzdBytecodeVM::callValue(const BytecodeModule& module, const TzdValue& callee,
                                  const std::vector<TzdValue>& args) {
    // Bytecode function referenced by name (funcBody is null sentinel).
    if (callee.type == TzdValue::FUNCTION && (!callee.extra || callee.extra->funcBody == nullptr) &&
        !callee.name.empty()) {
        auto it = module.funcIndex.find(callee.name);
        if (it != module.funcIndex.end()) {
            if (callee.extra && callee.extra->closureScope && !callee.extra->closureScope->empty() && m_interp) {
                struct BCClosureGuard {
                    TzdInterpreter* interp;
                    std::shared_ptr<std::unordered_map<std::string, TzdValue>> cl;
                    BCClosureGuard(TzdInterpreter* in, const std::shared_ptr<std::unordered_map<std::string, TzdValue>>& c)
                        : interp(in), cl(c) {
                        interp->scopes.push_back(*cl);
                    }
                    ~BCClosureGuard() {
                        if (!interp->scopes.empty()) {
                            auto modified = std::move(interp->scopes.back());
                            interp->scopes.pop_back();
                            for (const auto& [k, v] : modified) {
                                (*cl)[k] = v;
                            }
                        }
                    }
                } clGuard(m_interp, callee.extra->closureScope);
                return runBytecodeFunc(module, it->second, args);
            }
            return runBytecodeFunc(module, it->second, args);
        }
    }
    if (callee.type == TzdValue::FUNCTION || callee.type == TzdValue::NATIVE_FUNCTION) {
        if (m_interp) return m_interp->callFunction(callee, args);
    }
    throw std::runtime_error("Attempt to call a non-function value");
}

TzdValue TzdBytecodeVM::getMember(const TzdValue& obj, const std::string& name) const {
    TzdSelector sel = tzdInternSelector(name);
    if (obj.type == TzdValue::INSTANCE && obj.instanceVal) {
        return obj.instanceVal->getMember(sel, name);
    }
    if (obj.type == TzdValue::CLASS_DEF && obj.classDefVal) {
        TzdClassDef* cls = obj.classDefVal;
        if (const TzdMemberSlot* slot = cls->tzdDispatch.find(sel)) {
            if (slot->staticValue) return *slot->staticValue;
            if (slot->method) {
                if (slot->method->templateVal) {
                    TzdValue fv = *(slot->method->templateVal);
                    fv.ensureExtra().jittedPtr = slot->method->jittedPtr;
                    return fv;
                }
                TzdValue fv(slot->method->name, slot->method->params, slot->method->body);
                fv.ensureExtra().paramTypes = slot->method->paramTypes;
                fv.ensureExtra().jittedPtr = slot->method->jittedPtr;
                return fv;
            }
        }
        if (cls->staticValues.count(name)) return cls->staticValues.at(name);
        ClassMethod* m = cls->findMethod(name);
        if (m) {
            TzdValue fv(m->name, m->params, m->body);
            fv.ensureExtra().paramTypes = m->paramTypes;
            fv.ensureExtra().jittedPtr = m->jittedPtr;
            return fv;
        }
        throw std::runtime_error("Class '" + cls->fullName + "' has no member: " + name);
    }
    if (obj.type == TzdValue::MAP) {
        auto it = obj.mapVal.find(name);
        if (it != obj.mapVal.end()) return it->second;
        return TzdValue();
    }
    throw std::runtime_error("Cannot access member '" + name + "' on value of type " +
                             bcValueToString(obj));
}

void TzdBytecodeVM::setMember(const TzdValue& obj, const std::string& name,
                              const TzdValue& val) const {
    TzdSelector sel = tzdInternSelector(name);
    if (obj.type == TzdValue::INSTANCE && obj.instanceVal) {
        obj.instanceVal->setMember(sel, name, val);
        return;
    }
    if (obj.type == TzdValue::CLASS_DEF && obj.classDefVal) {
        if (ClassField* f = obj.classDefVal->findField(name)) {
            if (f->isStatic && !f->type.empty() && f->type != "var" && f->type != "any" && f->type != "auto") {
                TzdValue converted;
                if (!isTzdValueCompatibleWithType(f->type, val, &converted)) {
                    throw std::runtime_error("类型不匹配: 无法将 " + getTzdValueTypeName(val) + " 类型的值赋给 " + f->type + " 类型的静态成员 '" + name + "' (位于类 " + obj.classDefVal->fullName + " 中)");
                }
                if (const TzdMemberSlot* slot = obj.classDefVal->tzdDispatch.find(sel)) {
                    if (slot->staticValue) {
                        *slot->staticValue = converted;
                        return;
                    }
                }
                obj.classDefVal->staticValues[name] = converted;
                return;
            }
        }
        if (const TzdMemberSlot* slot = obj.classDefVal->tzdDispatch.find(sel)) {
            if (slot->staticValue) {
                *slot->staticValue = val;
                return;
            }
        }
        obj.classDefVal->staticValues[name] = val;
        return;
    }
    if (obj.type == TzdValue::MAP) {
        const_cast<TzdValue&>(obj).mapVal[name] = val;
        return;
    }
    throw std::runtime_error("Cannot set member '" + name + "' on value of type " +
                             bcValueToString(obj));
}

static const char* opName(OpCode op) {
    switch (op) {
    case OpCode::PUSH_DOUBLE: return "PUSH_D";
    case OpCode::PUSH_INT: return "PUSH_I";
    case OpCode::PUSH_STRING: return "PUSH_S";
    case OpCode::PUSH_BOOL: return "PUSH_B";
    case OpCode::PUSH_NULL: return "PUSH_N";
    case OpCode::LOAD_LOCAL: return "LOAD_L";
    case OpCode::STORE_LOCAL: return "STORE_L";
    case OpCode::LOAD_VAR: return "LOAD_V";
    case OpCode::STORE_VAR: return "STORE_V";
    case OpCode::ADD: return "ADD";
    case OpCode::SUB: return "SUB";
    case OpCode::MUL: return "MUL";
    case OpCode::DIV: return "DIV";
    case OpCode::MOD: return "MOD";
    case OpCode::POW: return "POW";
    case OpCode::NEG: return "NEG";
    case OpCode::EQ: return "EQ";
    case OpCode::NE: return "NE";
    case OpCode::LT: return "LT";
    case OpCode::LE: return "LE";
    case OpCode::GT: return "GT";
    case OpCode::GE: return "GE";
    case OpCode::AND: return "AND";
    case OpCode::OR: return "OR";
    case OpCode::NOT: return "NOT";
    case OpCode::BIT_AND: return "BIT_AND";
    case OpCode::BIT_OR: return "BIT_OR";
    case OpCode::BIT_XOR: return "BIT_XOR";
    case OpCode::BIT_NOT: return "BIT_NOT";
    case OpCode::SHL: return "SHL";
    case OpCode::SHR: return "SHR";
    case OpCode::USHR: return "USHR";
    case OpCode::JMP: return "JMP";
    case OpCode::JMP_FALSE: return "JMP_F";
    case OpCode::JMP_TRUE: return "JMP_T";
    case OpCode::CALL_FUNC: return "CALL_F";
    case OpCode::CALL_NATIVE: return "CALL_N";
    case OpCode::CALL_VALUE: return "CALL_V";
    case OpCode::CALL_METHOD: return "CALL_M";
    case OpCode::RET: return "RET";
    case OpCode::RET_VOID: return "RET_V";
    case OpCode::POP: return "POP";
    case OpCode::DUP: return "DUP";
    case OpCode::PRINT: return "PRINT";
    case OpCode::THROW: return "THROW";
    case OpCode::SCOPE_PUSH: return "SCP_P";
    case OpCode::SCOPE_POP: return "SCP_P";
    case OpCode::LOAD_MEMBER: return "LD_M";
    case OpCode::STORE_MEMBER: return "ST_M";
    case OpCode::LOAD_INDEX: return "LD_I";
    case OpCode::STORE_INDEX: return "ST_I";
    case OpCode::NEW_OBJECT: return "NEW";
    case OpCode::MAKE_ARRAY: return "MK_ARR";
    case OpCode::MAKE_MAP: return "MK_MAP";
    case OpCode::TRY: return "TRY";
    case OpCode::TRY_END: return "TRY_END";
    case OpCode::INC_LOCAL: return "INC_L";
    case OpCode::GPU_LAUNCH: return "GPU_LAUNCH";
    case OpCode::PUSH_I32: return "PUSH_I32";
    case OpCode::RET_LOCAL: return "RET_L";
    case OpCode::LOCAL_SUB_IMM: return "L_SUB_I";
    case OpCode::LOCAL_ADD_IMM: return "L_ADD_I";
    case OpCode::ADD_LOCAL_TO_LOCAL: return "L_ADD_L";
    case OpCode::LT_JMP_FALSE: return "LT_JF";
    case OpCode::LE_JMP_FALSE: return "LE_JF";
    case OpCode::GT_JMP_FALSE: return "GT_JF";
    case OpCode::GE_JMP_FALSE: return "GE_JF";
    case OpCode::EQ_JMP_FALSE: return "EQ_JF";
    case OpCode::NE_JMP_FALSE: return "NE_JF";
    case OpCode::LOCAL_LT_IMM_JF: return "L_LT_I_JF";
    case OpCode::LOCAL_LE_IMM_JF: return "L_LE_I_JF";
    case OpCode::LOCAL_GT_IMM_JF: return "L_GT_I_JF";
    case OpCode::LOCAL_GE_IMM_JF: return "L_GE_I_JF";
    case OpCode::LOCAL_EQ_IMM_JF: return "L_EQ_I_JF";
    case OpCode::LOCAL_NE_IMM_JF: return "L_NE_I_JF";
    case OpCode::LOCAL_LT_LOCAL_JF: return "L_LT_L_JF";
    case OpCode::LOCAL_LE_LOCAL_JF: return "L_LE_L_JF";
    case OpCode::LOCAL_GT_LOCAL_JF: return "L_GT_L_JF";
    case OpCode::LOCAL_GE_LOCAL_JF: return "L_GE_L_JF";
    case OpCode::HALT: return "HALT";
    }
    return "?";
}

void TzdBytecodeVM::disassemble(const BytecodeModule& module) const {
    for (size_t fi = 0; fi < module.functions.size(); ++fi) {
        const BytecodeFunc& f = module.functions[fi];
        std::cerr << "=== func[" << fi << "] " << f.name
                  << " params=" << f.paramCount << " locals=" << f.localCount
                  << " code=" << f.code.size() << " ===\n";
        for (size_t i = 0; i < f.code.size(); ++i) {
            const Instruction& ins = f.code[i];
            std::cerr << "  " << i << ": " << opName(ins.op)
                      << " " << ins.arg1 << " " << ins.arg2 << "\n";
        }
    }
}

TzdValue TzdBytecodeVM::runBytecodeFunc(const BytecodeModule& module,
                                        size_t funcIndex,
                                        const std::vector<TzdValue>& args) {
    return runBytecodeFunc(module, funcIndex, args.data(), args.size());
}

TzdValue TzdBytecodeVM::runBytecodeFunc(const BytecodeModule& module,
                                        size_t funcIndex,
                                        const TzdValue* argsData,
                                        size_t argCount) {
    if (funcIndex >= module.functions.size()) return TzdValue();
    const BytecodeFunc* funcsData = module.functions.data();
    const ConstEntry* constsData = module.constants.data();
    const bool canJit = (m_interp && !m_interp->m_noJit);

    const BytecodeFunc* curFunc = &funcsData[funcIndex];
    const Instruction* code = curFunc->code.data();
    const Instruction* codeEnd = code + curFunc->code.size();
    const Instruction* ip = code;

    size_t initialFrameBase = m_frames.size();
    size_t initialLocalBase = m_localTop;
    size_t initialStackBase = m_sp;
    size_t initialHandlerBase = m_handlers.size();

    size_t currentFuncIdx = funcIndex;
    size_t localBase = m_localTop;
    int curLocalsCount = (curFunc->localCount > curFunc->paramCount) ? curFunc->localCount : curFunc->paramCount;
    size_t needed = localBase + (size_t)curLocalsCount + 1;
    if (m_vmLocals.size() < needed) {
        m_vmLocals.resize((std::max)(m_vmLocals.size() * 2, needed + 256));
    }
    m_localTop = needed;

    VMVal* localsBasePtr = m_vmLocals.data();
    VMVal* locals = localsBasePtr + localBase;

    // Copy initial arguments into locals (with type check & coercion when declared)
    if (!curFunc->hasDeclaredTypes) {
        for (int i = 0; i < curFunc->paramCount && i < (int)argCount; ++i) {
            if (locals[i].tag >= VMVal::V_INSTANCE) vmRelease(locals[i]);
            locals[i] = tzdToVM(argsData[i]);
        }
    } else {
        for (int i = 0; i < curFunc->paramCount && i < (int)argCount; ++i) {
            if (locals[i].tag >= VMVal::V_INSTANCE) vmRelease(locals[i]);
            if (i < (int)curFunc->localDeclaredTypes.size() && !curFunc->localDeclaredTypes[i].empty()) {
                const std::string& expectedType = curFunc->localDeclaredTypes[i];
                TzdValue converted;
                if (!isTzdValueCompatibleWithType(expectedType, argsData[i], &converted)) {
                    std::string paramName = (i < (int)curFunc->localNames.size() && !curFunc->localNames[i].empty())
                        ? curFunc->localNames[i] : std::to_string(i);
                    throw std::runtime_error("类型不匹配: 函数参数 '" + paramName + "' 期望类型 " +
                        expectedType + "，但传入了 " + getTzdValueTypeName(argsData[i]) + " 类型的值");
                }
                converted.setDeclaredType(expectedType);
                locals[i] = tzdMoveToVM(std::move(converted));
            } else {
                locals[i] = tzdToVM(argsData[i]);
            }
        }
    }

    size_t stackBase = m_sp;
    size_t stackNeed = stackBase + (size_t)(curFunc->maxStackDepth > 0 ? curFunc->maxStackDepth : 256) + 32;
    if (m_vmStack.size() < stackNeed) {
        m_vmStack.resize((std::max)(m_vmStack.size() * 2, stackNeed));
    }
    VMVal* stackBasePtr = m_vmStack.data();
    VMVal* sp = stackBasePtr + m_sp;

    size_t handlerBase = m_handlers.size();
    TzdValue result; // default null

    auto syncSpToMember = [&]() { m_sp = (size_t)(sp - stackBasePtr); };

    for (;;) {
    try {
    while (ip < codeEnd) {
        const Instruction& instr = *ip;
        switch (instr.op) {
            // ---- Fast Immediate & Constants ----
            case OpCode::PUSH_I32: {
                sp->tag = VMVal::V_INT;
                sp->iVal = instr.arg1;
                ++sp; ++ip; break;
            }
            case OpCode::PUSH_DOUBLE: {
                sp->tag = VMVal::V_DOUBLE;
                sp->dVal = constsData[instr.arg1].dVal;
                ++sp; ++ip; break;
            }
            case OpCode::PUSH_INT: {
                const ConstEntry& c = constsData[instr.arg1];
                if (c.type == ConstEntry::BIGINT) {
                    TzdValue v;
                    v.type = TzdValue::BIGINT;
                    v.sVal = c.sVal;
                    sp->tag = VMVal::V_BOXED;
                    sp->boxed = new BoxedVal(std::move(v));
                } else {
                    sp->tag = VMVal::V_INT;
                    sp->iVal = c.iVal;
                }
                ++sp; ++ip; break;
            }
            case OpCode::PUSH_STRING: {
                sp->tag = VMVal::V_BOXED;
                sp->boxed = new BoxedVal(TzdValue(constsData[instr.arg1].sVal));
                ++sp; ++ip; break;
            }
            case OpCode::PUSH_BOOL: {
                sp->tag = VMVal::V_BOOL;
                sp->bVal = constsData[instr.arg1].bVal;
                ++sp; ++ip; break;
            }
            case OpCode::PUSH_NULL: {
                sp->tag = VMVal::V_NONE;
                sp->iVal = 0;
                ++sp; ++ip; break;
            }

            // ---- Variables ----
            case OpCode::LOAD_LOCAL: {
                const VMVal& v = locals[instr.arg1];
                *sp = v;
                if (v.tag >= VMVal::V_INSTANCE) {
                    if (v.tag == VMVal::V_INSTANCE) { if (v.inst) v.inst->retain(); }
                    else if (v.boxed) ++v.boxed->refCount;
                }
                ++sp; ++ip; break;
            }
            case OpCode::STORE_LOCAL: {
                if (sp > stackBasePtr + stackBase) {
                    int slot = instr.arg1;
                    if (curFunc->hasDeclaredTypes && slot < (int)curFunc->localDeclaredTypes.size() && !curFunc->localDeclaredTypes[slot].empty()) {
                        const std::string& expectedType = curFunc->localDeclaredTypes[slot];
                        TzdValue val = vmToTzd(*(sp - 1));
                        TzdValue converted;
                        if (!isTzdValueCompatibleWithType(expectedType, val, &converted)) {
                            std::string varName = (slot < (int)curFunc->localNames.size() && !curFunc->localNames[slot].empty()) ? curFunc->localNames[slot] : std::to_string(slot);
                            throw std::runtime_error("类型不匹配: 无法将 " + getTzdValueTypeName(val) + " 类型的值赋给 " + expectedType + " 类型的局部变量 '" + varName + "'");
                        }
                        vmRelease(*--sp);
                        converted.setDeclaredType(expectedType);
                        if (locals[slot].tag >= VMVal::V_INSTANCE) vmRelease(locals[slot]);
                        locals[slot] = tzdMoveToVM(std::move(converted));
                    } else {
                        vmStoreMove(locals[slot], *--sp);
                    }
                }
                ++ip; break;
            }
            case OpCode::INC_LOCAL: {
                VMVal& v = locals[instr.arg1];
                if (v.tag == VMVal::V_INT) {
                    v.iVal += instr.arg2;
                } else if (v.tag == VMVal::V_DOUBLE) {
                    v.dVal += instr.arg2;
                }
                ++ip; break;
            }
            case OpCode::LOCAL_SUB_IMM: {
                const VMVal& v = locals[instr.arg1];
                if (v.tag == VMVal::V_INT) {
                    sp->tag = VMVal::V_INT;
                    sp->iVal = v.iVal - instr.arg2;
                } else if (v.tag == VMVal::V_DOUBLE) {
                    sp->tag = VMVal::V_DOUBLE;
                    sp->dVal = v.dVal - (double)instr.arg2;
                } else {
                    sp->tag = VMVal::V_DOUBLE;
                    sp->dVal = vmAsDouble(v) - (double)instr.arg2;
                }
                ++sp; ++ip; break;
            }
            case OpCode::LOCAL_ADD_IMM: {
                const VMVal& v = locals[instr.arg1];
                if (v.tag == VMVal::V_INT) {
                    sp->tag = VMVal::V_INT;
                    sp->iVal = v.iVal + instr.arg2;
                } else if (v.tag == VMVal::V_DOUBLE) {
                    sp->tag = VMVal::V_DOUBLE;
                    sp->dVal = v.dVal + (double)instr.arg2;
                } else if (v.tag == VMVal::V_BOXED && v.boxed && v.boxed->val.type == TzdValue::STRING) {
                    sp->tag = VMVal::V_BOXED;
                    sp->boxed = new BoxedVal(TzdValue(v.boxed->val.sVal + std::to_string(instr.arg2)));
                } else {
                    sp->tag = VMVal::V_DOUBLE;
                    sp->dVal = vmAsDouble(v) + (double)instr.arg2;
                }
                ++sp; ++ip; break;
            }
            case OpCode::ADD_LOCAL_TO_LOCAL: {
                VMVal& dst = locals[instr.arg1];
                const VMVal& src = locals[instr.arg2];
                if (dst.tag == VMVal::V_INT && src.tag == VMVal::V_INT) {
                    dst.iVal += src.iVal;
                } else if (dst.tag == VMVal::V_DOUBLE && src.tag == VMVal::V_DOUBLE) {
                    dst.dVal += src.dVal;
                } else if (dst.tag == VMVal::V_DOUBLE && src.tag == VMVal::V_INT) {
                    dst.dVal += (double)src.iVal;
                } else if (dst.tag == VMVal::V_INT && src.tag == VMVal::V_DOUBLE) {
                    dst.tag = VMVal::V_DOUBLE;
                    dst.dVal = (double)dst.iVal + src.dVal;
                } else {
                    TzdValue a = vmToTzd(dst);
                    TzdValue b = vmToTzd(src);
                    TzdValue res;
                    if (a.type == TzdValue::STRING || b.type == TzdValue::STRING) {
                        res = TzdValue(bcValueToString(a) + bcValueToString(b));
                    } else if (bcNeedsBigint(a, b)) {
                        res = bcBigintArith(a, b, '+');
                    } else {
                        res = TzdValue(bcAsDouble(a) + bcAsDouble(b));
                    }
                    if (dst.tag >= VMVal::V_INSTANCE) vmRelease(dst);
                    dst = tzdMoveToVM(std::move(res));
                }
                ++ip; break;
            }
            case OpCode::LOAD_VAR: {
                const std::string& name = constsData[instr.arg1].sVal;
                auto it = module.funcIndex.find(name);
                if (it != module.funcIndex.end()) {
                    TzdValue fv;
                    fv.type = TzdValue::FUNCTION;
                    fv.name = name;
                    fv.ensureExtra().params = module.functions[it->second].paramNames;
                    if (name.rfind("__lambda_", 0) == 0) {
                        auto cl = std::make_shared<std::unordered_map<std::string, TzdValue>>();
                        if (m_interp && m_interp->scopes.size() > 1) {
                            for (size_t si = 1; si < m_interp->scopes.size(); ++si) {
                                for (const auto& [k, val] : m_interp->scopes[si]) {
                                    (*cl)[k] = val;
                                }
                            }
                        }
                        for (size_t li = 0; li < curFunc->localNames.size() && (int)li < curFunc->localCount; ++li) {
                            if (!curFunc->localNames[li].empty() && curFunc->localNames[li] != "this") {
                                (*cl)[curFunc->localNames[li]] = vmToTzd(locals[li]);
                            }
                        }
                        if (!cl->empty()) {
                            fv.ensureExtra().closureScope = std::move(cl);
                        }
                    }
                    *sp++ = tzdMoveToVM(std::move(fv));
                } else if (m_interp && m_interp->scopes.size() == 1) {
                    auto sit = m_interp->scopes[0].find(name);
                    if (sit != m_interp->scopes[0].end()) {
                        *sp++ = tzdToVM(sit->second);
                    } else {
                        *sp++ = tzdToVM(m_interp->getVariable(name, nullptr));
                    }
                } else {
                    *sp++ = tzdToVM(m_interp->getVariable(name, nullptr));
                }
                ++ip; break;
            }
            case OpCode::STORE_VAR: {
                if (sp > stackBasePtr + stackBase) {
                    const std::string& name = constsData[instr.arg1].sVal;
                    TzdValue v = vmMoveToTzd(*--sp);
                    m_interp->setVariable(name, v);
                }
                ++ip; break;
            }

            // ---- Arithmetic ----
            case OpCode::ADD: {
                VMVal& a = sp[-2];
                VMVal& b = sp[-1];
                if (a.tag == VMVal::V_INT && b.tag == VMVal::V_INT) {
                    a.iVal += b.iVal;
                    --sp; ++ip; break;
                }
                if (a.tag == VMVal::V_DOUBLE && b.tag == VMVal::V_DOUBLE) {
                    a.dVal += b.dVal;
                    --sp; ++ip; break;
                }
                if (a.tag == VMVal::V_INT && b.tag == VMVal::V_DOUBLE) {
                    a.tag = VMVal::V_DOUBLE;
                    a.dVal = (double)a.iVal + b.dVal;
                    --sp; ++ip; break;
                }
                if (a.tag == VMVal::V_DOUBLE && b.tag == VMVal::V_INT) {
                    a.dVal += (double)b.iVal;
                    --sp; ++ip; break;
                }
                TzdValue tb = vmMoveToTzd(*--sp);
                TzdValue ta = vmMoveToTzd(*--sp);
                if (ta.type == TzdValue::STRING || tb.type == TzdValue::STRING) {
                    *sp++ = tzdMoveToVM(TzdValue(bcValueToString(ta) + bcValueToString(tb)));
                } else if (bcNeedsBigint(ta, tb)) {
                    *sp++ = tzdMoveToVM(bcBigintArith(ta, tb, '+'));
                } else {
                    sp->tag = VMVal::V_DOUBLE;
                    sp->dVal = bcAsDouble(ta) + bcAsDouble(tb);
                    ++sp;
                }
                ++ip; break;
            }
            case OpCode::SUB: {
                VMVal& a = sp[-2];
                VMVal& b = sp[-1];
                if (a.tag == VMVal::V_INT && b.tag == VMVal::V_INT) {
                    a.iVal -= b.iVal;
                    --sp; ++ip; break;
                }
                if (a.tag == VMVal::V_DOUBLE && b.tag == VMVal::V_DOUBLE) {
                    a.dVal -= b.dVal;
                    --sp; ++ip; break;
                }
                if (a.tag == VMVal::V_INT && b.tag == VMVal::V_DOUBLE) {
                    a.tag = VMVal::V_DOUBLE;
                    a.dVal = (double)a.iVal - b.dVal;
                    --sp; ++ip; break;
                }
                if (a.tag == VMVal::V_DOUBLE && b.tag == VMVal::V_INT) {
                    a.dVal -= (double)b.iVal;
                    --sp; ++ip; break;
                }
                TzdValue tb = vmMoveToTzd(*--sp);
                TzdValue ta = vmMoveToTzd(*--sp);
                if (bcNeedsBigint(ta, tb)) {
                    *sp++ = tzdMoveToVM(bcBigintArith(ta, tb, '-'));
                } else {
                    sp->tag = VMVal::V_DOUBLE;
                    sp->dVal = bcAsDouble(ta) - bcAsDouble(tb);
                    ++sp;
                }
                ++ip; break;
            }
            case OpCode::MUL: {
                VMVal& a = sp[-2];
                VMVal& b = sp[-1];
                if (a.tag == VMVal::V_INT && b.tag == VMVal::V_INT) {
                    a.iVal *= b.iVal;
                    --sp; ++ip; break;
                }
                if (a.tag == VMVal::V_DOUBLE && b.tag == VMVal::V_DOUBLE) {
                    a.dVal *= b.dVal;
                    --sp; ++ip; break;
                }
                if (a.tag == VMVal::V_INT && b.tag == VMVal::V_DOUBLE) {
                    a.tag = VMVal::V_DOUBLE;
                    a.dVal = (double)a.iVal * b.dVal;
                    --sp; ++ip; break;
                }
                if (a.tag == VMVal::V_DOUBLE && b.tag == VMVal::V_INT) {
                    a.dVal *= (double)b.iVal;
                    --sp; ++ip; break;
                }
                TzdValue tb = vmMoveToTzd(*--sp);
                TzdValue ta = vmMoveToTzd(*--sp);
                if (bcNeedsBigint(ta, tb)) {
                    *sp++ = tzdMoveToVM(bcBigintArith(ta, tb, '*'));
                } else {
                    sp->tag = VMVal::V_DOUBLE;
                    sp->dVal = bcAsDouble(ta) * bcAsDouble(tb);
                    ++sp;
                }
                ++ip; break;
            }
            case OpCode::DIV: {
                VMVal& a = sp[-2];
                VMVal& b = sp[-1];
                if (a.tag == VMVal::V_INT && b.tag == VMVal::V_INT && b.iVal != 0) {
                    a.iVal /= b.iVal;
                    --sp; ++ip; break;
                }
                if (a.tag == VMVal::V_DOUBLE && b.tag == VMVal::V_DOUBLE && b.dVal != 0.0) {
                    a.dVal /= b.dVal;
                    --sp; ++ip; break;
                }
                TzdValue tb = vmMoveToTzd(*--sp);
                TzdValue ta = vmMoveToTzd(*--sp);
                if (vmIsIntLike(ta) && vmIsIntLike(tb)) {
                    if (tb.lVal == 0) throw std::runtime_error("Division by zero");
                    sp->tag = VMVal::V_INT;
                    sp->iVal = ta.lVal / tb.lVal;
                    ++sp;
                } else if (bcNeedsBigint(ta, tb)) {
                    *sp++ = tzdMoveToVM(bcBigintArith(ta, tb, '/'));
                } else {
                    double r = bcAsDouble(tb);
                    if (r == 0.0) throw std::runtime_error("Division by zero");
                    sp->tag = VMVal::V_DOUBLE;
                    sp->dVal = bcAsDouble(ta) / r;
                    ++sp;
                }
                ++ip; break;
            }
            case OpCode::MOD: {
                VMVal& a = sp[-2];
                VMVal& b = sp[-1];
                if (a.tag == VMVal::V_INT && b.tag == VMVal::V_INT && b.iVal != 0) {
                    a.iVal %= b.iVal;
                    --sp; ++ip; break;
                }
                TzdValue tb = vmMoveToTzd(*--sp);
                TzdValue ta = vmMoveToTzd(*--sp);
                if (vmIsIntLike(ta) && vmIsIntLike(tb) && tb.lVal != 0) {
                    sp->tag = VMVal::V_INT;
                    sp->iVal = ta.lVal % tb.lVal;
                    ++sp;
                } else if (bcNeedsBigint(ta, tb)) {
                    *sp++ = tzdMoveToVM(bcBigintArith(ta, tb, '%'));
                } else {
                    double r = bcAsDouble(tb);
                    if (r == 0.0) throw std::runtime_error("Modulo by zero");
                    sp->tag = VMVal::V_DOUBLE;
                    sp->dVal = std::fmod(bcAsDouble(ta), r);
                    ++sp;
                }
                ++ip; break;
            }
            case OpCode::POW: {
                double r = vmAsDouble(*--sp);
                if (sp[-1].tag >= VMVal::V_INSTANCE) {
                    double l = vmAsDouble(sp[-1]);
                    vmRelease(sp[-1]);
                    sp[-1].tag = VMVal::V_DOUBLE;
                    sp[-1].dVal = std::pow(l, r);
                } else {
                    sp[-1].dVal = std::pow(vmAsDouble(sp[-1]), r);
                    sp[-1].tag = VMVal::V_DOUBLE;
                }
                ++ip; break;
            }
            case OpCode::NEG: {
                VMVal& a = sp[-1];
                if (a.tag == VMVal::V_INT) {
                    a.iVal = -a.iVal;
                } else if (a.tag == VMVal::V_DOUBLE) {
                    a.dVal = -a.dVal;
                } else {
                    double d = -vmAsDouble(a);
                    if (a.tag >= VMVal::V_INSTANCE) vmRelease(a);
                    a.tag = VMVal::V_DOUBLE;
                    a.dVal = d;
                }
                ++ip; break;
            }

            // ---- Comparison ----
            case OpCode::EQ: {
                VMVal& a = sp[-2]; VMVal& b = sp[-1];
                if (a.tag == VMVal::V_INT && b.tag == VMVal::V_INT) {
                    a.bVal = (a.iVal == b.iVal); a.tag = VMVal::V_BOOL; --sp; ++ip; break;
                }
                if (a.tag == VMVal::V_DOUBLE && b.tag == VMVal::V_DOUBLE) {
                    a.bVal = (a.dVal == b.dVal); a.tag = VMVal::V_BOOL; --sp; ++ip; break;
                }
                if (a.tag == VMVal::V_BOOL && b.tag == VMVal::V_BOOL) {
                    a.bVal = (a.bVal == b.bVal); --sp; ++ip; break;
                }
                TzdValue tb = vmMoveToTzd(*--sp);
                TzdValue ta = vmMoveToTzd(*--sp);
                sp->tag = VMVal::V_BOOL;
                sp->bVal = TzdInterpreter::valuesEqual(ta, tb);
                ++sp; ++ip; break;
            }
            case OpCode::NE: {
                VMVal& a = sp[-2]; VMVal& b = sp[-1];
                if (a.tag == VMVal::V_INT && b.tag == VMVal::V_INT) {
                    a.bVal = (a.iVal != b.iVal); a.tag = VMVal::V_BOOL; --sp; ++ip; break;
                }
                if (a.tag == VMVal::V_DOUBLE && b.tag == VMVal::V_DOUBLE) {
                    a.bVal = (a.dVal != b.dVal); a.tag = VMVal::V_BOOL; --sp; ++ip; break;
                }
                if (a.tag == VMVal::V_BOOL && b.tag == VMVal::V_BOOL) {
                    a.bVal = (a.bVal != b.bVal); --sp; ++ip; break;
                }
                TzdValue tb = vmMoveToTzd(*--sp);
                TzdValue ta = vmMoveToTzd(*--sp);
                sp->tag = VMVal::V_BOOL;
                sp->bVal = !TzdInterpreter::valuesEqual(ta, tb);
                ++sp; ++ip; break;
            }
            case OpCode::LT: {
                VMVal& a = sp[-2]; VMVal& b = sp[-1];
                if (a.tag == VMVal::V_INT && b.tag == VMVal::V_INT) {
                    a.bVal = (a.iVal < b.iVal); a.tag = VMVal::V_BOOL; --sp; ++ip; break;
                }
                if (a.tag == VMVal::V_DOUBLE && b.tag == VMVal::V_DOUBLE) {
                    a.bVal = (a.dVal < b.dVal); a.tag = VMVal::V_BOOL; --sp; ++ip; break;
                }
                double da = vmAsDouble(a), db = vmAsDouble(b);
                if (b.tag >= VMVal::V_INSTANCE) vmRelease(b);
                if (a.tag >= VMVal::V_INSTANCE) vmRelease(a);
                a.tag = VMVal::V_BOOL; a.bVal = (da < db);
                --sp; ++ip; break;
            }
            case OpCode::LE: {
                VMVal& a = sp[-2]; VMVal& b = sp[-1];
                if (a.tag == VMVal::V_INT && b.tag == VMVal::V_INT) {
                    a.bVal = (a.iVal <= b.iVal); a.tag = VMVal::V_BOOL; --sp; ++ip; break;
                }
                if (a.tag == VMVal::V_DOUBLE && b.tag == VMVal::V_DOUBLE) {
                    a.bVal = (a.dVal <= b.dVal); a.tag = VMVal::V_BOOL; --sp; ++ip; break;
                }
                double da = vmAsDouble(a), db = vmAsDouble(b);
                if (b.tag >= VMVal::V_INSTANCE) vmRelease(b);
                if (a.tag >= VMVal::V_INSTANCE) vmRelease(a);
                a.tag = VMVal::V_BOOL; a.bVal = (da <= db);
                --sp; ++ip; break;
            }
            case OpCode::GT: {
                VMVal& a = sp[-2]; VMVal& b = sp[-1];
                if (a.tag == VMVal::V_INT && b.tag == VMVal::V_INT) {
                    a.bVal = (a.iVal > b.iVal); a.tag = VMVal::V_BOOL; --sp; ++ip; break;
                }
                if (a.tag == VMVal::V_DOUBLE && b.tag == VMVal::V_DOUBLE) {
                    a.bVal = (a.dVal > b.dVal); a.tag = VMVal::V_BOOL; --sp; ++ip; break;
                }
                double da = vmAsDouble(a), db = vmAsDouble(b);
                if (b.tag >= VMVal::V_INSTANCE) vmRelease(b);
                if (a.tag >= VMVal::V_INSTANCE) vmRelease(a);
                a.tag = VMVal::V_BOOL; a.bVal = (da > db);
                --sp; ++ip; break;
            }
            case OpCode::GE: {
                VMVal& a = sp[-2]; VMVal& b = sp[-1];
                if (a.tag == VMVal::V_INT && b.tag == VMVal::V_INT) {
                    a.bVal = (a.iVal >= b.iVal); a.tag = VMVal::V_BOOL; --sp; ++ip; break;
                }
                if (a.tag == VMVal::V_DOUBLE && b.tag == VMVal::V_DOUBLE) {
                    a.bVal = (a.dVal >= b.dVal); a.tag = VMVal::V_BOOL; --sp; ++ip; break;
                }
                double da = vmAsDouble(a), db = vmAsDouble(b);
                if (b.tag >= VMVal::V_INSTANCE) vmRelease(b);
                if (a.tag >= VMVal::V_INSTANCE) vmRelease(a);
                a.tag = VMVal::V_BOOL; a.bVal = (da >= db);
                --sp; ++ip; break;
            }

            // ---- Logical ----
            case OpCode::AND: {
                bool r = vmIsTruthy(sp[-2]) && vmIsTruthy(sp[-1]);
                if (sp[-1].tag >= VMVal::V_INSTANCE) vmRelease(sp[-1]);
                if (sp[-2].tag >= VMVal::V_INSTANCE) vmRelease(sp[-2]);
                sp[-2].tag = VMVal::V_BOOL; sp[-2].bVal = r;
                --sp; ++ip; break;
            }
            case OpCode::OR: {
                bool r = vmIsTruthy(sp[-2]) || vmIsTruthy(sp[-1]);
                if (sp[-1].tag >= VMVal::V_INSTANCE) vmRelease(sp[-1]);
                if (sp[-2].tag >= VMVal::V_INSTANCE) vmRelease(sp[-2]);
                sp[-2].tag = VMVal::V_BOOL; sp[-2].bVal = r;
                --sp; ++ip; break;
            }
            case OpCode::NOT: {
                VMVal& a = sp[-1];
                if (a.tag == VMVal::V_BOOL) {
                    a.bVal = !a.bVal;
                } else {
                    bool r = !vmIsTruthy(a);
                    if (a.tag >= VMVal::V_INSTANCE) vmRelease(a);
                    a.tag = VMVal::V_BOOL;
                    a.bVal = r;
                }
                ++ip; break;
            }

            // ---- Bitwise ----
            case OpCode::BIT_AND: {
                int64_t r = vmAsInt64(sp[-2]) & vmAsInt64(sp[-1]);
                if (sp[-1].tag >= VMVal::V_INSTANCE) vmRelease(sp[-1]);
                if (sp[-2].tag >= VMVal::V_INSTANCE) vmRelease(sp[-2]);
                sp[-2].tag = VMVal::V_INT; sp[-2].iVal = r;
                --sp; ++ip; break;
            }
            case OpCode::BIT_OR: {
                int64_t r = vmAsInt64(sp[-2]) | vmAsInt64(sp[-1]);
                if (sp[-1].tag >= VMVal::V_INSTANCE) vmRelease(sp[-1]);
                if (sp[-2].tag >= VMVal::V_INSTANCE) vmRelease(sp[-2]);
                sp[-2].tag = VMVal::V_INT; sp[-2].iVal = r;
                --sp; ++ip; break;
            }
            case OpCode::BIT_XOR: {
                int64_t r = vmAsInt64(sp[-2]) ^ vmAsInt64(sp[-1]);
                if (sp[-1].tag >= VMVal::V_INSTANCE) vmRelease(sp[-1]);
                if (sp[-2].tag >= VMVal::V_INSTANCE) vmRelease(sp[-2]);
                sp[-2].tag = VMVal::V_INT; sp[-2].iVal = r;
                --sp; ++ip; break;
            }
            case OpCode::BIT_NOT: {
                int64_t r = ~vmAsInt64(sp[-1]);
                if (sp[-1].tag >= VMVal::V_INSTANCE) vmRelease(sp[-1]);
                sp[-1].tag = VMVal::V_INT; sp[-1].iVal = r;
                ++ip; break;
            }
            case OpCode::SHL: {
                int64_t r = vmAsInt64(sp[-2]) << (vmAsInt64(sp[-1]) & 63);
                if (sp[-1].tag >= VMVal::V_INSTANCE) vmRelease(sp[-1]);
                if (sp[-2].tag >= VMVal::V_INSTANCE) vmRelease(sp[-2]);
                sp[-2].tag = VMVal::V_INT; sp[-2].iVal = r;
                --sp; ++ip; break;
            }
            case OpCode::SHR: {
                int64_t r = vmAsInt64(sp[-2]) >> (vmAsInt64(sp[-1]) & 63);
                if (sp[-1].tag >= VMVal::V_INSTANCE) vmRelease(sp[-1]);
                if (sp[-2].tag >= VMVal::V_INSTANCE) vmRelease(sp[-2]);
                sp[-2].tag = VMVal::V_INT; sp[-2].iVal = r;
                --sp; ++ip; break;
            }
            case OpCode::USHR: {
                uint64_t r = (uint64_t)vmAsInt64(sp[-2]) >> (vmAsInt64(sp[-1]) & 63);
                if (sp[-1].tag >= VMVal::V_INSTANCE) vmRelease(sp[-1]);
                if (sp[-2].tag >= VMVal::V_INSTANCE) vmRelease(sp[-2]);
                sp[-2].tag = VMVal::V_INT; sp[-2].iVal = (int64_t)r;
                --sp; ++ip; break;
            }

            // ---- Control flow ----
            case OpCode::JMP: {
                ip = code + instr.arg1;
                break;
            }
            case OpCode::JMP_FALSE: {
                const VMVal& top = *--sp;
                bool truthy;
                if (top.tag == VMVal::V_BOOL) truthy = top.bVal;
                else if (top.tag == VMVal::V_INT) truthy = (top.iVal != 0);
                else {
                    truthy = vmIsTruthy(top);
                    if (top.tag >= VMVal::V_INSTANCE) vmRelease(const_cast<VMVal&>(top));
                }
                ip = truthy ? (ip + 1) : (code + instr.arg1);
                break;
            }
            case OpCode::JMP_TRUE: {
                const VMVal& top = *--sp;
                bool truthy;
                if (top.tag == VMVal::V_BOOL) truthy = top.bVal;
                else if (top.tag == VMVal::V_INT) truthy = (top.iVal != 0);
                else {
                    truthy = vmIsTruthy(top);
                    if (top.tag >= VMVal::V_INSTANCE) vmRelease(const_cast<VMVal&>(top));
                }
                ip = truthy ? (code + instr.arg1) : (ip + 1);
                break;
            }

            // ---- Fused Compare + Jump Superinstructions ----
            case OpCode::LT_JMP_FALSE: {
                VMVal& a = sp[-2]; VMVal& b = sp[-1];
                bool cond;
                if (a.tag == VMVal::V_INT && b.tag == VMVal::V_INT) cond = (a.iVal < b.iVal);
                else if (a.tag == VMVal::V_DOUBLE && b.tag == VMVal::V_DOUBLE) cond = (a.dVal < b.dVal);
                else { cond = vmAsDouble(a) < vmAsDouble(b); if (b.tag >= VMVal::V_INSTANCE) vmRelease(b); if (a.tag >= VMVal::V_INSTANCE) vmRelease(a); }
                sp -= 2;
                ip = cond ? (ip + 1) : (code + instr.arg1);
                break;
            }
            case OpCode::LE_JMP_FALSE: {
                VMVal& a = sp[-2]; VMVal& b = sp[-1];
                bool cond;
                if (a.tag == VMVal::V_INT && b.tag == VMVal::V_INT) cond = (a.iVal <= b.iVal);
                else if (a.tag == VMVal::V_DOUBLE && b.tag == VMVal::V_DOUBLE) cond = (a.dVal <= b.dVal);
                else { cond = vmAsDouble(a) <= vmAsDouble(b); if (b.tag >= VMVal::V_INSTANCE) vmRelease(b); if (a.tag >= VMVal::V_INSTANCE) vmRelease(a); }
                sp -= 2;
                ip = cond ? (ip + 1) : (code + instr.arg1);
                break;
            }
            case OpCode::GT_JMP_FALSE: {
                VMVal& a = sp[-2]; VMVal& b = sp[-1];
                bool cond;
                if (a.tag == VMVal::V_INT && b.tag == VMVal::V_INT) cond = (a.iVal > b.iVal);
                else if (a.tag == VMVal::V_DOUBLE && b.tag == VMVal::V_DOUBLE) cond = (a.dVal > b.dVal);
                else { cond = vmAsDouble(a) > vmAsDouble(b); if (b.tag >= VMVal::V_INSTANCE) vmRelease(b); if (a.tag >= VMVal::V_INSTANCE) vmRelease(a); }
                sp -= 2;
                ip = cond ? (ip + 1) : (code + instr.arg1);
                break;
            }
            case OpCode::GE_JMP_FALSE: {
                VMVal& a = sp[-2]; VMVal& b = sp[-1];
                bool cond;
                if (a.tag == VMVal::V_INT && b.tag == VMVal::V_INT) cond = (a.iVal >= b.iVal);
                else if (a.tag == VMVal::V_DOUBLE && b.tag == VMVal::V_DOUBLE) cond = (a.dVal >= b.dVal);
                else { cond = vmAsDouble(a) >= vmAsDouble(b); if (b.tag >= VMVal::V_INSTANCE) vmRelease(b); if (a.tag >= VMVal::V_INSTANCE) vmRelease(a); }
                sp -= 2;
                ip = cond ? (ip + 1) : (code + instr.arg1);
                break;
            }
            case OpCode::EQ_JMP_FALSE: {
                VMVal& a = sp[-2]; VMVal& b = sp[-1];
                bool cond;
                if (a.tag == VMVal::V_INT && b.tag == VMVal::V_INT) cond = (a.iVal == b.iVal);
                else if (a.tag == VMVal::V_DOUBLE && b.tag == VMVal::V_DOUBLE) cond = (a.dVal == b.dVal);
                else if (a.tag == VMVal::V_BOOL && b.tag == VMVal::V_BOOL) cond = (a.bVal == b.bVal);
                else { cond = TzdInterpreter::valuesEqual(vmToTzd(a), vmToTzd(b)); if (b.tag >= VMVal::V_INSTANCE) vmRelease(b); if (a.tag >= VMVal::V_INSTANCE) vmRelease(a); }
                sp -= 2;
                ip = cond ? (ip + 1) : (code + instr.arg1);
                break;
            }
            case OpCode::NE_JMP_FALSE: {
                VMVal& a = sp[-2]; VMVal& b = sp[-1];
                bool cond;
                if (a.tag == VMVal::V_INT && b.tag == VMVal::V_INT) cond = (a.iVal != b.iVal);
                else if (a.tag == VMVal::V_DOUBLE && b.tag == VMVal::V_DOUBLE) cond = (a.dVal != b.dVal);
                else if (a.tag == VMVal::V_BOOL && b.tag == VMVal::V_BOOL) cond = (a.bVal != b.bVal);
                else { cond = !TzdInterpreter::valuesEqual(vmToTzd(a), vmToTzd(b)); if (b.tag >= VMVal::V_INSTANCE) vmRelease(b); if (a.tag >= VMVal::V_INSTANCE) vmRelease(a); }
                sp -= 2;
                ip = cond ? (ip + 1) : (code + instr.arg1);
                break;
            }

            case OpCode::LOCAL_LT_IMM_JF: {
                const VMVal& v = locals[instr.arg1];
                bool cond = (v.tag == VMVal::V_INT) ? (v.iVal < instr.arg2) : (vmAsDouble(v) < (double)instr.arg2);
                ip = cond ? (ip + 1) : (code + instr.cache);
                break;
            }
            case OpCode::LOCAL_LE_IMM_JF: {
                const VMVal& v = locals[instr.arg1];
                bool cond = (v.tag == VMVal::V_INT) ? (v.iVal <= instr.arg2) : (vmAsDouble(v) <= (double)instr.arg2);
                ip = cond ? (ip + 1) : (code + instr.cache);
                break;
            }
            case OpCode::LOCAL_GT_IMM_JF: {
                const VMVal& v = locals[instr.arg1];
                bool cond = (v.tag == VMVal::V_INT) ? (v.iVal > instr.arg2) : (vmAsDouble(v) > (double)instr.arg2);
                ip = cond ? (ip + 1) : (code + instr.cache);
                break;
            }
            case OpCode::LOCAL_GE_IMM_JF: {
                const VMVal& v = locals[instr.arg1];
                bool cond = (v.tag == VMVal::V_INT) ? (v.iVal >= instr.arg2) : (vmAsDouble(v) >= (double)instr.arg2);
                ip = cond ? (ip + 1) : (code + instr.cache);
                break;
            }
            case OpCode::LOCAL_EQ_IMM_JF: {
                const VMVal& v = locals[instr.arg1];
                bool cond = (v.tag == VMVal::V_INT) ? (v.iVal == instr.arg2) :
                            (v.tag == VMVal::V_DOUBLE) ? (v.dVal == (double)instr.arg2) :
                            TzdInterpreter::valuesEqual(vmToTzd(v), TzdValue((int)instr.arg2));
                ip = cond ? (ip + 1) : (code + instr.cache);
                break;
            }
            case OpCode::LOCAL_NE_IMM_JF: {
                const VMVal& v = locals[instr.arg1];
                bool cond = (v.tag == VMVal::V_INT) ? (v.iVal != instr.arg2) :
                            (v.tag == VMVal::V_DOUBLE) ? (v.dVal != (double)instr.arg2) :
                            !TzdInterpreter::valuesEqual(vmToTzd(v), TzdValue((int)instr.arg2));
                ip = cond ? (ip + 1) : (code + instr.cache);
                break;
            }

            case OpCode::LOCAL_LT_LOCAL_JF: {
                const VMVal& a = locals[instr.arg1];
                const VMVal& b = locals[instr.arg2];
                bool cond = (a.tag == VMVal::V_INT && b.tag == VMVal::V_INT) ? (a.iVal < b.iVal) :
                            (a.tag == VMVal::V_DOUBLE && b.tag == VMVal::V_DOUBLE) ? (a.dVal < b.dVal) :
                            (vmAsDouble(a) < vmAsDouble(b));
                ip = cond ? (ip + 1) : (code + instr.cache);
                break;
            }
            case OpCode::LOCAL_LE_LOCAL_JF: {
                const VMVal& a = locals[instr.arg1];
                const VMVal& b = locals[instr.arg2];
                bool cond = (a.tag == VMVal::V_INT && b.tag == VMVal::V_INT) ? (a.iVal <= b.iVal) :
                            (a.tag == VMVal::V_DOUBLE && b.tag == VMVal::V_DOUBLE) ? (a.dVal <= b.dVal) :
                            (vmAsDouble(a) <= vmAsDouble(b));
                ip = cond ? (ip + 1) : (code + instr.cache);
                break;
            }
            case OpCode::LOCAL_GT_LOCAL_JF: {
                const VMVal& a = locals[instr.arg1];
                const VMVal& b = locals[instr.arg2];
                bool cond = (a.tag == VMVal::V_INT && b.tag == VMVal::V_INT) ? (a.iVal > b.iVal) :
                            (a.tag == VMVal::V_DOUBLE && b.tag == VMVal::V_DOUBLE) ? (a.dVal > b.dVal) :
                            (vmAsDouble(a) > vmAsDouble(b));
                ip = cond ? (ip + 1) : (code + instr.cache);
                break;
            }
            case OpCode::LOCAL_GE_LOCAL_JF: {
                const VMVal& a = locals[instr.arg1];
                const VMVal& b = locals[instr.arg2];
                bool cond = (a.tag == VMVal::V_INT && b.tag == VMVal::V_INT) ? (a.iVal >= b.iVal) :
                            (a.tag == VMVal::V_DOUBLE && b.tag == VMVal::V_DOUBLE) ? (a.dVal >= b.dVal) :
                            (vmAsDouble(a) >= vmAsDouble(b));
                ip = cond ? (ip + 1) : (code + instr.cache);
                break;
            }

            // ---- Function calls ----
            case OpCode::CALL_FUNC: {
                if (instr.cache >= 0) {
                    if (canJit) {
                        void* jitPtr = instr.cacheClass;
                        if (!jitPtr) {
                            if (instr.cacheIndex < 0 || ++instr.cacheIndex >= 64) {
                                instr.cacheIndex = 0;
                                const std::string& name = constsData[instr.arg1].sVal;
                                if (TzdBytecodeJIT::getInstance().getHotThreshold() < 1000000) {
                                    jitPtr = TzdBytecodeJIT::getInstance().onFunctionCall(module, name, m_interp);
                                    if (jitPtr) instr.cacheClass = jitPtr;
                                }
                            }
                        }
                        if (jitPtr) {
                            const std::string& name = constsData[instr.arg1].sVal;
                            int argc = instr.arg2;
                            std::vector<TzdValue> callArgs(argc);
                            for (int i = argc - 1; i >= 0; --i) callArgs[i] = vmMoveToTzd(*--sp);
                            syncSpToMember();
                            TzdValue fv = m_interp->getVariable(name, nullptr);
                            TzdValue r = m_interp->callFunction(fv, callArgs);
                            *sp++ = tzdMoveToVM(std::move(r));
                            ++ip;
                            break;
                        }
                    }

                    if (m_frames.size() - initialFrameBase >= 10000) {
                        throw std::runtime_error("Maximum call stack size exceeded in bytecode VM");
                    }

                    size_t targetFuncIdx = (size_t)instr.cache;
                    const BytecodeFunc& calleeFunc = funcsData[targetFuncIdx];
                    int calleeLocals = (calleeFunc.localCount > calleeFunc.paramCount) ? calleeFunc.localCount : calleeFunc.paramCount;
                    size_t newLocalBase = m_localTop;
                    size_t neededSlots = newLocalBase + (size_t)calleeLocals + 1;
                    if (m_vmLocals.size() < neededSlots) {
                        m_vmLocals.resize((std::max)(m_vmLocals.size() * 2, neededSlots + 256));
                        localsBasePtr = m_vmLocals.data();
                    }
                    m_localTop = neededSlots;
                    VMVal* newLocals = localsBasePtr + newLocalBase;

                    int argc = instr.arg2;
                    VMVal* argsStart = sp - argc;
                    int copyCount = (calleeFunc.paramCount < argc) ? calleeFunc.paramCount : argc;
                    if (!calleeFunc.hasDeclaredTypes) {
                        for (int i = 0; i < copyCount; ++i) {
                            newLocals[i] = argsStart[i];
                            argsStart[i].tag = VMVal::V_NONE;
                        }
                    } else {
                        for (int i = 0; i < copyCount; ++i) {
                            if (i < (int)calleeFunc.localDeclaredTypes.size() && !calleeFunc.localDeclaredTypes[i].empty()) {
                                const std::string& expectedType = calleeFunc.localDeclaredTypes[i];
                                TzdValue argVal = vmMoveToTzd(argsStart[i]);
                                TzdValue converted;
                                if (!isTzdValueCompatibleWithType(expectedType, argVal, &converted)) {
                                    std::string paramName = (i < (int)calleeFunc.localNames.size() && !calleeFunc.localNames[i].empty()) ? calleeFunc.localNames[i] : std::to_string(i);
                                    throw std::runtime_error("类型不匹配: 函数参数 '" + paramName + "' 期望类型 " + expectedType + "，但传入了 " + getTzdValueTypeName(argVal) + " 类型的值");
                                }
                                converted.setDeclaredType(expectedType);
                                newLocals[i] = tzdMoveToVM(std::move(converted));
                            } else {
                                newLocals[i] = argsStart[i];
                                argsStart[i].tag = VMVal::V_NONE;
                            }
                        }
                    }
                    // Release any extra args passed beyond paramCount
                    for (int i = copyCount; i < argc; ++i) {
                        if (argsStart[i].tag >= VMVal::V_INSTANCE) vmRelease(argsStart[i]);
                        else argsStart[i].tag = VMVal::V_NONE;
                    }
                    sp = argsStart;

                    size_t newStackBase = (size_t)(sp - stackBasePtr);
                    size_t needStack = newStackBase + (size_t)(calleeFunc.maxStackDepth > 0 ? calleeFunc.maxStackDepth : 256) + 32;
                    if (m_vmStack.size() < needStack) {
                        m_vmStack.resize((std::max)(m_vmStack.size() * 2, needStack));
                        stackBasePtr = m_vmStack.data();
                        sp = stackBasePtr + newStackBase;
                    }

                    m_frames.push_back({
                        currentFuncIdx,
                        code,
                        ip + 1,
                        localBase,
                        stackBase,
                        handlerBase
                    });

                    currentFuncIdx = targetFuncIdx;
                    curFunc = &calleeFunc;
                    curLocalsCount = calleeLocals;
                    code = curFunc->code.data();
                    codeEnd = code + curFunc->code.size();
                    ip = code;
                    localBase = newLocalBase;
                    locals = newLocals;
                    stackBase = newStackBase;
                    handlerBase = m_handlers.size();
                    break;
                }

                if (instr.cache == -3) {
                    auto now = std::chrono::high_resolution_clock::now();
                    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(now.time_since_epoch()).count();
                    sp->tag = VMVal::V_DOUBLE;
                    sp->dVal = (double)ms;
                    ++sp; ++ip; break;
                }
                if (instr.cache == -4) {
                    std::string s = vmToString(sp[-1]);
                    if (sp[-1].tag >= VMVal::V_INSTANCE) vmRelease(sp[-1]);
                    sp[-1].tag = VMVal::V_BOXED;
                    sp[-1].boxed = new BoxedVal(TzdValue(std::move(s)));
                    ++ip; break;
                }

                const std::string& name = constsData[instr.arg1].sVal;
                int argc = instr.arg2;

                if (name == "clock" && argc == 0) {
                    instr.cache = -3;
                    auto now = std::chrono::high_resolution_clock::now();
                    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(now.time_since_epoch()).count();
                    sp->tag = VMVal::V_DOUBLE;
                    sp->dVal = (double)ms;
                    ++sp; ++ip; break;
                }
                if (name == "toString" && argc == 1) {
                    instr.cache = -4;
                    std::string s = vmToString(sp[-1]);
                    if (sp[-1].tag >= VMVal::V_INSTANCE) vmRelease(sp[-1]);
                    sp[-1].tag = VMVal::V_BOXED;
                    sp[-1].boxed = new BoxedVal(TzdValue(std::move(s)));
                    ++ip; break;
                }

                auto it = module.funcIndex.find(name);
                if (it != module.funcIndex.end()) {
                    instr.cache = (int32_t)it->second;
                    continue;
                } else {
                    instr.cache = -2;
                }

                if (m_interp) {
                    std::vector<TzdValue> callArgs(argc);
                    for (int i = argc - 1; i >= 0; --i) callArgs[i] = vmMoveToTzd(*--sp);
                    syncSpToMember();
                    TzdValue fv = m_interp->getVariable(name, nullptr);
                    TzdValue r = callValue(module, fv, callArgs);
                    *sp++ = tzdMoveToVM(std::move(r));
                    ++ip; break;
                } else {
                    throw std::runtime_error("Undefined function: " + name);
                }
            }
            case OpCode::CALL_NATIVE: {
                const std::string& name = constsData[instr.arg1].sVal;
                int argc = instr.arg2;
                std::vector<TzdValue> callArgs(argc);
                for (int i = argc - 1; i >= 0; --i) callArgs[i] = vmMoveToTzd(*--sp);
                syncSpToMember();
                TzdValue fv = m_interp->getVariable(name, nullptr);
                *sp++ = tzdMoveToVM(callValue(module, fv, callArgs));
                ++ip; break;
            }
            case OpCode::CALL_VALUE: {
                int argc = instr.arg1;
                std::vector<TzdValue> callArgs(argc);
                for (int i = argc - 1; i >= 0; --i) callArgs[i] = vmMoveToTzd(*--sp);
                TzdValue callee = vmMoveToTzd(*--sp);
                syncSpToMember();
                *sp++ = tzdMoveToVM(callValue(module, callee, callArgs));
                ++ip; break;
            }
            case OpCode::CALL_METHOD: {
                int argc = instr.arg2;
                VMVal& recvSlot = sp[-1 - argc];
                if (recvSlot.tag == VMVal::V_INSTANCE && recvSlot.inst) {
                    TzdClassDef* cls = recvSlot.inst->definition;
                    size_t targetFuncIdx = (size_t)-1;
                    if (instr.cacheClass == (void*)cls && instr.cacheIndex >= 0) {
                        targetFuncIdx = (size_t)instr.cacheIndex;
                    } else if (cls) {
                        const std::string& mname = constsData[instr.arg1].sVal;
                        auto it = module.funcIndex.find(cls->fullName + "::" + mname);
                        if (it == module.funcIndex.end()) {
                            ClassMethod* m = cls->findMethod(mname);
                            if (m && m->body) {
                                it = module.funcIndex.find(m->name);
                            }
                        }
                        if (it != module.funcIndex.end()) {
                            targetFuncIdx = it->second;
                            instr.cacheClass = (void*)cls;
                            instr.cacheIndex = (int32_t)targetFuncIdx;
                        }
                    }
                    if (targetFuncIdx != (size_t)-1) {
                        const BytecodeFunc& calleeFunc = funcsData[targetFuncIdx];
                        int calleeLocals = (calleeFunc.localCount > calleeFunc.paramCount) ? calleeFunc.localCount : calleeFunc.paramCount;
                        size_t newLocalBase = m_localTop;
                        size_t neededSlots = newLocalBase + (size_t)calleeLocals + 1;
                        if (m_vmLocals.size() < neededSlots) {
                            m_vmLocals.resize((std::max)(m_vmLocals.size() * 2, neededSlots + 256));
                            localsBasePtr = m_vmLocals.data();
                        }
                        m_localTop = neededSlots;
                        VMVal* newLocals = localsBasePtr + newLocalBase;

                        newLocals[0] = recvSlot;
                        recvSlot.tag = VMVal::V_NONE;
                        for (int i = 0; i < argc; ++i) {
                            VMVal& argSlot = sp[-argc + i];
                            int slot = 1 + i;
                            if (slot < calleeFunc.paramCount) {
                                if (calleeFunc.hasDeclaredTypes && slot < (int)calleeFunc.localDeclaredTypes.size() && !calleeFunc.localDeclaredTypes[slot].empty()) {
                                    TzdValue argVal = vmMoveToTzd(argSlot);
                                    const std::string& expectedType = calleeFunc.localDeclaredTypes[slot];
                                    TzdValue converted;
                                    if (!isTzdValueCompatibleWithType(expectedType, argVal, &converted)) {
                                        std::string paramName = (slot < (int)calleeFunc.localNames.size() && !calleeFunc.localNames[slot].empty()) ? calleeFunc.localNames[slot] : std::to_string(i);
                                        throw std::runtime_error("类型不匹配: 方法参数 '" + paramName + "' 期望类型 " + expectedType + "，但传入了 " + getTzdValueTypeName(argVal) + " 类型的值");
                                    }
                                    converted.setDeclaredType(expectedType);
                                    newLocals[slot] = tzdMoveToVM(std::move(converted));
                                } else {
                                    newLocals[slot] = argSlot;
                                }
                            } else {
                                if (argSlot.tag >= VMVal::V_INSTANCE) vmRelease(argSlot);
                            }
                            argSlot.tag = VMVal::V_NONE;
                        }
                        sp -= (1 + argc);

                        size_t newStackBase = (size_t)(sp - stackBasePtr);
                        size_t needStack = newStackBase + (size_t)(calleeFunc.maxStackDepth > 0 ? calleeFunc.maxStackDepth : 256) + 32;
                        if (m_vmStack.size() < needStack) {
                            m_vmStack.resize((std::max)(m_vmStack.size() * 2, needStack));
                            stackBasePtr = m_vmStack.data();
                            sp = stackBasePtr + newStackBase;
                        }

                        m_frames.push_back({
                            currentFuncIdx,
                            code,
                            ip + 1,
                            localBase,
                            stackBase,
                            handlerBase
                        });

                        currentFuncIdx = targetFuncIdx;
                        curFunc = &calleeFunc;
                        curLocalsCount = calleeLocals;
                        code = curFunc->code.data();
                        codeEnd = code + curFunc->code.size();
                        ip = code;
                        localBase = newLocalBase;
                        locals = newLocals;
                        stackBase = newStackBase;
                        handlerBase = m_handlers.size();
                        break;
                    }
                }

                const std::string& mname = constsData[instr.arg1].sVal;
                std::vector<TzdValue> callArgs(argc);
                for (int i = argc - 1; i >= 0; --i) callArgs[i] = vmMoveToTzd(*--sp);
                TzdValue receiver = vmMoveToTzd(*--sp);

                TzdSelector msel = tzdInternSelector(mname);
                if (receiver.type == TzdValue::INSTANCE && receiver.instanceVal) {
                    TzdClassDef* cls = receiver.instanceVal->definition;
                    ClassMethod* m = cls ? cls->findMethod(mname, (size_t)argc) : nullptr;
                    if (m && m->body) {
                        TzdValue bound(m->name, m->params, m->body);
                        bound.ensureExtra().paramTypes = m->paramTypes;
                        bound.ensureExtra().jittedPtr = m->jittedPtr;
                        bound.setInstance(receiver.instanceVal);
                        syncSpToMember();
                        *sp++ = tzdMoveToVM(callValue(module, bound, callArgs));
                        ++ip; break;
                    }
                } else if (receiver.type == TzdValue::CLASS_DEF && receiver.classDefVal) {
                    const TzdMemberSlot* slot = receiver.classDefVal->tzdDispatch.find(msel);
                    ClassMethod* sm = (slot && slot->method && (slot->method->isVararg || (int)slot->method->params.size() == argc))
                        ? slot->method
                        : receiver.classDefVal->findMethod(mname, (size_t)argc);
                    if (sm) {
                        if (receiver.classDefVal && sm->body && canJit) {
                            std::string fullMName = receiver.classDefVal->fullName + "_" + mname;
                            if (!sm->jittedPtr) {
                                void* jitPtr = TzdBytecodeJIT::getInstance().onFunctionCall(module, fullMName, m_interp);
                                if (jitPtr) sm->jittedPtr = reinterpret_cast<void(*)(void*,void*)>(jitPtr);
                            }
                        }
                        TzdValue bound;
                        if (sm->templateVal) {
                            bound = *(sm->templateVal);
                        } else {
                            bound = TzdValue(sm->name, sm->params, sm->body);
                            bound.ensureExtra().paramTypes = sm->paramTypes;
                        }
                        bound.ensureExtra().jittedPtr = sm->jittedPtr;
                        syncSpToMember();
                        *sp++ = tzdMoveToVM(callValue(module, bound, callArgs));
                        ++ip; break;
                    }
                } else if (receiver.type == TzdValue::MAP) {
                    auto it = receiver.mapVal.find(mname);
                    if (it != receiver.mapVal.end()) {
                        syncSpToMember();
                        *sp++ = tzdMoveToVM(callValue(module, it->second, callArgs));
                        ++ip; break;
                    }
                }
                syncSpToMember();
                *sp++ = tzdMoveToVM(callValue(module, TzdValue(), callArgs));
                ++ip; break;
            }

            // ---- Returns ----
            case OpCode::RET_LOCAL: {
                VMVal retVal = locals[instr.arg1];
                if (retVal.tag >= VMVal::V_INSTANCE) {
                    if (retVal.tag == VMVal::V_INSTANCE) { if (retVal.inst) retVal.inst->retain(); }
                    else if (retVal.boxed) ++retVal.boxed->refCount;
                }
                for (int i = 0; i < curLocalsCount; ++i) {
                    if (locals[i].tag >= VMVal::V_INSTANCE) vmRelease(locals[i]);
                    else locals[i].tag = VMVal::V_NONE;
                }
                m_localTop = localBase;
                if (m_handlers.size() > handlerBase) m_handlers.resize(handlerBase);

                // Release any leftover stack items in this frame
                VMVal* frameStack = stackBasePtr + stackBase;
                while (sp > frameStack) {
                    --sp;
                    if (sp->tag >= VMVal::V_INSTANCE) vmRelease(*sp);
                    else sp->tag = VMVal::V_NONE;
                }

                if (m_frames.size() > initialFrameBase) {
                    const CallFrame& prev = m_frames.back();
                    currentFuncIdx = prev.funcIndex;
                    curFunc = &funcsData[currentFuncIdx];
                    curLocalsCount = (curFunc->localCount > curFunc->paramCount) ? curFunc->localCount : curFunc->paramCount;
                    code = prev.code;
                    codeEnd = code + curFunc->code.size();
                    ip = prev.ip;
                    localBase = prev.localBase;
                    locals = localsBasePtr + localBase;
                    stackBase = prev.stackBase;
                    handlerBase = prev.handlerBase;
                    m_frames.pop_back();

                    *sp++ = retVal;
                    break;
                } else {
                    result = vmMoveToTzd(retVal);
                    goto funcExit;
                }
            }
            case OpCode::RET: {
                auto checkRetVal = [&](TzdValue& rv) {
                    const std::string& rt = curFunc->returnType;
                    if (rt.empty() || rt == "void" || rt == "var" || rt == "auto" || rt == "any" || rt == "object")
                        return;
                    TzdValue converted;
                    if (!isTzdValueCompatibleWithType(rt, rv, &converted)) {
                        throw std::runtime_error("函数 '" + curFunc->name + "' 返回值类型不匹配: 期望 " + rt +
                                                 "，实际为 " + getTzdValueTypeName(rv));
                    }
                    rv = std::move(converted);
                };
                if (m_frames.size() > initialFrameBase) {
                    VMVal* frameStack = stackBasePtr + stackBase;
                    bool hasRet = (sp > frameStack);
                    VMVal retVal;
                    if (hasRet) {
                        retVal = *--sp;
                        sp->tag = VMVal::V_NONE;
                        if (!curFunc->returnType.empty()) {
                            TzdValue rv = vmMoveToTzd(retVal);
                            checkRetVal(rv);
                            retVal = tzdMoveToVM(std::move(rv));
                        }
                        while (sp > frameStack) {
                            --sp;
                            if (sp->tag >= VMVal::V_INSTANCE) vmRelease(*sp);
                            else sp->tag = VMVal::V_NONE;
                        }
                    } else if (!curFunc->returnType.empty()) {
                        TzdValue rv;
                        checkRetVal(rv);
                    }

                    for (int i = 0; i < curLocalsCount; ++i) {
                        if (locals[i].tag >= VMVal::V_INSTANCE) vmRelease(locals[i]);
                        else locals[i].tag = VMVal::V_NONE;
                    }
                    m_localTop = localBase;
                    if (m_handlers.size() > handlerBase) m_handlers.resize(handlerBase);

                    const CallFrame& prev = m_frames.back();
                    currentFuncIdx = prev.funcIndex;
                    curFunc = &funcsData[currentFuncIdx];
                    curLocalsCount = (curFunc->localCount > curFunc->paramCount) ? curFunc->localCount : curFunc->paramCount;
                    code = prev.code;
                    codeEnd = code + curFunc->code.size();
                    ip = prev.ip;
                    localBase = prev.localBase;
                    locals = localsBasePtr + localBase;
                    stackBase = prev.stackBase;
                    handlerBase = prev.handlerBase;
                    m_frames.pop_back();

                    *sp++ = retVal;
                    break;
                } else {
                    if (sp > stackBasePtr + stackBase) {
                        result = vmMoveToTzd(*--sp);
                    } else {
                        result = TzdValue();
                    }
                    checkRetVal(result);
                    goto funcExit;
                }
            }
            case OpCode::RET_VOID: {
                if (!curFunc->returnType.empty() && curFunc->returnType != "void" &&
                    curFunc->returnType != "var" && curFunc->returnType != "auto" &&
                    curFunc->returnType != "any" && curFunc->returnType != "object") {
                    TzdValue rv;
                    TzdValue converted;
                    if (!isTzdValueCompatibleWithType(curFunc->returnType, rv, &converted)) {
                        throw std::runtime_error("函数 '" + curFunc->name + "' 返回值类型不匹配: 期望 " +
                                                 curFunc->returnType + "，实际为 " + getTzdValueTypeName(rv));
                    }
                }
                for (int i = 0; i < curLocalsCount; ++i) {
                    if (locals[i].tag >= VMVal::V_INSTANCE) vmRelease(locals[i]);
                    else locals[i].tag = VMVal::V_NONE;
                }
                m_localTop = localBase;
                if (m_handlers.size() > handlerBase) m_handlers.resize(handlerBase);

                VMVal* frameStack = stackBasePtr + stackBase;
                while (sp > frameStack) {
                    --sp;
                    if (sp->tag >= VMVal::V_INSTANCE) vmRelease(*sp);
                    else sp->tag = VMVal::V_NONE;
                }

                if (m_frames.size() > initialFrameBase) {
                    const CallFrame& prev = m_frames.back();
                    currentFuncIdx = prev.funcIndex;
                    curFunc = &funcsData[currentFuncIdx];
                    curLocalsCount = (curFunc->localCount > curFunc->paramCount) ? curFunc->localCount : curFunc->paramCount;
                    code = prev.code;
                    codeEnd = code + curFunc->code.size();
                    ip = prev.ip;
                    localBase = prev.localBase;
                    locals = localsBasePtr + localBase;
                    stackBase = prev.stackBase;
                    handlerBase = prev.handlerBase;
                    m_frames.pop_back();

                    sp->tag = VMVal::V_NONE;
                    sp->iVal = 0;
                    ++sp;
                    break;
                } else {
                    result = TzdValue();
                    goto funcExit;
                }
            }

            // ---- Stack ops ----
            case OpCode::POP: {
                if (sp > stackBasePtr + stackBase) {
                    --sp;
                    if (sp->tag >= VMVal::V_INSTANCE) vmRelease(*sp);
                    else sp->tag = VMVal::V_NONE;
                }
                ++ip; break;
            }
            case OpCode::DUP: {
                if (sp > stackBasePtr + stackBase) {
                    vmPushCopy(sp, *(sp - 1));
                    ++sp;
                }
                ++ip; break;
            }

            // ---- Other ----
            case OpCode::PRINT: {
                int argc = instr.arg1;
                std::vector<VMVal> parts(argc);
                for (int i = argc - 1; i >= 0; --i) parts[i] = *--sp;
                for (int i = 0; i < argc; ++i) {
                    std::cout << vmToString(parts[i]);
                    if (parts[i].tag >= VMVal::V_INSTANCE) vmRelease(parts[i]);
                    if (i < argc - 1) std::cout << " ";
                }
                std::cout << std::endl;
                sp->tag = VMVal::V_NONE; sp->iVal = 0; ++sp;
                ++ip; break;
            }
            case OpCode::THROW: {
                TzdValue v = vmMoveToTzd(*--sp);
                std::vector<std::string> trace;
                if (m_interp) trace = m_interp->m_callStackFrames;
                for (size_t fi = initialFrameBase; fi < m_frames.size(); ++fi) {
                    if (m_frames[fi].funcIndex < module.functions.size()) {
                        trace.push_back(funcsData[m_frames[fi].funcIndex].name + " (Bytecode)");
                    }
                }
                if (currentFuncIdx < module.functions.size()) {
                    trace.push_back(funcsData[currentFuncIdx].name + " (Bytecode)");
                }
                trace.push_back("<throw>");
                throw TzdThrowException(std::move(v), trace);
            }
            case OpCode::SCOPE_PUSH: case OpCode::SCOPE_POP: {
                ++ip; break;
            }

            // ---- OOP / Container ----
            case OpCode::LOAD_LOCAL_MEMBER: {
                const VMVal& objSlot = locals[instr.arg1];
                if (objSlot.tag == VMVal::V_INSTANCE && objSlot.inst) {
                    TzdInstance* inst = objSlot.inst;
                    TzdClassDef* cls = inst->definition;
                    if (instr.cacheClass == (void*)cls && instr.cacheIndex >= 0) {
                        const TzdValue& val = inst->fieldValues[instr.cacheIndex];
                        if (val.type == TzdValue::DOUBLE) {
                            sp->tag = VMVal::V_DOUBLE;
                            sp->dVal = val.dVal;
                            ++sp;
                        } else if (val.type == TzdValue::INT || val.type == TzdValue::LONG) {
                            sp->tag = VMVal::V_INT;
                            sp->iVal = val.lVal;
                            ++sp;
                        } else {
                            *sp++ = tzdToVM(val);
                        }
                        ++ip; break;
                    }
                    const std::string& name = constsData[instr.arg2].sVal;
                    int fieldIdx = cls->getFieldIndex(name);
                    if (fieldIdx >= 0) {
                        instr.cacheClass = (void*)cls;
                        instr.cacheIndex = fieldIdx;
                        *sp++ = tzdToVM(inst->fieldValues[fieldIdx]);
                    } else {
                        TzdSelector sel = tzdInternSelector(name);
                        *sp++ = tzdMoveToVM(inst->getMember(sel, name));
                    }
                } else {
                    const std::string& name = constsData[instr.arg2].sVal;
                    TzdValue obj = vmToTzd(objSlot);
                    *sp++ = tzdMoveToVM(getMember(obj, name));
                }
                ++ip; break;
            }
            case OpCode::STORE_LOCAL_MEMBER_LOCAL: {
                const VMVal& objSlot = locals[instr.arg1];
                const VMVal& valSlot = locals[instr.arg2];
                if (objSlot.tag == VMVal::V_INSTANCE && objSlot.inst) {
                    TzdInstance* inst = objSlot.inst;
                    TzdClassDef* cls = inst->definition;
                    if (instr.cacheClass == (void*)cls && instr.cacheIndex >= 0 &&
                        (valSlot.tag == VMVal::V_DOUBLE || valSlot.tag == VMVal::V_INT || valSlot.tag == VMVal::V_BOOL)) {
                        TzdValue& dst = inst->fieldValues[instr.cacheIndex];
                        if (dst.type == TzdValue::DOUBLE || dst.type == TzdValue::FLOAT) {
                            dst.type = TzdValue::DOUBLE;
                            dst.dVal = (valSlot.tag == VMVal::V_DOUBLE) ? valSlot.dVal : (valSlot.tag == VMVal::V_INT ? (double)valSlot.iVal : (valSlot.bVal ? 1.0 : 0.0));
                        } else if (dst.type == TzdValue::INT || dst.type == TzdValue::LONG) {
                            dst.type = TzdValue::LONG;
                            dst.lVal = (valSlot.tag == VMVal::V_INT) ? valSlot.iVal : (valSlot.tag == VMVal::V_DOUBLE ? (int64_t)valSlot.dVal : (valSlot.bVal ? 1LL : 0LL));
                        } else if (dst.type == TzdValue::NONE || dst.type == TzdValue::BOOL) {
                            if (valSlot.tag == VMVal::V_DOUBLE) { dst.type = TzdValue::DOUBLE; dst.dVal = valSlot.dVal; }
                            else if (valSlot.tag == VMVal::V_INT) { dst.type = TzdValue::LONG; dst.lVal = valSlot.iVal; }
                            else { dst.type = TzdValue::BOOL; dst.bVal = valSlot.bVal; }
                        } else {
                            TzdValue val = vmToTzd(valSlot);
                            inst->setMemberByIndex(instr.cacheIndex, val);
                        }
                        ++ip; break;
                    }
                    const std::string& name = constsData[instr.cache].sVal;
                    TzdValue val = vmToTzd(valSlot);
                    int fieldIdx = cls->getFieldIndex(name);
                    if (fieldIdx >= 0) {
                        instr.cacheClass = (void*)cls;
                        instr.cacheIndex = fieldIdx;
                        inst->setMemberByIndex(fieldIdx, val);
                    } else {
                        TzdSelector sel = tzdInternSelector(name);
                        inst->setMember(sel, name, val);
                    }
                } else {
                    const std::string& name = constsData[instr.cache].sVal;
                    TzdValue val = vmToTzd(valSlot);
                    TzdValue obj = vmToTzd(objSlot);
                    setMember(obj, name, val);
                }
                ++ip; break;
            }
            case OpCode::LOAD_MEMBER: {
                VMVal& objSlot = sp[-1];
                if (objSlot.tag == VMVal::V_INSTANCE && objSlot.inst) {
                    TzdInstance* inst = objSlot.inst;
                    TzdClassDef* cls = inst->definition;
                    if (instr.cacheClass == (void*)cls && instr.cacheIndex >= 0) {
                        const TzdValue& val = inst->fieldValues[instr.cacheIndex];
                        if (val.type == TzdValue::DOUBLE) {
                            inst->release();
                            objSlot.tag = VMVal::V_DOUBLE;
                            objSlot.dVal = val.dVal;
                            ++ip; break;
                        }
                        if (val.type == TzdValue::INT || val.type == TzdValue::LONG) {
                            inst->release();
                            objSlot.tag = VMVal::V_INT;
                            objSlot.iVal = val.lVal;
                            ++ip; break;
                        }
                        VMVal res = tzdToVM(val);
                        inst->release();
                        objSlot = res;
                        ++ip; break;
                    }
                    const std::string& name = constsData[instr.arg1].sVal;
                    int fieldIdx = cls->getFieldIndex(name);
                    if (fieldIdx >= 0) {
                        instr.cacheClass = (void*)cls;
                        instr.cacheIndex = fieldIdx;
                        const TzdValue& val = inst->fieldValues[fieldIdx];
                        VMVal res = tzdToVM(val);
                        inst->release();
                        objSlot = res;
                    } else {
                        TzdSelector sel = tzdInternSelector(name);
                        VMVal res = tzdMoveToVM(inst->getMember(sel, name));
                        inst->release();
                        objSlot = res;
                    }
                } else {
                    const std::string& name = constsData[instr.arg1].sVal;
                    TzdValue obj = vmMoveToTzd(*--sp);
                    *sp++ = tzdMoveToVM(getMember(obj, name));
                }
                ++ip; break;
            }
            case OpCode::STORE_MEMBER: {
                VMVal& objSlot = sp[-2];
                VMVal& valSlot = sp[-1];
                if (objSlot.tag == VMVal::V_INSTANCE && objSlot.inst) {
                    TzdInstance* inst = objSlot.inst;
                    TzdClassDef* cls = inst->definition;
                    if (instr.cacheClass == (void*)cls && instr.cacheIndex >= 0 &&
                        (valSlot.tag == VMVal::V_DOUBLE || valSlot.tag == VMVal::V_INT || valSlot.tag == VMVal::V_BOOL)) {
                        int idx = instr.cacheIndex;
                        TzdValue& dst = inst->fieldValues[idx];
                        if (dst.type == TzdValue::DOUBLE || dst.type == TzdValue::FLOAT) {
                            dst.type = TzdValue::DOUBLE;
                            dst.dVal = (valSlot.tag == VMVal::V_DOUBLE) ? valSlot.dVal : (valSlot.tag == VMVal::V_INT ? (double)valSlot.iVal : (valSlot.bVal ? 1.0 : 0.0));
                        } else if (dst.type == TzdValue::INT || dst.type == TzdValue::LONG) {
                            dst.type = TzdValue::LONG;
                            dst.lVal = (valSlot.tag == VMVal::V_INT) ? valSlot.iVal : (valSlot.tag == VMVal::V_DOUBLE ? (int64_t)valSlot.dVal : (valSlot.bVal ? 1LL : 0LL));
                        } else if (dst.type == TzdValue::NONE || dst.type == TzdValue::BOOL) {
                            if (valSlot.tag == VMVal::V_DOUBLE) { dst.type = TzdValue::DOUBLE; dst.dVal = valSlot.dVal; }
                            else if (valSlot.tag == VMVal::V_INT) { dst.type = TzdValue::LONG; dst.lVal = valSlot.iVal; }
                            else { dst.type = TzdValue::BOOL; dst.bVal = valSlot.bVal; }
                        } else {
                            TzdValue val = vmMoveToTzd(valSlot);
                            inst->setMemberByIndex(idx, val);
                            valSlot = tzdMoveToVM(std::move(val));
                        }
                        inst->release();
                        objSlot = valSlot;
                        valSlot.tag = VMVal::V_NONE;
                        --sp;
                        ++ip; break;
                    }
                }
                const std::string& name = constsData[instr.arg1].sVal;
                TzdValue val = vmMoveToTzd(*--sp);
                TzdValue obj = vmMoveToTzd(*--sp);
                if (obj.type == TzdValue::INSTANCE && obj.instanceVal) {
                    TzdClassDef* cls = obj.instanceVal->definition;
                    if (instr.cacheClass == (void*)cls && instr.cacheIndex >= 0) {
                        obj.instanceVal->setMemberByIndex(instr.cacheIndex, val);
                        *sp++ = tzdMoveToVM(std::move(val));
                        ++ip; break;
                    }
                    int fieldIdx = cls->getFieldIndex(name);
                    if (fieldIdx >= 0) {
                        instr.cacheClass = (void*)cls;
                        instr.cacheIndex = fieldIdx;
                        obj.instanceVal->setMemberByIndex(fieldIdx, val);
                    } else {
                        TzdSelector sel = tzdInternSelector(name);
                        obj.instanceVal->setMember(sel, name, val);
                    }
                } else {
                    setMember(obj, name, val);
                }
                *sp++ = tzdMoveToVM(std::move(val));
                ++ip; break;
            }
            case OpCode::LOAD_INDEX: {
                TzdValue idx = vmMoveToTzd(*--sp);
                TzdValue container = vmMoveToTzd(*--sp);
                long long i = (idx.type == TzdValue::DOUBLE || idx.type == TzdValue::FLOAT)
                                  ? ((idx.dVal >= 9223372036854775808.0) ? LLONG_MAX : (idx.dVal <= -9223372036854775808.0 ? LLONG_MIN : (long long)idx.dVal))
                                  : idx.lVal;
                if (container.type == TzdValue::ARRAY) {
                    if (container.isNativeDoubleArr) {
                        if (i < 0 || (size_t)i >= container.nativeArr.size())
                            throw std::runtime_error("Array index out of bounds: " + std::to_string(i));
                        sp->tag = VMVal::V_DOUBLE;
                        sp->dVal = container.nativeArr[(size_t)i];
                        ++sp;
                    } else {
                        if (i < 0 || (size_t)i >= container.arrVal.size())
                            throw std::runtime_error("Array index out of bounds: " + std::to_string(i));
                        *sp++ = tzdToVM(container.arrVal[(size_t)i]);
                    }
                } else if (container.type == TzdValue::STRING) {
                    if (i < 0 || i >= (int)container.sVal.size())
                        throw std::runtime_error("String index out of bounds: " + std::to_string(i));
                    *sp++ = tzdMoveToVM(TzdValue(std::string(1, container.sVal[i])));
                } else if (container.type == TzdValue::MAP) {
                    std::string key = (idx.type == TzdValue::STRING) ? idx.sVal : TzdInterpreter::getAsString(std::any(idx));
                    auto it = container.mapVal.find(key);
                    *sp++ = tzdToVM(it != container.mapVal.end() ? it->second : TzdValue());
                } else {
                    throw std::runtime_error("Type does not support indexing");
                }
                ++ip; break;
            }
            case OpCode::STORE_INDEX: {
                TzdValue val = vmMoveToTzd(*--sp);
                TzdValue idx = vmMoveToTzd(*--sp);
                TzdValue container = vmMoveToTzd(*--sp);
                int i = (idx.type == TzdValue::DOUBLE) ? (int)idx.dVal : (int)idx.lVal;
                if (container.type == TzdValue::ARRAY) {
                    if (container.isNativeDoubleArr) {
                        if (i < 0) i = (int)container.nativeArr.size();
                        if (i >= (int)container.nativeArr.size())
                            container.nativeArr.resize(i + 1);
                        container.nativeArr[i] = bcAsDouble(val);
                        container.syncFastBuf();
                    } else {
                        if (i < 0) i = (int)container.arrVal.size();
                        if (i >= (int)container.arrVal.size())
                            container.arrVal.resize(i + 1);
                        container.arrVal[i] = val;
                    }
                } else if (container.type == TzdValue::MAP) {
                    std::string key = (idx.type == TzdValue::STRING) ? idx.sVal : TzdInterpreter::getAsString(std::any(idx));
                    container.mapVal[key] = val;
                }
                *sp++ = tzdMoveToVM(std::move(val));
                *sp++ = tzdMoveToVM(std::move(container));
                ++ip; break;
            }
            case OpCode::NEW_OBJECT: {
                int argc = instr.arg2;
                TzdClassDef* cls = static_cast<TzdClassDef*>(instr.cacheClass);
                if (!cls) {
                    const std::string& className = constsData[instr.arg1].sVal;
                    cls = TzdOopManager::getClass(className);
                    if (!cls) throw std::runtime_error("Cannot find class definition: " + className);
                    instr.cacheClass = cls;

                    // Cache whether class hierarchy has any field initExpr (cacheIndex: 0 = none, 1 = hasInit)
                    bool anyInit = false;
                    for (TzdClassDef* cur = cls; cur != nullptr; ) {
                        for (auto const& [fn, field] : cur->fields) {
                            if (!field.isStatic && field.initExpr) { anyInit = true; break; }
                        }
                        if (anyInit || cur->parentName.empty()) break;
                        cur = TzdOopManager::getClass(cur->parentName);
                    }
                    instr.cacheIndex = anyInit ? 1 : 0;

                    // Cache bytecode constructor if available and no initExpr
                    if (!anyInit) {
                        auto cit = module.funcIndex.find(cls->fullName + "::ctor_" + std::to_string(argc));
                        if (cit != module.funcIndex.end()) {
                            instr.cache = (int32_t)cit->second;
                        } else {
                            instr.cache = -2;
                        }
                    } else {
                        instr.cache = -2;
                    }
                }

                // Fast path: direct Bytecode VM constructor dispatch (zero map/vector allocation)
                if (instr.cache >= 0) {
                    TzdInstance* inst = new TzdInstance(cls);
                    inst->retain();
                    const BytecodeFunc& ctorFunc = funcsData[(size_t)instr.cache];
                    int calleeLocals = (ctorFunc.localCount > ctorFunc.paramCount) ? ctorFunc.localCount : ctorFunc.paramCount;
                    size_t newLocalBase = m_localTop;
                    size_t neededSlots = newLocalBase + (size_t)calleeLocals + 1;
                    if (m_vmLocals.size() < neededSlots) {
                        m_vmLocals.resize((std::max)(m_vmLocals.size() * 2, neededSlots + 256));
                        localsBasePtr = m_vmLocals.data();
                    }
                    m_localTop = neededSlots;
                    VMVal* newLocals = localsBasePtr + newLocalBase;

                    newLocals[0].tag = VMVal::V_INSTANCE;
                    newLocals[0].inst = inst;
                    for (int i = 0; i < argc; ++i) {
                        VMVal& argSlot = sp[-argc + i];
                        int slot = 1 + i;
                        if (slot < ctorFunc.paramCount) {
                            newLocals[slot] = argSlot;
                        } else {
                            if (argSlot.tag >= VMVal::V_INSTANCE) vmRelease(argSlot);
                        }
                        argSlot.tag = VMVal::V_NONE;
                    }
                    sp -= argc;

                    size_t newStackBase = (size_t)(sp - stackBasePtr);
                    size_t needStack = newStackBase + (size_t)(ctorFunc.maxStackDepth > 0 ? ctorFunc.maxStackDepth : 256) + 32;
                    if (m_vmStack.size() < needStack) {
                        m_vmStack.resize((std::max)(m_vmStack.size() * 2, needStack));
                        stackBasePtr = m_vmStack.data();
                        sp = stackBasePtr + newStackBase;
                    }

                    m_frames.push_back({
                        currentFuncIdx,
                        code,
                        ip + 1,
                        localBase,
                        stackBase,
                        handlerBase
                    });

                    currentFuncIdx = (size_t)instr.cache;
                    curFunc = &ctorFunc;
                    curLocalsCount = calleeLocals;
                    code = curFunc->code.data();
                    codeEnd = code + curFunc->code.size();
                    ip = code;
                    localBase = newLocalBase;
                    locals = newLocals;
                    stackBase = newStackBase;
                    handlerBase = m_handlers.size();
                    break;
                }

                std::vector<TzdValue> ctorArgs(argc);
                for (int i = argc - 1; i >= 0; --i) ctorArgs[i] = vmMoveToTzd(*--sp);

                TzdInstance* inst = new TzdInstance(cls);
                TzdValue instVal(inst);

                if (m_interp && instr.cacheIndex != 0) {
                    std::vector<TzdClassDef*> hierarchy;
                    for (TzdClassDef* cur = cls; cur != nullptr; ) {
                        hierarchy.insert(hierarchy.begin(), cur);
                        if (cur->parentName.empty()) break;
                        cur = TzdOopManager::getClass(cur->parentName);
                    }
                    for (auto* currentCls : hierarchy) {
                        for (auto const& [name, field] : currentCls->fields) {
                            if (!field.isStatic && field.initExpr) {
                                try {
                                    TzdValue initVal = std::any_cast<TzdValue>(m_interp->visit(field.initExpr));
                                    inst->setMember(name, initVal);
                                } catch (...) {}
                            }
                        }
                    }
                }

                ClassConstructor* ctor = cls->findConstructor(argc);
                if (!ctor && argc == 0 && !cls->constructors.empty())
                    ctor = cls->findConstructor(0);

                if (ctor) {
                    if (ctor->body && canJit && !ctor->jittedPtr) {
                        std::string ctorJitName = cls->fullName + "_" + cls->simpleName;
                        void* jitPtr = TzdBytecodeJIT::getInstance().onFunctionCall(module, ctorJitName, m_interp);
                        if (jitPtr) ctor->jittedPtr = reinterpret_cast<void(*)(void*,void*)>(jitPtr);
                    }
                    std::unordered_map<std::string, TzdValue> ctorScope;
                    ctorScope["this"] = instVal;
                    m_interp->scopes.push_back(std::move(ctorScope));
                    try {
                        TzdValue ctorFunc(cls->simpleName, ctor->params, ctor->body);
                        ctorFunc.ensureExtra().jittedPtr = ctor->jittedPtr;
                        ctorFunc.setInstance(inst);
                        syncSpToMember();
                        m_interp->callFunction(ctorFunc, ctorArgs);
                    } catch (...) {
                        m_interp->scopes.pop_back();
                        throw;
                    }
                    m_interp->scopes.pop_back();
                }
                *sp++ = tzdMoveToVM(std::move(instVal));
                ++ip; break;
            }
            case OpCode::MAKE_ARRAY: {
                int count = instr.arg1;
                std::vector<TzdValue> elems(count);
                for (int i = count - 1; i >= 0; --i) elems[i] = vmMoveToTzd(*--sp);
                *sp++ = tzdMoveToVM(TzdValue(elems));
                ++ip; break;
            }
            case OpCode::MAKE_MAP: {
                int count = instr.arg1;
                std::vector<std::pair<std::string, TzdValue>> entries(count);
                for (int i = count - 1; i >= 0; --i) {
                    TzdValue val = vmMoveToTzd(*--sp);
                    TzdValue key = vmMoveToTzd(*--sp);
                    std::string kstr = (key.type == TzdValue::STRING) ? key.sVal : TzdInterpreter::getAsString(std::any(key));
                    entries[i] = {std::move(kstr), std::move(val)};
                }
                std::unordered_map<std::string, TzdValue> m;
                for (auto& kv : entries) {
                    m[std::move(kv.first)] = std::move(kv.second);
                }
                *sp++ = tzdMoveToVM(TzdValue(m));
                ++ip; break;
            }
            case OpCode::TRY: {
                m_handlers.push_back({currentFuncIdx, (size_t)instr.arg1, (size_t)(sp - stackBasePtr), localBase, ""});
                ++ip; break;
            }
            case OpCode::TRY_END: {
                if (!m_handlers.empty()) m_handlers.pop_back();
                ++ip; break;
            }
            case OpCode::GPU_LAUNCH: {
                const std::string& funcName = constsData[instr.arg1].sVal;
                int argc = instr.arg2;
                int64_t block = vmAsInt64(*--sp);
                if (sp->tag >= VMVal::V_INSTANCE) vmRelease(*sp); else sp->tag = VMVal::V_NONE;
                int64_t grid = vmAsInt64(*--sp);
                if (sp->tag >= VMVal::V_INSTANCE) vmRelease(*sp); else sp->tag = VMVal::V_NONE;
                std::vector<TzdValue> args(argc);
                for (int i = argc - 1; i >= 0; --i) {
                    args[i] = vmMoveToTzd(*--sp);
                }
                syncSpToMember();
                TzdValue r = tzd_gpu::TzdGpuJitManager::getInstance().launch(funcName, args, grid, block, true);
                *sp++ = tzdMoveToVM(std::move(r));
                ++ip; break;
            }
            case OpCode::HALT: {
                goto funcExit;
            }
            default:
                ++ip; break;
        }
    } // end while (ip < codeEnd)

    // Reached end of function without explicit RET/RET_VOID
    if (m_frames.size() > initialFrameBase) {
        for (int i = 0; i < curLocalsCount; ++i) {
            if (locals[i].tag >= VMVal::V_INSTANCE) vmRelease(locals[i]);
            else locals[i].tag = VMVal::V_NONE;
        }
        m_localTop = localBase;
        VMVal* frameStack = stackBasePtr + stackBase;
        while (sp > frameStack) {
            --sp;
            if (sp->tag >= VMVal::V_INSTANCE) vmRelease(*sp);
            else sp->tag = VMVal::V_NONE;
        }
        if (m_handlers.size() > handlerBase) m_handlers.resize(handlerBase);
        const CallFrame& prev = m_frames.back();
        currentFuncIdx = prev.funcIndex;
        curFunc = &funcsData[currentFuncIdx];
        curLocalsCount = (curFunc->localCount > curFunc->paramCount) ? curFunc->localCount : curFunc->paramCount;
        code = prev.code;
        codeEnd = code + curFunc->code.size();
        ip = prev.ip;
        localBase = prev.localBase;
        locals = localsBasePtr + localBase;
        stackBase = prev.stackBase;
        handlerBase = prev.handlerBase;
        m_frames.pop_back();

        sp->tag = VMVal::V_NONE; sp->iVal = 0; ++sp;
        continue;
    }
    break; // normal exit
    } // end try
    catch (const TzdThrowException& ex) {
        bool handled = false;
        while (m_handlers.size() > initialHandlerBase) {
            CatchFrame cf = m_handlers.back();
            m_handlers.pop_back();
            if (cf.funcIndex == currentFuncIdx && cf.localBase == localBase) {
                VMVal* targetSp = stackBasePtr + cf.stackBase;
                while (sp > targetSp) {
                    --sp;
                    if (sp->tag >= VMVal::V_INSTANCE) vmRelease(*sp);
                    else sp->tag = VMVal::V_NONE;
                }
                *sp++ = tzdToVM(ex.value);
                ip = code + cf.catchIp;
                handled = true;
                break;
            } else {
                bool foundInStack = false;
                for (size_t fi = m_frames.size(); fi > initialFrameBase; --fi) {
                    if (m_frames[fi - 1].funcIndex == cf.funcIndex && m_frames[fi - 1].localBase == cf.localBase) {
                        foundInStack = true;
                        break;
                    }
                }
                if (foundInStack) {
                    while (m_frames.size() > initialFrameBase && (currentFuncIdx != cf.funcIndex || localBase != cf.localBase)) {
                        for (int i = 0; i < curLocalsCount; ++i) {
                            if (locals[i].tag >= VMVal::V_INSTANCE) vmRelease(locals[i]);
                            else locals[i].tag = VMVal::V_NONE;
                        }
                        m_localTop = localBase;
                        const CallFrame& prev = m_frames.back();
                        currentFuncIdx = prev.funcIndex;
                        curFunc = &funcsData[currentFuncIdx];
                        curLocalsCount = (curFunc->localCount > curFunc->paramCount) ? curFunc->localCount : curFunc->paramCount;
                        code = prev.code;
                        codeEnd = code + curFunc->code.size();
                        localBase = prev.localBase;
                        locals = localsBasePtr + localBase;
                        stackBase = prev.stackBase;
                        handlerBase = prev.handlerBase;
                        m_frames.pop_back();
                    }
                    VMVal* targetSp = stackBasePtr + cf.stackBase;
                    while (sp > targetSp) {
                        --sp;
                        if (sp->tag >= VMVal::V_INSTANCE) vmRelease(*sp);
                        else sp->tag = VMVal::V_NONE;
                    }
                    *sp++ = tzdToVM(ex.value);
                    ip = code + cf.catchIp;
                    handled = true;
                    break;
                }
            }
        }
        if (!handled) {
            m_frames.resize(initialFrameBase);
            for (size_t i = initialLocalBase; i < m_localTop; ++i) {
                if (localsBasePtr[i].tag >= VMVal::V_INSTANCE) vmRelease(localsBasePtr[i]);
                else localsBasePtr[i].tag = VMVal::V_NONE;
            }
            m_localTop = initialLocalBase;
            VMVal* initSp = stackBasePtr + initialStackBase;
            while (sp > initSp) {
                --sp;
                if (sp->tag >= VMVal::V_INSTANCE) vmRelease(*sp);
                else sp->tag = VMVal::V_NONE;
            }
            m_sp = initialStackBase;
            m_handlers.resize(initialHandlerBase);
            throw;
        }
        continue;
    }
    catch (const std::exception& ex) {
        std::vector<std::string> trace;
        if (m_interp) trace = m_interp->m_callStackFrames;
        for (size_t fi = initialFrameBase; fi < m_frames.size(); ++fi) {
            if (m_frames[fi].funcIndex < module.functions.size()) {
                trace.push_back(funcsData[m_frames[fi].funcIndex].name + " (Bytecode)");
            }
        }
        if (currentFuncIdx < module.functions.size()) {
            trace.push_back(funcsData[currentFuncIdx].name + " (Bytecode)");
        }
        m_frames.resize(initialFrameBase);
        for (size_t i = initialLocalBase; i < m_localTop; ++i) {
            if (localsBasePtr[i].tag >= VMVal::V_INSTANCE) vmRelease(localsBasePtr[i]);
            else localsBasePtr[i].tag = VMVal::V_NONE;
        }
        m_localTop = initialLocalBase;
        VMVal* initSp = stackBasePtr + initialStackBase;
        while (sp > initSp) {
            --sp;
            if (sp->tag >= VMVal::V_INSTANCE) vmRelease(*sp);
            else sp->tag = VMVal::V_NONE;
        }
        m_sp = initialStackBase;
        m_handlers.resize(initialHandlerBase);
        throw TzdRuntimeException(ex.what(), 0, 0, trace);
    }
    catch (...) {
        m_frames.resize(initialFrameBase);
        for (size_t i = initialLocalBase; i < m_localTop; ++i) {
            if (localsBasePtr[i].tag >= VMVal::V_INSTANCE) vmRelease(localsBasePtr[i]);
            else localsBasePtr[i].tag = VMVal::V_NONE;
        }
        m_localTop = initialLocalBase;
        VMVal* initSp = stackBasePtr + initialStackBase;
        while (sp > initSp) {
            --sp;
            if (sp->tag >= VMVal::V_INSTANCE) vmRelease(*sp);
            else sp->tag = VMVal::V_NONE;
        }
        m_sp = initialStackBase;
        m_handlers.resize(initialHandlerBase);
        throw;
    }
    } // end for(;;)

funcExit:
    m_frames.resize(initialFrameBase);
    for (size_t i = initialLocalBase; i < m_localTop; ++i) {
        if (localsBasePtr[i].tag >= VMVal::V_INSTANCE) vmRelease(localsBasePtr[i]);
        else localsBasePtr[i].tag = VMVal::V_NONE;
    }
    m_localTop = initialLocalBase;
    VMVal* initSp = stackBasePtr + initialStackBase;
    while (sp > initSp) {
        --sp;
        if (sp->tag >= VMVal::V_INSTANCE) vmRelease(*sp);
        else sp->tag = VMVal::V_NONE;
    }
    m_sp = initialStackBase;
    m_handlers.resize(initialHandlerBase);
    return result;
}
