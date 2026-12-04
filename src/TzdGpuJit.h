#pragma once
// ============================================================================
// TzdGpuJit.h - Standalone @JitToGpu CUDA/NVRTC JIT Compiler & Kernel Launcher
//
// Provides:
//   - @JitToGpu function registration & strict GPU-context isolation
//   - AST -> CUDA C++ transpiler (pure numeric ops + gpu.* intrinsics + Map batch return)
//   - NVRTC runtime compilation -> PTX -> CUmodule/CUfunction caching
//   - CPU-side kernel launch (both `fn<<<grid: G, block: B>>>(args)` and `fn(args)`)
// ============================================================================

#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <sstream>
#include <stdexcept>
#include <algorithm>
#include <chrono>
#include <cstdlib>
#include "TzdPolicy.h"
#include <cstdint>
#include <cstdio>

#include "../Generated/TzdLangBaseVisitor.h"
#include "../Generated/TzdLangParser.h"
#include "../Generated/TzdInterpreter.h"
#include "../src/TzdDebugger.h"

#ifdef WITH_CUDA
#include <cuda.h>
#include <cuda_runtime.h>
#include <nvrtc.h>
#endif

namespace tzd_gpu {

struct GpuParamSpec {
    std::string name;
    std::string tzdType;   // e.g. "f32[]", "f32", "int", ""
    bool isArray = false;
    std::string cudaElemType = "double"; // "float", "double", "int", "long long", "bool"
};

struct GpuMapFieldSpec {
    std::string key;
    std::string cudaType = "double";
};

enum class GpuRetKind {
    RET_VOID,
    RET_SCALAR,
    RET_MAP,
    RET_TUPLE
};

struct GpuInjectedValue {
    enum Kind { INJ_SCALAR = 0, INJ_ARRAY, INJ_OBJECT, INJ_FUNC, INJ_CPU_FUNC };
    Kind kind = INJ_SCALAR;
    double dVal = 0.0;
    std::vector<double> arrVal;
    std::unordered_map<std::string, GpuInjectedValue> fields;
    std::vector<std::string> fieldOrder; // deterministic parameter ordering
    std::string funcTarget;
    std::string toStringText;
};

struct GpuDeferredCompileException : public std::runtime_error {
    explicit GpuDeferredCompileException(const std::string& msg) : std::runtime_error(msg) {}
};

struct GpuFunctionDef {
    std::string name;
    bool hasGpuCtxParam = false;
    std::vector<GpuParamSpec> params; // excludes implicit `gpu` param
    GpuRetKind retKind = GpuRetKind::RET_VOID;
    std::string retCudaType = "double";
    std::vector<GpuMapFieldSpec> mapFields; // populated when retKind == MAP
    size_t tupleCount = 0;                  // populated when retKind == TUPLE
    TzdLangParser::FunctionDeclarationContext* ast = nullptr;
    std::string sourceFile;
    int startLine = 0;
    int endLine = 0;

    // Compilation state
    bool compiled = false;
    bool usesCpuCall = false;
    std::vector<std::string> cpuCallTargets;
    std::string cudaSource;
    std::vector<std::string> deps; // called @JitToGpu functions
    std::vector<std::string> usedInjected; // gpu.<name> injected items referenced

#ifdef WITH_CUDA
    CUmodule cuMod = nullptr;
    CUfunction cuKernel = nullptr;
    CUmodule debugCuMod = nullptr;
    CUfunction debugCuKernel = nullptr;
    std::string debugBpKey;
    std::vector<std::string> debugUsedInjected;
    bool debugUsesCpuCall = false;
    std::vector<std::string> debugCpuCallTargets;
    std::unordered_map<int, std::vector<std::string>> debugLineVarNames;
#endif
};

// Helper: map Tzd type string to CUDA scalar type
inline std::string mapTzdScalarToCuda(const std::string& t) {
    if (t == "f32" || t == "float" || t == "float32") return "float";
    if (t == "f64" || t == "double" || t == "float64") return "double";
    if (t == "i32" || t == "int" || t == "int32") return "int";
    if (t == "i64" || t == "long" || t == "int64") return "long long";
    if (t == "bool") return "bool";
    return "double";
}

inline bool isTzdArrayType(const std::string& t, std::string& outElemType) {
    if (t.size() >= 2 && t.substr(t.size() - 2) == "[]") {
        outElemType = mapTzdScalarToCuda(t.substr(0, t.size() - 2));
        return true;
    }
    return false;
}

// ============================================================================
// AST Scanner: detects indexed parameters, return Map keys, and validates AST
// ============================================================================
class GpuAstAnalyzer : public TzdLangBaseVisitor {
public:
    std::unordered_set<std::string> indexedIds;
    std::unordered_set<std::string> mutatedArrayIds;
    std::vector<std::string> mapKeys;
    bool hasReturnExpr = false;
    bool hasMapReturn = false;
    bool hasTupleReturn = false;
    size_t tupleCount = 0;

    void analyze(TzdLangParser::BlockContext* block) {
        if (block) visit(block);
    }

    std::any visitIndexExpr(TzdLangParser::IndexExprContext* ctx) override {
        if (auto atom = dynamic_cast<TzdLangParser::AtomExprContext*>(ctx->expression(0))) {
            if (auto id = dynamic_cast<TzdLangParser::IdExprContext*>(atom->atom())) {
                indexedIds.insert(id->IDENTIFIER()->getText());
            }
        }
        return visitChildren(ctx);
    }

    std::any visitAssignmentExpr(TzdLangParser::AssignmentExprContext* ctx) override {
        if (auto idx = dynamic_cast<TzdLangParser::IndexExprContext*>(ctx->expression(0))) {
            if (auto atom = dynamic_cast<TzdLangParser::AtomExprContext*>(idx->expression(0))) {
                if (auto id = dynamic_cast<TzdLangParser::IdExprContext*>(atom->atom())) {
                    mutatedArrayIds.insert(id->IDENTIFIER()->getText());
                }
            }
        }
        return visitChildren(ctx);
    }

    std::any visitReturnStmt(TzdLangParser::ReturnStmtContext* ctx) override {
        if (ctx->expression()) {
            hasReturnExpr = true;
            if (auto atom = dynamic_cast<TzdLangParser::AtomExprContext*>(ctx->expression())) {
                if (auto mapLit = dynamic_cast<TzdLangParser::MapLiteralExprContext*>(atom->atom())) {
                    hasMapReturn = true;
                    if (mapKeys.empty() && mapLit->mapEntryList()) {
                        for (auto* entry : mapLit->mapEntryList()->mapEntry()) {
                            std::string k = entry->mapKey()->getText();
                            if (k.size() >= 2 && (k.front() == '"' || k.front() == '\'')) {
                                k = k.substr(1, k.size() - 2);
                            }
                            mapKeys.push_back(k);
                        }
                    }
                } else if (auto tupLit = dynamic_cast<TzdLangParser::TupleLiteralExprContext*>(atom->atom())) {
                    hasTupleReturn = true;
                    if (tupleCount == 0) {
                        tupleCount = tupLit->expression().size();
                    }
                }
            }
        }
        return visitChildren(ctx);
    }
};

// ============================================================================
// AST -> CUDA C++ Code Generator (Strict GPU Context Isolation)
// ============================================================================
class GpuCudaCodegen : public TzdLangBaseVisitor {
public:
    const std::unordered_map<std::string, GpuFunctionDef>& gpuFuncs;
    const std::unordered_map<std::string, GpuInjectedValue>& injected;
    const GpuFunctionDef& currentFunc;
    bool isKernelMode = false; // true = __global__ kernel, false = __device__ helper
    bool forceCpuCtx = false;
    bool forceInjCtx = false;
    bool forceDbgCtx = false;
    std::vector<std::string>* cpuCallTargets = nullptr;
    std::unordered_set<std::string> calledDeps;
    std::vector<std::string>* sharedInjOrder = nullptr;
    std::unordered_set<std::string>* sharedInjSet = nullptr;
    std::vector<std::string> usedInjectedOrder;
    std::unordered_set<std::string> usedInjectedSet;
    std::unordered_set<std::string> localVars;
    std::vector<std::string> orderedScalarVars;
    const std::unordered_set<int>* activeBpLines = nullptr;
    std::unordered_map<int, std::vector<std::string>>* dbgLineVarNames = nullptr;
    std::stringstream out;
    int indentLevel = 0;
    int tupleTmpCounter = 0;

    GpuCudaCodegen(const std::unordered_map<std::string, GpuFunctionDef>& funcs,
                   const std::unordered_map<std::string, GpuInjectedValue>& inj,
                   const GpuFunctionDef& cur, bool kernelMode,
                   std::vector<std::string>* sharedCpuCalls = nullptr,
                   bool emitCpuCtx = false,
                   std::vector<std::string>* injOrderPtr = nullptr,
                   std::unordered_set<std::string>* injSetPtr = nullptr,
                   bool emitInjCtx = false,
                   const std::unordered_set<int>* bpSet = nullptr,
                   bool emitDbgCtx = false,
                   std::unordered_map<int, std::vector<std::string>>* lineVarMap = nullptr)
        : gpuFuncs(funcs), injected(inj), currentFunc(cur), isKernelMode(kernelMode),
          forceCpuCtx(emitCpuCtx), forceInjCtx(emitInjCtx), forceDbgCtx(emitDbgCtx),
          cpuCallTargets(sharedCpuCalls),
          sharedInjOrder(injOrderPtr), sharedInjSet(injSetPtr),
          activeBpLines(bpSet), dbgLineVarNames(lineVarMap) {}

    [[noreturn]] void failAt(antlr4::ParserRuleContext* ctx, const std::string& msg) const {
        if (ctx && ctx->getStart()) {
            std::vector<std::string> trace;
            if (g_CurrentInterpreter) trace = g_CurrentInterpreter->getCallStackSnapshot();
            std::string f = !currentFunc.sourceFile.empty() ? currentFunc.sourceFile :
                (g_CurrentInterpreter ? g_CurrentInterpreter->m_currentExecutingFile : "unknown");
            trace.push_back(currentFunc.name + " [GPU] (" + f + ":" + std::to_string(ctx->getStart()->getLine()) + ")");
            throw TzdRuntimeException(msg, (int)ctx->getStart()->getLine(), (int)ctx->getStart()->getCharPositionInLine(), trace);
        }
        throw TzdRuntimeException(msg, nullptr);
    }

    int registerCpuCall(const std::string& fnName) {
        if (!cpuCallTargets) return -1;
        for (size_t i = 0; i < cpuCallTargets->size(); ++i) {
            if ((*cpuCallTargets)[i] == fnName) return (int)i;
        }
        cpuCallTargets->push_back(fnName);
        return (int)(cpuCallTargets->size() - 1);
    }

    void recordInjected(const std::string& name) {
        if (usedInjectedSet.insert(name).second) {
            usedInjectedOrder.push_back(name);
        }
        if (sharedInjSet && sharedInjOrder && sharedInjSet->insert(name).second) {
            sharedInjOrder->push_back(name);
        }
    }

    void emitIndent() {
        for (int i = 0; i < indentLevel; ++i) out << "    ";
    }

    std::string generateFunction() {
        out.str("");
        out.clear();
        localVars.clear();
        orderedScalarVars.clear();
        for (const auto& p : currentFunc.params) {
            localVars.insert(p.name);
            if (!p.isArray) orderedScalarVars.push_back(p.name);
        }

        if (isKernelMode) {
            // First generate body into a temp stream so usedInjectedOrder is populated!
            std::stringstream bodySs;
            std::swap(out, bodySs);
            indentLevel = 1;
            emitIndent();
            out << "long long __gid = (long long)blockIdx.x * (long long)blockDim.x + (long long)threadIdx.x;\n";
            emitIndent();
            out << "if (__gid >= __n) return;\n";
            if (forceCpuCtx) {
                emitIndent();
                out << "__TzdGpuCpuCallCtx __cpu_ctx = { __cpu_call_count, __cpu_call_items, __cpu_call_cap };\n";
            }
            if (forceInjCtx && sharedInjOrder && !sharedInjOrder->empty()) {
                emitIndent();
                out << "__TzdGpuInjCtx __inj_ctx = { ";
                bool firstInjField = true;
                for (const auto& injName : *sharedInjOrder) {
                    auto it = injected.find(injName);
                    if (it == injected.end()) continue;
                    const auto& iv = it->second;
                    if (iv.kind == GpuInjectedValue::INJ_SCALAR || iv.kind == GpuInjectedValue::INJ_ARRAY) {
                        if (!firstInjField) out << ", "; firstInjField = false;
                        out << "__inj_" << injName;
                    } else if (iv.kind == GpuInjectedValue::INJ_OBJECT) {
                        for (const auto& fk : iv.fieldOrder) {
                            const auto& fv = iv.fields.at(fk);
                            if (fv.kind == GpuInjectedValue::INJ_SCALAR || fv.kind == GpuInjectedValue::INJ_ARRAY) {
                                if (!firstInjField) out << ", "; firstInjField = false;
                                out << "__inj_" << injName << "_" << fk;
                            }
                        }
                    }
                }
                out << " };\n";
            }
            visitBlockStatements(currentFunc.ast->block());
            std::swap(out, bodySs);

            out << "extern \"C\" __global__ void __tzd_kernel_" << currentFunc.name << "(";
            bool first = true;
            for (const auto& p : currentFunc.params) {
                if (!first) out << ", ";
                first = false;
                if (p.isArray) {
                    out << p.cudaElemType << "* __restrict__ " << p.name;
                } else {
                    out << p.cudaElemType << " " << p.name;
                }
            }
            const auto& injListForKernel = sharedInjOrder ? *sharedInjOrder : usedInjectedOrder;
            for (const auto& injName : injListForKernel) {
                auto it = injected.find(injName);
                if (it == injected.end()) continue;
                const auto& iv = it->second;
                if (iv.kind == GpuInjectedValue::INJ_SCALAR) {
                    if (!first) out << ", "; first = false;
                    out << "double __inj_" << injName;
                } else if (iv.kind == GpuInjectedValue::INJ_ARRAY) {
                    if (!first) out << ", "; first = false;
                    out << "double* __restrict__ __inj_" << injName;
                } else if (iv.kind == GpuInjectedValue::INJ_OBJECT) {
                    for (const auto& fk : iv.fieldOrder) {
                        const auto& fv = iv.fields.at(fk);
                        if (fv.kind == GpuInjectedValue::INJ_SCALAR) {
                            if (!first) out << ", "; first = false;
                            out << "double __inj_" << injName << "_" << fk;
                        } else if (fv.kind == GpuInjectedValue::INJ_ARRAY) {
                            if (!first) out << ", "; first = false;
                            out << "double* __restrict__ __inj_" << injName << "_" << fk;
                        }
                    }
                }
            }
            if (currentFunc.retKind == GpuRetKind::RET_MAP) {
                for (const auto& mf : currentFunc.mapFields) {
                    if (!first) out << ", ";
                    first = false;
                    out << mf.cudaType << "* __restrict__ __out_" << mf.key;
                }
            } else if (currentFunc.retKind == GpuRetKind::RET_TUPLE) {
                for (size_t ti = 0; ti < currentFunc.tupleCount; ++ti) {
                    if (!first) out << ", ";
                    first = false;
                    out << currentFunc.retCudaType << "* __restrict__ __out_t" << ti;
                }
            } else if (currentFunc.retKind == GpuRetKind::RET_SCALAR) {
                if (!first) out << ", ";
                first = false;
                out << currentFunc.retCudaType << "* __restrict__ __out_ret";
            }
            if (forceCpuCtx) {
                if (!first) out << ", ";
                first = false;
                out << "int* __cpu_call_count, __TzdGpuCpuCallItem* __cpu_call_items, int __cpu_call_cap";
            }
            if (forceDbgCtx) {
                if (!first) out << ", ";
                first = false;
                out << "__TzdGpuDbgHit* __dbg_hit";
            }
            if (!first) out << ", ";
            out << "long long __n) {\n";
            out << bodySs.str();
            out << "}\n";
        } else {
            // __device__ helper function
            if (currentFunc.retKind == GpuRetKind::RET_MAP) {
                out << "__device__ __TzdGpuMap_" << currentFunc.name << " __tzd_dev_" << currentFunc.name << "(";
            } else if (currentFunc.retKind == GpuRetKind::RET_TUPLE) {
                out << "__device__ __TzdGpuTuple_" << currentFunc.name << " __tzd_dev_" << currentFunc.name << "(";
            } else if (currentFunc.retKind == GpuRetKind::RET_SCALAR) {
                out << "__device__ " << currentFunc.retCudaType << " __tzd_dev_" << currentFunc.name << "(";
            } else {
                out << "__device__ void __tzd_dev_" << currentFunc.name << "(";
            }
            bool first = true;
            if (forceCpuCtx) {
                out << "__TzdGpuCpuCallCtx __cpu_ctx";
                first = false;
            }
            if (forceInjCtx) {
                if (!first) out << ", ";
                out << "__TzdGpuInjCtx __inj_ctx";
                first = false;
            }
            if (forceDbgCtx) {
                if (!first) out << ", ";
                out << "__TzdGpuDbgHit* __dbg_hit";
                first = false;
            }
            for (const auto& p : currentFunc.params) {
                if (!first) out << ", ";
                first = false;
                if (p.isArray) out << p.cudaElemType << "* " << p.name;
                else out << p.cudaElemType << " " << p.name;
            }
            out << ") {\n";
            indentLevel = 1;
            visitBlockStatements(currentFunc.ast->block());
            out << "}\n";
        }
        return out.str();
    }

    void emitBreakpointHook(antlr4::ParserRuleContext* stmtCtx) {
        if (!forceDbgCtx || !activeBpLines || !stmtCtx || !stmtCtx->getStart()) return;
        int ln = (int)stmtCtx->getStart()->getLine();
        if (!activeBpLines->count(ln)) return;
        size_t nVars = (std::min)(orderedScalarVars.size(), (size_t)16);
        if (dbgLineVarNames) {
            (*dbgLineVarNames)[ln].assign(orderedScalarVars.begin(), orderedScalarVars.begin() + nVars);
        }
        emitIndent();
        out << "if (atomicCAS(&__dbg_hit->hit, 0, 1) == 0) { "
            << "__dbg_hit->line = " << ln << "; "
            << "__dbg_hit->tid = (int)((long long)blockIdx.x * (long long)blockDim.x + (long long)threadIdx.x); "
            << "__dbg_hit->varCount = " << nVars << "; ";
        for (size_t vi = 0; vi < nVars; ++vi) {
            out << "__dbg_hit->vals[" << vi << "] = (double)(" << orderedScalarVars[vi] << "); ";
        }
        out << "}\n";
    }

    void visitBlockStatements(TzdLangParser::BlockContext* block) {
        if (!block) return;
        for (auto* stmt : block->statement()) {
            emitBreakpointHook(stmt);
            visit(stmt);
        }
    }

    std::string emitExpr(antlr4::tree::ParseTree* tree) {
        std::any res = visit(tree);
        if (res.has_value()) {
            try { return std::any_cast<std::string>(res); } catch (...) {}
        }
        return "";
    }

    // ---- Statements ----
    std::any visitBlockStmt(TzdLangParser::BlockStmtContext* ctx) override {
        emitIndent(); out << "{\n";
        indentLevel++;
        visitBlockStatements(ctx->block());
        indentLevel--;
        emitIndent(); out << "}\n";
        return std::string();
    }

    std::any visitEmptyStmt(TzdLangParser::EmptyStmtContext*) override {
        return std::string();
    }

    std::any visitVarDeclStmt(TzdLangParser::VarDeclStmtContext* ctx) override {
        auto* vd = ctx->variableDeclaration();
        std::string varName = vd->IDENTIFIER()->getText();
        localVars.insert(varName);
        if (std::find(orderedScalarVars.begin(), orderedScalarVars.end(), varName) == orderedScalarVars.end()) {
            orderedScalarVars.push_back(varName);
        }
        std::string typeStr = vd->typeType() ? vd->typeType()->getText() : "";
        std::string cudaType = typeStr.empty() ? "auto" : mapTzdScalarToCuda(typeStr);
        if (!typeStr.empty() && typeStr.size() >= 2 && typeStr.substr(typeStr.size() - 2) == "[]") {
            throw std::runtime_error("GPU 编译错误: GPU 端函数内不支持局部动态数组 '" + varName + "'");
        }
        emitIndent();
        if (vd->expression()) {
            out << cudaType << " " << varName << " = " << emitExpr(vd->expression()) << ";\n";
        } else {
            if (cudaType == "auto") cudaType = "double";
            out << cudaType << " " << varName << " = 0;\n";
        }
        return std::string();
    }

    std::any visitExprStmt(TzdLangParser::ExprStmtContext* ctx) override {
        std::string e = emitExpr(ctx->expression());
        if (!e.empty()) {
            emitIndent();
            out << e << ";\n";
        }
        return std::string();
    }

    std::any visitIfStmt(TzdLangParser::IfStmtContext* ctx) override {
        emitIndent();
        out << "if (" << emitExpr(ctx->expression()) << ") {\n";
        indentLevel++;
        if (auto b = dynamic_cast<TzdLangParser::BlockStmtContext*>(ctx->statement(0))) {
            visitBlockStatements(b->block());
        } else {
            visit(ctx->statement(0));
        }
        indentLevel--;
        emitIndent(); out << "}";
        if (ctx->KW_ELSE()) {
            out << " else {\n";
            indentLevel++;
            if (auto b = dynamic_cast<TzdLangParser::BlockStmtContext*>(ctx->statement(1))) {
                visitBlockStatements(b->block());
            } else {
                visit(ctx->statement(1));
            }
            indentLevel--;
            emitIndent(); out << "}";
        }
        out << "\n";
        return std::string();
    }

    std::any visitWhileStmt(TzdLangParser::WhileStmtContext* ctx) override {
        emitIndent();
        out << "while (" << emitExpr(ctx->expression()) << ") {\n";
        indentLevel++;
        if (auto b = dynamic_cast<TzdLangParser::BlockStmtContext*>(ctx->statement())) {
            visitBlockStatements(b->block());
        } else {
            visit(ctx->statement());
        }
        indentLevel--;
        emitIndent(); out << "}\n";
        return std::string();
    }

    std::any visitForStmt(TzdLangParser::ForStmtContext* ctx) override {
        emitIndent();
        out << "for (";
        if (ctx->forInit()) {
            if (auto vd = ctx->forInit()->variableDeclaration()) {
                std::string varName = vd->IDENTIFIER()->getText();
                localVars.insert(varName);
        if (std::find(orderedScalarVars.begin(), orderedScalarVars.end(), varName) == orderedScalarVars.end()) {
            orderedScalarVars.push_back(varName);
        }
                std::string typeStr = vd->typeType() ? vd->typeType()->getText() : "";
                std::string cudaType = typeStr.empty() ? "auto" : mapTzdScalarToCuda(typeStr);
                if (vd->expression()) {
                    out << cudaType << " " << varName << " = " << emitExpr(vd->expression());
                } else {
                    if (cudaType == "auto") cudaType = "long long";
                    out << cudaType << " " << varName << " = 0";
                }
            } else if (ctx->forInit()->expression()) {
                out << emitExpr(ctx->forInit()->expression());
            }
        }
        out << "; ";
        if (ctx->cond) out << emitExpr(ctx->cond);
        out << "; ";
        if (ctx->step) out << emitExpr(ctx->step);
        out << ") {\n";
        indentLevel++;
        if (ctx->statement()) {
            if (auto b = dynamic_cast<TzdLangParser::BlockStmtContext*>(ctx->statement())) {
                visitBlockStatements(b->block());
            } else {
                visit(ctx->statement());
            }
        }
        indentLevel--;
        emitIndent(); out << "}\n";
        return std::string();
    }

    std::any visitBreakStmt(TzdLangParser::BreakStmtContext*) override {
        emitIndent(); out << "break;\n"; return std::string();
    }

    std::any visitContinueStmt(TzdLangParser::ContinueStmtContext*) override {
        emitIndent(); out << "continue;\n"; return std::string();
    }

    std::any visitTupleUnpackStmt(TzdLangParser::TupleUnpackStmtContext* ctx) override {
        std::string tmpName = "__tup_" + std::to_string(tupleTmpCounter++);
        emitIndent();
        out << "auto " << tmpName << " = " << emitExpr(ctx->expression()) << ";\n";
        auto ids = ctx->IDENTIFIER();
        for (size_t i = 0; i < ids.size(); ++i) {
            std::string vn = ids[i]->getText();
            emitIndent();
            if (!ctx->KW_VAR() && localVars.count(vn)) {
                out << vn << " = " << tmpName << "._" << i << ";\n";
            } else {
                localVars.insert(vn);
                if (std::find(orderedScalarVars.begin(), orderedScalarVars.end(), vn) == orderedScalarVars.end()) {
                    orderedScalarVars.push_back(vn);
                }
                out << "auto " << vn << " = " << tmpName << "._" << i << ";\n";
            }
        }
        return std::string();
    }

    std::any visitReturnStmt(TzdLangParser::ReturnStmtContext* ctx) override {
        if (!ctx->expression()) {
            emitIndent(); out << "return;\n";
            return std::string();
        }
        if (isKernelMode) {
            if (currentFunc.retKind == GpuRetKind::RET_MAP) {
                auto* atom = dynamic_cast<TzdLangParser::AtomExprContext*>(ctx->expression());
                auto* mapLit = atom ? dynamic_cast<TzdLangParser::MapLiteralExprContext*>(atom->atom()) : nullptr;
                if (!mapLit || !mapLit->mapEntryList()) {
                    throw std::runtime_error("GPU 编译错误: @JitToGpu 返回 Map 的函数必须返回静态键值对字面量 { \"key\": expr, ... }");
                }
                for (auto* entry : mapLit->mapEntryList()->mapEntry()) {
                    std::string k = entry->mapKey()->getText();
                    if (k.size() >= 2 && (k.front() == '"' || k.front() == '\'')) {
                        k = k.substr(1, k.size() - 2);
                    }
                    std::string valCode = emitExpr(entry->expression());
                    emitIndent();
                    out << "__out_" << k << "[__gid] = (" << currentFunc.retCudaType << ")(" << valCode << ");\n";
                }
                emitIndent(); out << "return;\n";
            } else if (currentFunc.retKind == GpuRetKind::RET_TUPLE) {
                auto* atom = dynamic_cast<TzdLangParser::AtomExprContext*>(ctx->expression());
                auto* tupLit = atom ? dynamic_cast<TzdLangParser::TupleLiteralExprContext*>(atom->atom()) : nullptr;
                if (!tupLit) {
                    failAt(ctx, "GPU 编译错误: @JitToGpu 多返回值函数必须返回 (e0, e1, ...) 元组字面量");
                }
                auto exprs = tupLit->expression();
                for (size_t ti = 0; ti < exprs.size() && ti < currentFunc.tupleCount; ++ti) {
                    std::string valCode = emitExpr(exprs[ti]);
                    emitIndent();
                    out << "__out_t" << ti << "[__gid] = (" << currentFunc.retCudaType << ")(" << valCode << ");\n";
                }
                emitIndent(); out << "return;\n";
            } else if (currentFunc.retKind == GpuRetKind::RET_SCALAR) {
                std::string valCode = emitExpr(ctx->expression());
                emitIndent();
                out << "__out_ret[__gid] = (" << currentFunc.retCudaType << ")(" << valCode << ");\n";
                emitIndent(); out << "return;\n";
            } else {
                emitIndent(); out << "return;\n";
            }
        } else {
            // __device__ helper
            if (currentFunc.retKind == GpuRetKind::RET_MAP) {
                auto* atom = dynamic_cast<TzdLangParser::AtomExprContext*>(ctx->expression());
                auto* mapLit = atom ? dynamic_cast<TzdLangParser::MapLiteralExprContext*>(atom->atom()) : nullptr;
                if (!mapLit || !mapLit->mapEntryList()) {
                    throw std::runtime_error("GPU 编译错误: @JitToGpu 返回 Map 的函数必须返回静态键值对字面量");
                }
                emitIndent();
                out << "__TzdGpuMap_" << currentFunc.name << " __ret_m;\n";
                for (auto* entry : mapLit->mapEntryList()->mapEntry()) {
                    std::string k = entry->mapKey()->getText();
                    if (k.size() >= 2 && (k.front() == '"' || k.front() == '\'')) {
                        k = k.substr(1, k.size() - 2);
                    }
                    emitIndent();
                    out << "__ret_m." << k << " = " << emitExpr(entry->expression()) << ";\n";
                }
                emitIndent(); out << "return __ret_m;\n";
            } else if (currentFunc.retKind == GpuRetKind::RET_TUPLE) {
                auto* atom = dynamic_cast<TzdLangParser::AtomExprContext*>(ctx->expression());
                auto* tupLit = atom ? dynamic_cast<TzdLangParser::TupleLiteralExprContext*>(atom->atom()) : nullptr;
                if (!tupLit) {
                    failAt(ctx, "GPU 编译错误: @JitToGpu 多返回值函数必须返回 (e0, e1, ...) 元组字面量");
                }
                emitIndent();
                out << "__TzdGpuTuple_" << currentFunc.name << " __ret_t;\n";
                auto exprs = tupLit->expression();
                for (size_t ti = 0; ti < exprs.size() && ti < currentFunc.tupleCount; ++ti) {
                    emitIndent();
                    out << "__ret_t._" << ti << " = (" << currentFunc.retCudaType << ")(" << emitExpr(exprs[ti]) << ");\n";
                }
                emitIndent(); out << "return __ret_t;\n";
            } else {
                emitIndent();
                out << "return " << emitExpr(ctx->expression()) << ";\n";
            }
        }
        return std::string();
    }

    // ---- Unsupported Constructs (Strict Isolation) ----
    std::any visitNewExpr(TzdLangParser::NewExprContext*) override {
        throw std::runtime_error("GPU 编译错误: GPU 端函数不支持 new 对象实例化，仅支持纯数值运算");
    }
    std::any visitClassDeclStmt(TzdLangParser::ClassDeclStmtContext*) override {
        throw std::runtime_error("GPU 编译错误: GPU 端不支持 class 定义");
    }
    std::any visitTryCatchStmt(TzdLangParser::TryCatchStmtContext*) override {
        throw std::runtime_error("GPU 编译错误: GPU 端不支持 try/catch 异常处理");
    }
    std::any visitThrowStmt(TzdLangParser::ThrowStmtContext*) override {
        throw std::runtime_error("GPU 编译错误: GPU 端不支持 throw 语句");
    }
    static std::string toCudaStringLiteral(const std::string& tzdStr) {
        if (tzdStr.size() >= 2 && tzdStr.front() == '\'') {
            std::string inner = tzdStr.substr(1, tzdStr.size() - 2);
            std::string outStr = "\"";
            for (size_t i = 0; i < inner.size(); ++i) {
                if (inner[i] == '"' && (i == 0 || inner[i - 1] != '\\')) {
                    outStr += "\\\"";
                } else {
                    outStr += inner[i];
                }
            }
            outStr += "\"";
            return outStr;
        }
        return tzdStr;
    }

    static antlr4::tree::ParseTree* unwrapExprNode(antlr4::tree::ParseTree* node) {
        while (node) {
            if (auto* ae = dynamic_cast<TzdLangParser::AtomExprContext*>(node)) {
                node = ae->atom();
                continue;
            }
            if (auto* pe = dynamic_cast<TzdLangParser::ParenExprContext*>(node)) {
                node = pe->expression();
                continue;
            }
            break;
        }
        return node;
    }

    static bool containsStringOrToString(antlr4::tree::ParseTree* node) {
        node = unwrapExprNode(node);
        if (!node) return false;
        if (dynamic_cast<TzdLangParser::StringExprContext*>(node)) return true;
        if (auto* ce = dynamic_cast<TzdLangParser::CallExprContext*>(node)) {
            if (auto* id = dynamic_cast<TzdLangParser::IdExprContext*>(ce->atom())) {
                if (id->IDENTIFIER()->getText() == "toString") return true;
            }
        }
        if (auto* add = dynamic_cast<TzdLangParser::AdditiveExprContext*>(node)) {
            if (add->PLUS()) {
                return containsStringOrToString(add->expression(0)) ||
                       containsStringOrToString(add->expression(1));
            }
        }
        return false;
    }

    void emitPrintParts(antlr4::tree::ParseTree* node, std::vector<std::string>& calls) {
        node = unwrapExprNode(node);
        if (!node) return;
        if (auto* se = dynamic_cast<TzdLangParser::StringExprContext*>(node)) {
            calls.push_back("__tzd_print_val(" + toCudaStringLiteral(se->STRING()->getText()) + ")");
            return;
        }
        if (auto* ce = dynamic_cast<TzdLangParser::CallExprContext*>(node)) {
            if (auto* id = dynamic_cast<TzdLangParser::IdExprContext*>(ce->atom())) {
                if (id->IDENTIFIER()->getText() == "toString" && ce->exprList() && ce->exprList()->expression().size() == 1) {
                    emitPrintParts(ce->exprList()->expression(0), calls);
                    return;
                }
            }
        }
        if (auto* add = dynamic_cast<TzdLangParser::AdditiveExprContext*>(node)) {
            if (add->PLUS() && containsStringOrToString(add)) {
                emitPrintParts(add->expression(0), calls);
                emitPrintParts(add->expression(1), calls);
                return;
            }
        }
        calls.push_back("__tzd_print_val(" + emitExpr(node) + ")");
    }

    std::any visitPrintFunExpr(TzdLangParser::PrintFunExprContext* ctx) override {
        auto* pf = ctx->printFunction();
        std::string kw = pf->KW_PRINT()->getText();
        std::vector<TzdLangParser::ExpressionContext*> args;
        if (pf->exprList()) {
            args = pf->exprList()->expression();
        }

        // Direct C-style printf("fmt", ...)
        if (kw == "printf" && !args.empty()) {
            if (auto* se = dynamic_cast<TzdLangParser::StringExprContext*>(unwrapExprNode(args[0]))) {
                std::stringstream ss;
                ss << "printf(" << toCudaStringLiteral(se->STRING()->getText());
                for (size_t i = 1; i < args.size(); ++i) {
                    ss << ", " << emitExpr(args[i]);
                }
                ss << ")";
                return ss.str();
            }
        }

        std::vector<std::string> calls;
        for (size_t i = 0; i < args.size(); ++i) {
            if (i > 0) calls.push_back("__tzd_print_val(\" \")");
            emitPrintParts(args[i], calls);
        }
        if (kw != "out") {
            calls.push_back("printf(\"\\n\")");
        }
        if (calls.empty()) return std::string("((void)0)");
        std::stringstream ss;
        ss << "(";
        for (size_t i = 0; i < calls.size(); ++i) {
            if (i > 0) ss << ", ";
            ss << calls[i];
        }
        ss << ")";
        return ss.str();
    }
    std::any visitLambdaExpr(TzdLangParser::LambdaExprContext*) override {
        throw std::runtime_error("GPU 编译错误: GPU 端不支持 Lambda 闭包");
    }
    std::any visitStringExpr(TzdLangParser::StringExprContext*) override {
        throw std::runtime_error("GPU 编译错误: GPU 端不支持字符串操作，仅支持纯数值运算");
    }
    std::any visitArrayLiteralExpr(TzdLangParser::ArrayLiteralExprContext*) override {
        throw std::runtime_error("GPU 编译错误: GPU 端不支持动态数组字面量");
    }
    std::any visitTypeCheckExpr(TzdLangParser::TypeCheckExprContext*) override {
        throw std::runtime_error("GPU 编译错误: GPU 端不支持 in 类型检查");
    }
    std::any visitForEachStmt(TzdLangParser::ForEachStmtContext*) override {
        throw std::runtime_error("GPU 编译错误: GPU 端不支持 for-each 容器迭代，请使用数值下标 for 循环");
    }
    std::any visitSwitchStmt(TzdLangParser::SwitchStmtContext*) override {
        throw std::runtime_error("GPU 编译错误: GPU 端暂不支持 switch 语句");
    }

    // ---- Expressions ----
    std::any visitAtomExpr(TzdLangParser::AtomExprContext* ctx) override {
        return visit(ctx->atom());
    }
    std::any visitParenExpr(TzdLangParser::ParenExprContext* ctx) override {
        return std::string("(" + emitExpr(ctx->expression()) + ")");
    }
    std::any visitIntExpr(TzdLangParser::IntExprContext* ctx) override {
        return ctx->INTEGER()->getText();
    }
    std::any visitFloatExpr(TzdLangParser::FloatExprContext* ctx) override {
        return ctx->FLOAT()->getText();
    }
    std::any visitBoolTrueExpr(TzdLangParser::BoolTrueExprContext*) override {
        return std::string("true");
    }
    std::any visitBoolFalseExpr(TzdLangParser::BoolFalseExprContext*) override {
        return std::string("false");
    }
    std::any visitNullExpr(TzdLangParser::NullExprContext*) override {
        throw std::runtime_error("GPU 编译错误: GPU 端纯数运算不支持 null 值");
    }
    std::any visitIdExpr(TzdLangParser::IdExprContext* ctx) override {
        return ctx->IDENTIFIER()->getText();
    }
    std::any visitIndexExpr(TzdLangParser::IndexExprContext* ctx) override {
        return std::string(emitExpr(ctx->expression(0)) + "[" + emitExpr(ctx->expression(1)) + "]");
    }
    std::any visitCastExpr(TzdLangParser::CastExprContext* ctx) override {
        std::string ct = mapTzdScalarToCuda(ctx->typeType()->getText());
        return std::string("((" + ct + ")(" + emitExpr(ctx->expression()) + "))");
    }
    std::any visitUnaryExpr(TzdLangParser::UnaryExprContext* ctx) override {
        std::string op = ctx->children[0]->getText();
        return std::string("(" + op + emitExpr(ctx->expression()) + ")");
    }
    std::any visitPrefixExpr(TzdLangParser::PrefixExprContext* ctx) override {
        std::string op = ctx->INC() ? "++" : "--";
        return std::string("(" + op + emitExpr(ctx->expression()) + ")");
    }
    std::any visitPostfixExpr(TzdLangParser::PostfixExprContext* ctx) override {
        std::string op = ctx->INC() ? "++" : "--";
        return std::string("(" + emitExpr(ctx->expression()) + op + ")");
    }
    std::any visitPowerExpr(TzdLangParser::PowerExprContext* ctx) override {
        return std::string("pow((double)(" + emitExpr(ctx->expression(0)) + "), (double)(" + emitExpr(ctx->expression(1)) + "))");
    }
    std::any visitMultiplicativeExpr(TzdLangParser::MultiplicativeExprContext* ctx) override {
        std::string op = ctx->MUL() ? "*" : (ctx->DIV() ? "/" : "%");
        return std::string("(" + emitExpr(ctx->expression(0)) + " " + op + " " + emitExpr(ctx->expression(1)) + ")");
    }
    std::any visitAdditiveExpr(TzdLangParser::AdditiveExprContext* ctx) override {
        std::string op = ctx->PLUS() ? "+" : "-";
        return std::string("(" + emitExpr(ctx->expression(0)) + " " + op + " " + emitExpr(ctx->expression(1)) + ")");
    }
    std::any visitShiftExpr(TzdLangParser::ShiftExprContext* ctx) override {
        std::string op = ctx->SHL() ? "<<" : ">>";
        return std::string("(" + emitExpr(ctx->expression(0)) + " " + op + " " + emitExpr(ctx->expression(1)) + ")");
    }
    std::any visitRelationalExpr(TzdLangParser::RelationalExprContext* ctx) override {
        std::string op = ctx->GT() ? ">" : (ctx->LT() ? "<" : (ctx->GE() ? ">=" : "<="));
        return std::string("(" + emitExpr(ctx->expression(0)) + " " + op + " " + emitExpr(ctx->expression(1)) + ")");
    }
    std::any visitEqualityExpr(TzdLangParser::EqualityExprContext* ctx) override {
        std::string op = ctx->EEQ() ? "==" : "!=";
        return std::string("(" + emitExpr(ctx->expression(0)) + " " + op + " " + emitExpr(ctx->expression(1)) + ")");
    }
    std::any visitBitAndExpr(TzdLangParser::BitAndExprContext* ctx) override {
        return std::string("(" + emitExpr(ctx->expression(0)) + " & " + emitExpr(ctx->expression(1)) + ")");
    }
    std::any visitBitXorExpr(TzdLangParser::BitXorExprContext* ctx) override {
        return std::string("(" + emitExpr(ctx->expression(0)) + " ^ " + emitExpr(ctx->expression(1)) + ")");
    }
    std::any visitBitOrExpr(TzdLangParser::BitOrExprContext* ctx) override {
        return std::string("(" + emitExpr(ctx->expression(0)) + " | " + emitExpr(ctx->expression(1)) + ")");
    }
    std::any visitLogicalAndExpr(TzdLangParser::LogicalAndExprContext* ctx) override {
        return std::string("(" + emitExpr(ctx->expression(0)) + " && " + emitExpr(ctx->expression(1)) + ")");
    }
    std::any visitLogicalOrExpr(TzdLangParser::LogicalOrExprContext* ctx) override {
        return std::string("(" + emitExpr(ctx->expression(0)) + " || " + emitExpr(ctx->expression(1)) + ")");
    }
    std::any visitAssignmentExpr(TzdLangParser::AssignmentExprContext* ctx) override {
        std::string op = ctx->children[1]->getText();
        if (op == "**=") {
            std::string lhs = emitExpr(ctx->expression(0));
            return std::string("(" + lhs + " = pow((double)(" + lhs + "), (double)(" + emitExpr(ctx->expression(1)) + ")))");
        }
        return std::string("(" + emitExpr(ctx->expression(0)) + " " + op + " " + emitExpr(ctx->expression(1)) + ")");
    }

    std::any visitMemberAccessExpr(TzdLangParser::MemberAccessExprContext* ctx) override {
        std::string field = ctx->IDENTIFIER()->getText();
        // gpu.<injected_name>
        if (auto* rootId = dynamic_cast<TzdLangParser::IdExprContext*>(ctx->atom())) {
            if (rootId->IDENTIFIER()->getText() == "gpu") {
                auto it = injected.find(field);
                if (it == injected.end()) {
                    throw GpuDeferredCompileException("GPU 错误: gpu." + field + " 尚未通过 gpu.inject() 注入");
                }
                if (it->second.kind == GpuInjectedValue::INJ_SCALAR || it->second.kind == GpuInjectedValue::INJ_ARRAY) {
                    recordInjected(field);
                    return std::string(forceInjCtx ? "__inj_ctx." : "__inj_") + field;
                }
                failAt(ctx, "GPU 编译错误: gpu." + field + " 是对象或函数，请访问其字段或调用它");
            }
        }
        // gpu.<obj>.<field>
        if (auto* innerMem = dynamic_cast<TzdLangParser::MemberAccessExprContext*>(ctx->atom())) {
            if (auto* rootId = dynamic_cast<TzdLangParser::IdExprContext*>(innerMem->atom())) {
                if (rootId->IDENTIFIER()->getText() == "gpu") {
                    std::string objName = innerMem->IDENTIFIER()->getText();
                    auto it = injected.find(objName);
                    if (it == injected.end()) {
                        throw GpuDeferredCompileException("GPU 错误: gpu." + objName + " 尚未通过 gpu.inject() 注入");
                    }
                    if (it->second.kind != GpuInjectedValue::INJ_OBJECT) {
                        failAt(ctx, "GPU 编译错误: gpu." + objName + " 不是可访问字段的对象");
                    }
                    auto fit = it->second.fields.find(field);
                    if (fit == it->second.fields.end()) {
                        failAt(ctx, "GPU 编译错误: 注入对象 gpu." + objName + " 中找不到字段 '" + field + "'");
                    }
                    recordInjected(objName);
                    return std::string(forceInjCtx ? "__inj_ctx." : "__inj_") + objName + "_" + field;
                }
            }
        }
        failAt(ctx, "GPU 编译错误: GPU 端不支持对象成员访问 '" + ctx->getText() + "'，仅支持 gpu.* 内置接口、注入对象和纯数值运算");
    }

    std::any visitCallExpr(TzdLangParser::CallExprContext* ctx) override {
        // Fast-path check for gpu.call_cpu(...) so arg[0] string literal isn't rejected by visitStringExpr
        if (auto* mem = dynamic_cast<TzdLangParser::MemberAccessExprContext*>(ctx->atom())) {
            std::string mname = mem->IDENTIFIER()->getText();
            if (auto* rootId = dynamic_cast<TzdLangParser::IdExprContext*>(mem->atom())) {
                if (rootId->IDENTIFIER()->getText() == "gpu" && mname == "call_cpu") {
                    tzd_policy::enforceFeature(tzd_policy::POLICY_GPU_CALL_CPU, "gpu.call_cpu 宿主回调");
                    if (!ctx->exprList() || ctx->exprList()->expression().empty()) {
                        throw std::runtime_error("GPU 编译错误: gpu.call_cpu 至少需要传入目标 CPU 函数名");
                    }
                    auto rawExprs = ctx->exprList()->expression();
                    auto* rawFnArg = unwrapExprNode(rawExprs[0]);
                    std::string cpuFnName;
                    if (auto* se = dynamic_cast<TzdLangParser::StringExprContext*>(rawFnArg)) {
                        std::string s = se->STRING()->getText();
                        if (s.size() >= 2) cpuFnName = s.substr(1, s.size() - 2);
                    } else if (auto* id = dynamic_cast<TzdLangParser::IdExprContext*>(rawFnArg)) {
                        cpuFnName = id->IDENTIFIER()->getText();
                    } else {
                        throw std::runtime_error("GPU 编译错误: gpu.call_cpu 第一个参数必须是 CPU 函数名字符串或标识符");
                    }
                    int fid = registerCpuCall(cpuFnName);
                    size_t argc = rawExprs.size() - 1;
                    if (argc > 8) {
                        throw std::runtime_error("GPU 编译错误: gpu.call_cpu 最多支持 8 个参数");
                    }
                    std::stringstream cs;
                    cs << "__tzd_cpu_call(__cpu_ctx, " << fid << ", " << argc;
                    for (size_t i = 1; i < rawExprs.size(); ++i) {
                        cs << ", (double)(" << emitExpr(rawExprs[i]) << ")";
                    }
                    cs << ")";
                    return cs.str();
                }
            }
        }

        std::vector<std::string> args;
        if (ctx->exprList()) {
            for (auto* e : ctx->exprList()->expression()) {
                args.push_back(emitExpr(e));
            }
        }

        // Case 1: gpu.* or gpu.math.* intrinsics
        if (auto* mem = dynamic_cast<TzdLangParser::MemberAccessExprContext*>(ctx->atom())) {
            std::string mname = mem->IDENTIFIER()->getText();
            if (auto* rootId = dynamic_cast<TzdLangParser::IdExprContext*>(mem->atom())) {
                if (rootId->IDENTIFIER()->getText() == "gpu") {
                    std::string dim = args.empty() ? "0" : args[0];
                    auto dimSuffix = [&](const std::string& d) -> std::string {
                        if (d == "1") return ".y";
                        if (d == "2") return ".z";
                        return ".x";
                    };
                    if (mname == "global_id") {
                        std::string suf = dimSuffix(dim);
                        return std::string("((long long)blockIdx" + suf + " * (long long)blockDim" + suf + " + (long long)threadIdx" + suf + ")");
                    }
                    if (mname == "thread_id") return std::string("((long long)threadIdx" + dimSuffix(dim) + ")");
                    if (mname == "block_id")  return std::string("((long long)blockIdx" + dimSuffix(dim) + ")");
                    if (mname == "block_dim") return std::string("((long long)blockDim" + dimSuffix(dim) + ")");
                    if (mname == "grid_dim")  return std::string("((long long)gridDim" + dimSuffix(dim) + ")");
                    if (mname == "sync" || mname == "barrier") return std::string("__syncthreads()");
                    auto injIt = injected.find(mname);
                    if (injIt != injected.end() && injIt->second.kind == GpuInjectedValue::INJ_CPU_FUNC) {
                        int fid = registerCpuCall(injIt->second.funcTarget);
                        if (args.size() > 8) {
                            failAt(ctx, "GPU 编译错误: gpu." + mname + " 回调最多支持 8 个参数");
                        }
                        std::stringstream cs;
                        cs << "__tzd_cpu_call(__cpu_ctx, " << fid << ", " << args.size();
                        for (size_t i = 0; i < args.size(); ++i) {
                            cs << ", (double)(" << args[i] << ")";
                        }
                        cs << ")";
                        return cs.str();
                    }
                    if (injIt != injected.end() && injIt->second.kind == GpuInjectedValue::INJ_FUNC) {
                        std::string target = injIt->second.funcTarget;
                        if (gpuFuncs.find(target) == gpuFuncs.end()) {
                            failAt(ctx, "GPU 编译错误: 在 GPU 上下文中找不到注入函数 '" + target + "'");
                        }
                        calledDeps.insert(target);
                        std::stringstream callSs;
                        callSs << "__tzd_dev_" << target << "(";
                        bool firstArg = true;
                        if (forceCpuCtx) { callSs << "__cpu_ctx"; firstArg = false; }
                        if (forceInjCtx) { if (!firstArg) callSs << ", "; callSs << "__inj_ctx"; firstArg = false; }
                        if (forceDbgCtx) { if (!firstArg) callSs << ", "; callSs << "__dbg_hit"; firstArg = false; }
                        for (size_t i = 0; i < args.size(); ++i) {
                            if (!firstArg) callSs << ", ";
                            firstArg = false;
                            callSs << args[i];
                        }
                        callSs << ")";
                        return callSs.str();
                    }
                    if (injIt == injected.end()) {
                        throw GpuDeferredCompileException("GPU 编译错误: 未知的 gpu 内置方法或未注入的回调 'gpu." + mname + "'");
                    }
                    failAt(ctx, "GPU 编译错误: 未知的 gpu 内置方法 'gpu." + mname + "'");
                }
            }
            if (auto* innerMem = dynamic_cast<TzdLangParser::MemberAccessExprContext*>(mem->atom())) {
                if (auto* rootId = dynamic_cast<TzdLangParser::IdExprContext*>(innerMem->atom())) {
                    std::string rootName = rootId->IDENTIFIER()->getText();
                    std::string subName = innerMem->IDENTIFIER()->getText();
                    if (rootName == "gpu" && subName == "math") {
                        return emitGpuMath(mname, args);
                    }
                    if (rootName == "gpu" && mname == "toString") {
                        auto it = injected.find(subName);
                        if (it == injected.end()) {
                            throw GpuDeferredCompileException("GPU 错误: gpu." + subName + " 尚未通过 gpu.inject() 注入");
                        }
                        std::string esc = "\"";
                        for (char ch : it->second.toStringText) {
                            if (ch == '\\') esc += "\\\\";
                            else if (ch == '"') esc += "\\\"";
                            else if (ch == '\n') esc += "\\n";
                            else if (ch == '\r') esc += "\\r";
                            else esc += ch;
                        }
                        esc += "\"";
                        return esc;
                    }
                }
            }
            failAt(ctx, "GPU 编译错误: GPU 端不支持对象方法调用 '" + ctx->atom()->getText() + "'");
        }

        // Case 2: Direct function call -> STRICTLY isolated to @JitToGpu functions!
        if (auto* id = dynamic_cast<TzdLangParser::IdExprContext*>(ctx->atom())) {
            std::string fname = id->IDENTIFIER()->getText();
            auto it = gpuFuncs.find(fname);
            if (it == gpuFuncs.end()) {
                failAt(ctx, "GPU 编译错误: 在 GPU 上下文中找不到函数 '" + fname + "' (仅允许调用 @JitToGpu 标记的 GPU 端函数)");
            }
            calledDeps.insert(fname);
            std::stringstream callSs;
            callSs << "__tzd_dev_" << fname << "(";
            bool firstArg = true;
            if (forceCpuCtx) { callSs << "__cpu_ctx"; firstArg = false; }
            if (forceInjCtx) { if (!firstArg) callSs << ", "; callSs << "__inj_ctx"; firstArg = false; }
            if (forceDbgCtx) { if (!firstArg) callSs << ", "; callSs << "__dbg_hit"; firstArg = false; }
            for (size_t i = 0; i < args.size(); ++i) {
                if (!firstArg) callSs << ", ";
                firstArg = false;
                callSs << args[i];
            }
            callSs << ")";
            return callSs.str();
        }

        failAt(ctx, "GPU 编译错误: 不支持的 GPU 端调用表达式 '" + ctx->getText() + "'");
    }

    std::string emitGpuMath(const std::string& fn, const std::vector<std::string>& args) {
        auto joinArgs = [&](size_t expected) -> std::string {
            if (args.size() < expected) {
                throw std::runtime_error("GPU 编译错误: gpu.math." + fn + " 参数数量不足");
            }
            std::string s;
            for (size_t i = 0; i < args.size(); ++i) {
                if (i > 0) s += ", ";
                s += args[i];
            }
            return s;
        };
        if (fn == "sin" || fn == "cos" || fn == "tan" ||
            fn == "asin" || fn == "acos" || fn == "atan" ||
            fn == "sinh" || fn == "cosh" || fn == "tanh" ||
            fn == "exp" || fn == "exp2" || fn == "log" || fn == "log2" || fn == "log10" ||
            fn == "sqrt" || fn == "rsqrt" || fn == "cbrt" ||
            fn == "fabs" || fn == "floor" || fn == "ceil" || fn == "round" || fn == "trunc") {
            return fn + "(" + joinArgs(1) + ")";
        }
        if (fn == "abs") return "fabs(" + joinArgs(1) + ")";
        if (fn == "atan2" || fn == "pow" || fn == "fmod") return fn + "(" + joinArgs(2) + ")";
        if (fn == "min") return "fmin(" + joinArgs(2) + ")";
        if (fn == "max") return "fmax(" + joinArgs(2) + ")";
        if (fn == "fma") return "fma(" + joinArgs(3) + ")";
        if (fn == "clamp") {
            if (args.size() < 3) throw std::runtime_error("GPU 编译错误: gpu.math.clamp 需要 3 个参数");
            return "fmin(fmax(" + args[0] + ", " + args[1] + "), " + args[2] + ")";
        }
        throw std::runtime_error("GPU 编译错误: 不支持的数学函数 'gpu.math." + fn + "'");
    }
};

// ============================================================================
// TzdGpuJitManager - Singleton Managing Registration, NVRTC Compilation, & Launch
// ============================================================================
class TzdGpuJitManager {
public:
    static TzdGpuJitManager& getInstance() {
        static TzdGpuJitManager inst;
        return inst;
    }

    TzdGpuJitManager() {
        const char* dbg = std::getenv("TZD_GPU_DEBUG");
        if (dbg && (dbg[0] == '1' || dbg[0] == 't' || dbg[0] == 'T')) {
            m_debugMode = true;
        }
    }

    ~TzdGpuJitManager() {
        clearDevicePool();
    }

    void setDebugMode(bool enabled) { m_debugMode = enabled; }
    bool isDebugMode() const { return m_debugMode; }

    bool isCudaAvailable() const {
#ifdef WITH_CUDA
        int devCount = 0;
        return (cudaGetDeviceCount(&devCount) == cudaSuccess && devCount > 0);
#else
        return false;
#endif
    }

    std::string getCudaSource(const std::string& name) const {
        auto it = m_funcs.find(name);
        if (it == m_funcs.end()) return "";
        return it->second.cudaSource;
    }

    void clearDevicePool() {
#ifdef WITH_CUDA
        for (auto& pb : m_devPool) {
            if (pb.ptr) cudaFree(pb.ptr);
        }
#endif
        m_devPool.clear();
    }

    void reset() {
        for (auto& [k, def] : m_funcs) {
#ifdef WITH_CUDA
            if (def.cuMod) { cuModuleUnload(def.cuMod); def.cuMod = nullptr; def.cuKernel = nullptr; }
            if (def.debugCuMod) { cuModuleUnload(def.debugCuMod); def.debugCuMod = nullptr; def.debugCuKernel = nullptr; }
#endif
        }
        m_funcs.clear();
        m_injected.clear();
        clearDevicePool();
    }

    // Inject a numeric scalar, numeric array, Map/Object, or @JitToGpu function into `gpu.<name>`
    void injectObject(const std::string& name, const TzdValue& val) {
        auto convertVal = [&](const TzdValue& v, GpuInjectedValue& out) -> bool {
            if ((v.type >= TzdValue::SBYTE && v.type <= TzdValue::DOUBLE) || v.type == TzdValue::BOOL) {
                out.kind = GpuInjectedValue::INJ_SCALAR;
                out.dVal = TzdInterpreter::getAsDoubleInternal(v);
                return true;
            }
            if (v.type == TzdValue::ARRAY) {
                out.kind = GpuInjectedValue::INJ_ARRAY;
                if (v.isNativeDoubleArr) {
                    out.arrVal.assign(v.nativeArr.begin(), v.nativeArr.end());
                } else {
                    out.arrVal.resize(v.arrVal.size());
                    for (size_t i = 0; i < v.arrVal.size(); ++i) {
                        out.arrVal[i] = TzdInterpreter::getAsDoubleInternal(v.arrVal[i]);
                    }
                }
                return true;
            }
            if (v.type == TzdValue::FUNCTION || v.type == TzdValue::NATIVE_FUNCTION) {
                if (m_funcs.find(v.name) != m_funcs.end()) {
                    out.kind = GpuInjectedValue::INJ_FUNC;
                    out.funcTarget = v.name;
                    return true;
                }
                out.kind = GpuInjectedValue::INJ_CPU_FUNC;
                out.funcTarget = v.name;
                return true;
            }
            return false;
        };

        GpuInjectedValue entry;
        if (convertVal(val, entry)) {
            // handled scalar/array/func
        } else if (val.type == TzdValue::MAP) {
            entry.kind = GpuInjectedValue::INJ_OBJECT;
            for (const auto& [k, fv] : val.mapVal) {
                GpuInjectedValue sub;
                if (convertVal(fv, sub)) {
                    entry.fields[k] = std::move(sub);
                    entry.fieldOrder.push_back(k);
                }
            }
            std::sort(entry.fieldOrder.begin(), entry.fieldOrder.end());
            std::ostringstream ts;
            ts << "{";
            for (size_t fi = 0; fi < entry.fieldOrder.size(); ++fi) {
                if (fi > 0) ts << ", ";
                const auto& fk = entry.fieldOrder[fi];
                ts << "\"" << fk << "\": ";
                if (entry.fields[fk].kind == GpuInjectedValue::INJ_SCALAR) ts << entry.fields[fk].dVal;
                else ts << "<array>";
            }
            ts << "}";
            entry.toStringText = ts.str();
        } else if (val.type == TzdValue::INSTANCE && val.instanceVal && val.instanceVal->definition) {
            entry.kind = GpuInjectedValue::INJ_OBJECT;
            TzdClassDef* cls = val.instanceVal->definition;
            for (const auto& [fname, finfo] : cls->fields) {
                if (finfo.isStatic) continue;
                int fidx = cls->getFieldIndex(fname);
                if (fidx >= 0) {
                    TzdValue fval;
                    bool hasVal = false;
                    if (val.instanceVal->isCompactLayout()) {
                        fval = val.instanceVal->getCompactSlotAsValue(fidx);
                        hasVal = true;
                    } else if (fidx < (int)val.instanceVal->fieldValues.size()) {
                        fval = val.instanceVal->fieldValues[fidx];
                        hasVal = true;
                    }
                    if (hasVal) {
                        GpuInjectedValue sub;
                        if (convertVal(fval, sub)) {
                            entry.fields[fname] = std::move(sub);
                            entry.fieldOrder.push_back(fname);
                        }
                    }
                }
            }
            std::sort(entry.fieldOrder.begin(), entry.fieldOrder.end());
            bool gotCustomToString = false;
            if (g_CurrentInterpreter && cls->methods.count("toString")) {
                try {
                    TzdValue tsRes = g_CurrentInterpreter->callMethod(cls->methods["toString"], val.instanceVal, {});
                    if (tsRes.type == TzdValue::STRING) {
                        entry.toStringText = tsRes.sVal;
                        gotCustomToString = true;
                    }
                } catch (...) {}
            }
            if (!gotCustomToString) {
                std::ostringstream ts;
                ts << cls->name << "(";
                for (size_t fi = 0; fi < entry.fieldOrder.size(); ++fi) {
                    if (fi > 0) ts << ", ";
                    const auto& fk = entry.fieldOrder[fi];
                    ts << fk << "=";
                    if (entry.fields[fk].kind == GpuInjectedValue::INJ_SCALAR) ts << entry.fields[fk].dVal;
                    else ts << "<array>";
                }
                ts << ")";
                entry.toStringText = ts.str();
            }
        } else {
            throw std::runtime_error("GPU 注入错误: 不支持向 gpu. 注入该类型对象 '" + name + "' (支持数值、数值数组、Map、纯数类实例或 @JitToGpu 函数)");
        }

        // Check if schema changed -> invalidate compiled kernels referencing it
        bool schemaChanged = true;
        auto oldIt = m_injected.find(name);
        if (oldIt != m_injected.end() && oldIt->second.kind == entry.kind && oldIt->second.fieldOrder == entry.fieldOrder) {
            schemaChanged = false;
            if (entry.kind == GpuInjectedValue::INJ_OBJECT) {
                for (const auto& fk : entry.fieldOrder) {
                    if (oldIt->second.fields[fk].kind != entry.fields[fk].kind) { schemaChanged = true; break; }
                }
            } else if (entry.kind == GpuInjectedValue::INJ_FUNC && oldIt->second.funcTarget != entry.funcTarget) {
                schemaChanged = true;
            }
        }
        m_injected[name] = std::move(entry);

        if (schemaChanged) {
            for (auto& [fn, def] : m_funcs) {
                if (def.compiled) {
#ifdef WITH_CUDA
                    if (def.cuMod) { cuModuleUnload(def.cuMod); def.cuMod = nullptr; def.cuKernel = nullptr; }
#endif
                    def.compiled = false;
                }
            }
        }
    }

    bool hasFunction(const std::string& name) const {
        return m_funcs.find(name) != m_funcs.end();
    }

    // Pre-register all @JitToGpu functions in a program so forward GPU-to-GPU calls resolve
    void preRegisterFromProgram(TzdLangParser::ProgramContext* tree) {
        if (!tree) return;
        for (auto* stmt : tree->statement()) {
            if (auto* funStmt = dynamic_cast<TzdLangParser::FunDeclStmtContext*>(stmt)) {
                auto* fdecl = funStmt->functionDeclaration();
                if (isJitToGpuFunction(fdecl)) {
                    registerFunctionDecl(fdecl);
                }
            }
        }
    }

    static bool isJitToGpuFunction(TzdLangParser::FunctionDeclarationContext* fdecl) {
        if (!fdecl || !fdecl->annotationUsage()) return false;
        return fdecl->annotationUsage()->IDENTIFIER()->getText() == "JitToGpu";
    }

    void registerFunctionDecl(TzdLangParser::FunctionDeclarationContext* ctx) {
        if (!ctx) return;
        std::string name = ctx->IDENTIFIER()->getText();
        GpuFunctionDef def;
        def.name = name;
        def.ast = ctx;
        def.sourceFile = g_CurrentInterpreter ? g_CurrentInterpreter->m_currentExecutingFile : "";
        def.startLine = ctx->getStart() ? (int)ctx->getStart()->getLine() : 0;
        def.endLine = ctx->getStop() ? (int)ctx->getStop()->getLine() : 0;

        GpuAstAnalyzer analyzer;
        analyzer.analyze(ctx->block());

        if (ctx->paramList()) {
            const auto& plist = ctx->paramList()->param();
            for (size_t i = 0; i < plist.size(); ++i) {
                auto* p = plist[i];
                std::string pname;
                std::string ptype;
                if (p->typeType()) {
                    ptype = p->typeType()->getText();
                    if (p->IDENTIFIER()) pname = p->IDENTIFIER()->getText();
                    else if (p->children.size() > 0) pname = p->children[0]->getText();
                } else {
                    if (p->IDENTIFIER()) pname = p->IDENTIFIER()->getText();
                    else pname = p->getText();
                }

                // First parameter named `gpu` is the implicit GPU context handle
                if (i == 0 && pname == "gpu" && ptype.empty()) {
                    def.hasGpuCtxParam = true;
                    continue;
                }

                GpuParamSpec ps;
                ps.name = pname;
                ps.tzdType = ptype;
                std::string elem;
                if (isTzdArrayType(ptype, elem)) {
                    ps.isArray = true;
                    ps.cudaElemType = elem;
                } else if (!ptype.empty()) {
                    ps.isArray = false;
                    ps.cudaElemType = mapTzdScalarToCuda(ptype);
                } else {
                    // Infer array vs scalar from AST indexing
                    if (analyzer.indexedIds.count(pname)) {
                        ps.isArray = true;
                        ps.cudaElemType = "double";
                    } else {
                        ps.isArray = false;
                        ps.cudaElemType = "double";
                    }
                }
                def.params.push_back(std::move(ps));
            }
        }

        std::string retStr = ctx->typeType() ? ctx->typeType()->getText() : "";
        if (retStr == "Map" || analyzer.hasMapReturn) {
            def.retKind = GpuRetKind::RET_MAP;
            // Match output float/double precision to input arrays if f32 is used
            std::string mapElem = "double";
            for (const auto& ps : def.params) {
                if (ps.isArray && ps.cudaElemType == "float") { mapElem = "float"; break; }
            }
            def.retCudaType = mapElem;
            for (const auto& k : analyzer.mapKeys) {
                def.mapFields.push_back({k, mapElem});
            }
        } else if (analyzer.hasTupleReturn && analyzer.tupleCount > 0) {
            def.retKind = GpuRetKind::RET_TUPLE;
            def.tupleCount = analyzer.tupleCount;
            std::string inferred = "double";
            for (const auto& ps : def.params) {
                if (ps.isArray && ps.cudaElemType == "float") { inferred = "float"; break; }
            }
            def.retCudaType = inferred;
        } else if (retStr == "void" || (!analyzer.hasReturnExpr && retStr.empty())) {
            def.retKind = GpuRetKind::RET_VOID;
        } else {
            def.retKind = GpuRetKind::RET_SCALAR;
            if (!retStr.empty()) {
                def.retCudaType = mapTzdScalarToCuda(retStr);
            } else {
                std::string inferred = "double";
                for (const auto& ps : def.params) {
                    if (ps.isArray && ps.cudaElemType == "float") { inferred = "float"; break; }
                }
                def.retCudaType = inferred;
            }
        }

        m_funcs[name] = std::move(def);
    }

    // Compile (and strictly validate) a @JitToGpu function + all its GPU device dependencies
    void compileFunction(const std::string& name, bool allowDeferOnMissingInjected = false) {
        auto it = m_funcs.find(name);
        if (it == m_funcs.end()) {
            throw std::runtime_error("GPU 编译错误: 未找到 @JitToGpu 函数 '" + name + "'");
        }
        GpuFunctionDef& root = it->second;
        if (root.compiled) return;

        // 1. Transpile root kernel and recursively discover & transpile all __device__ helpers
        std::vector<std::string> depOrder;
        std::unordered_set<std::string> visited;
        std::unordered_map<std::string, std::string> devCodeMap;

        std::vector<std::string> sharedCpuCalls;
        std::vector<std::string> sharedInjOrder;
        std::unordered_set<std::string> sharedInjSet;
        std::string kernelCode;
        GpuCudaCodegen kernelGen(m_funcs, m_injected, root, true, &sharedCpuCalls, false, &sharedInjOrder, &sharedInjSet, false);
        try {
            kernelCode = kernelGen.generateFunction();
        } catch (const GpuDeferredCompileException&) {
            if (allowDeferOnMissingInjected) return; // Defer until launch() after gpu.inject()
            throw;
        }

        std::vector<std::string> worklist(kernelGen.calledDeps.begin(), kernelGen.calledDeps.end());
        while (!worklist.empty()) {
            std::string depName = worklist.back();
            worklist.pop_back();
            if (visited.count(depName)) continue;
            visited.insert(depName);
            auto dit = m_funcs.find(depName);
            if (dit == m_funcs.end()) {
                throw std::runtime_error("GPU 编译错误: 在 GPU 上下文中找不到函数 '" + depName + "'");
            }
            GpuCudaCodegen devGen(m_funcs, m_injected, dit->second, false, &sharedCpuCalls, false, &sharedInjOrder, &sharedInjSet, false);
            try {
                devCodeMap[depName] = devGen.generateFunction();
            } catch (const GpuDeferredCompileException&) {
                if (allowDeferOnMissingInjected) return;
                throw;
            }
            depOrder.push_back(depName);
            for (const auto& sub : devGen.calledDeps) {
                if (!visited.count(sub)) worklist.push_back(sub);
            }
        }

        root.usedInjected = sharedInjOrder;
        root.usesCpuCall = !sharedCpuCalls.empty();
        root.cpuCallTargets = sharedCpuCalls;
        bool needInjCtx = !sharedInjOrder.empty() && !depOrder.empty();
        if (root.usesCpuCall || needInjCtx || sharedInjOrder.size() != kernelGen.usedInjectedOrder.size()) {
            sharedCpuCalls.clear();
            GpuCudaCodegen kernelGen2(m_funcs, m_injected, root, true, &sharedCpuCalls, root.usesCpuCall, &sharedInjOrder, &sharedInjSet, needInjCtx);
            kernelCode = kernelGen2.generateFunction();
            for (const auto& depName : depOrder) {
                GpuCudaCodegen devGen2(m_funcs, m_injected, m_funcs.at(depName), false, &sharedCpuCalls, root.usesCpuCall, &sharedInjOrder, &sharedInjSet, needInjCtx);
                devCodeMap[depName] = devGen2.generateFunction();
            }
            root.usedInjected = sharedInjOrder;
            root.cpuCallTargets = sharedCpuCalls;
        }

        // Reverse depOrder so callees are declared before callers (plus forward declarations)
        std::stringstream tu;
        // Device print overloads (used by print / out / printf in @JitToGpu)
        tu << "__device__ __forceinline__ void __tzd_print_val(int v) { printf(\"%d\", v); }\n"
           << "__device__ __forceinline__ void __tzd_print_val(unsigned int v) { printf(\"%u\", v); }\n"
           << "__device__ __forceinline__ void __tzd_print_val(long long v) { printf(\"%lld\", v); }\n"
           << "__device__ __forceinline__ void __tzd_print_val(unsigned long long v) { printf(\"%llu\", v); }\n"
           << "__device__ __forceinline__ void __tzd_print_val(float v) { printf(\"%g\", (double)v); }\n"
           << "__device__ __forceinline__ void __tzd_print_val(double v) { printf(\"%g\", v); }\n"
           << "__device__ __forceinline__ void __tzd_print_val(bool v) { printf(\"%s\", v ? \"true\" : \"false\"); }\n"
           << "__device__ __forceinline__ void __tzd_print_val(const char* v) { printf(\"%s\", v ? v : \"null\"); }\n";
        if (needInjCtx) {
            tu << "struct __TzdGpuInjCtx {\n";
            for (const auto& injName : sharedInjOrder) {
                auto iit = m_injected.find(injName);
                if (iit == m_injected.end()) continue;
                const auto& iv = iit->second;
                if (iv.kind == GpuInjectedValue::INJ_SCALAR) {
                    tu << "    double " << injName << ";\n";
                } else if (iv.kind == GpuInjectedValue::INJ_ARRAY) {
                    tu << "    double* __restrict__ " << injName << ";\n";
                } else if (iv.kind == GpuInjectedValue::INJ_OBJECT) {
                    for (const auto& fk : iv.fieldOrder) {
                        const auto& fv = iv.fields.at(fk);
                        if (fv.kind == GpuInjectedValue::INJ_SCALAR) {
                            tu << "    double " << injName << "_" << fk << ";\n";
                        } else if (fv.kind == GpuInjectedValue::INJ_ARRAY) {
                            tu << "    double* __restrict__ " << injName << "_" << fk << ";\n";
                        }
                    }
                }
            }
            tu << "};\n";
        }
        if (root.usesCpuCall) {
            tu << "struct __TzdGpuCpuCallItem { int funcId; int argCount; double args[8]; };\n"
               << "struct __TzdGpuCpuCallCtx { int* count; __TzdGpuCpuCallItem* items; int capacity; };\n"
               << "__device__ __forceinline__ void __tzd_cpu_call(__TzdGpuCpuCallCtx ctx, int funcId, int argc, "
               << "double a0=0, double a1=0, double a2=0, double a3=0, double a4=0, double a5=0, double a6=0, double a7=0) {\n"
               << "    int idx = atomicAdd(ctx.count, 1);\n"
               << "    if (idx < ctx.capacity) {\n"
               << "        ctx.items[idx].funcId = funcId;\n"
               << "        ctx.items[idx].argCount = argc;\n"
               << "        ctx.items[idx].args[0] = a0; ctx.items[idx].args[1] = a1;\n"
               << "        ctx.items[idx].args[2] = a2; ctx.items[idx].args[3] = a3;\n"
               << "        ctx.items[idx].args[4] = a4; ctx.items[idx].args[5] = a5;\n"
               << "        ctx.items[idx].args[6] = a6; ctx.items[idx].args[7] = a7;\n"
               << "    }\n"
               << "}\n";
        }
        // Emit Map / Tuple structs for any __device__ helper returning Map / Tuple
        for (const auto& dn : depOrder) {
            const auto& ddef = m_funcs.at(dn);
            if (ddef.retKind == GpuRetKind::RET_MAP) {
                tu << "struct __TzdGpuMap_" << dn << " {\n";
                for (const auto& mf : ddef.mapFields) {
                    tu << "    " << mf.cudaType << " " << mf.key << ";\n";
                }
                tu << "};\n";
            } else if (ddef.retKind == GpuRetKind::RET_TUPLE) {
                tu << "struct __TzdGpuTuple_" << dn << " {\n";
                for (size_t ti = 0; ti < ddef.tupleCount; ++ti) {
                    tu << "    " << ddef.retCudaType << " _" << ti << ";\n";
                }
                tu << "};\n";
            }
        }
        // Forward declarations for __device__ helpers
        for (const auto& dn : depOrder) {
            const auto& ddef = m_funcs.at(dn);
            if (ddef.retKind == GpuRetKind::RET_MAP) tu << "__device__ __TzdGpuMap_" << dn;
            else if (ddef.retKind == GpuRetKind::RET_TUPLE) tu << "__device__ __TzdGpuTuple_" << dn;
            else if (ddef.retKind == GpuRetKind::RET_SCALAR) tu << "__device__ " << ddef.retCudaType;
            else tu << "__device__ void";
            tu << " __tzd_dev_" << dn << "(";
            bool ffirst = true;
            if (root.usesCpuCall) { tu << "__TzdGpuCpuCallCtx"; ffirst = false; }
            if (needInjCtx) { if (!ffirst) tu << ", "; tu << "__TzdGpuInjCtx"; ffirst = false; }
            for (size_t i = 0; i < ddef.params.size(); ++i) {
                if (!ffirst) tu << ", ";
                ffirst = false;
                if (ddef.params[i].isArray) tu << ddef.params[i].cudaElemType << "*";
                else tu << ddef.params[i].cudaElemType;
            }
            tu << ");\n";
        }
        // Definitions
        for (auto rit = depOrder.rbegin(); rit != depOrder.rend(); ++rit) {
            tu << devCodeMap[*rit] << "\n";
        }
        tu << kernelCode;
        root.cudaSource = tu.str();
        if (m_debugMode) {
            std::fprintf(stderr, "[GPU JIT DEBUG] Compiled kernel '%s':\n%s\n", name.c_str(), root.cudaSource.c_str());
            std::fflush(stderr);
        }

#ifdef WITH_CUDA
        int devCount = 0;
        cudaError_t ce = cudaGetDeviceCount(&devCount);
        if (ce != cudaSuccess || devCount <= 0) {
            throw std::runtime_error("GPU 执行错误: 未检测到可用的 CUDA GPU 设备");
        }
        cudaFree(0); // ensure primary CUDA context is active
        int maj = 0, minn = 0;
        cudaDeviceGetAttribute(&maj, cudaDevAttrComputeCapabilityMajor, 0);
        cudaDeviceGetAttribute(&minn, cudaDevAttrComputeCapabilityMinor, 0);
        char arch[32];
        snprintf(arch, sizeof(arch), "--gpu-architecture=compute_%d%d", maj, minn);

        nvrtcProgram prog;
        std::string fname = name + ".cu";
        nvrtcResult nres = nvrtcCreateProgram(&prog, root.cudaSource.c_str(), fname.c_str(), 0, nullptr, nullptr);
        if (nres != NVRTC_SUCCESS) {
            throw std::runtime_error("GPU 编译错误: nvrtcCreateProgram 失败 (" + std::to_string((int)nres) + ")");
        }
        const char* opts[] = { arch, "--use_fast_math" };
        nres = nvrtcCompileProgram(prog, 2, opts);
        if (nres != NVRTC_SUCCESS) {
            size_t ls = 0; nvrtcGetProgramLogSize(prog, &ls);
            std::string logStr;
            if (ls > 0) {
                std::vector<char> log(ls + 1, 0);
                nvrtcGetProgramLog(prog, log.data());
                logStr = log.data();
            }
            nvrtcDestroyProgram(&prog);
            throw std::runtime_error("GPU NVRTC 编译错误:\n" + logStr + "\n--- Generated CUDA ---\n" + root.cudaSource);
        }
        size_t psz = 0; nvrtcGetPTXSize(prog, &psz);
        std::vector<char> ptx(psz);
        nvrtcGetPTX(prog, ptx.data());
        nvrtcDestroyProgram(&prog);

        CUresult cures = cuModuleLoadData(&root.cuMod, ptx.data());
        if (cures != CUDA_SUCCESS) {
            throw std::runtime_error("GPU 加载错误: cuModuleLoadData 失败 (" + std::to_string((int)cures) + ")");
        }
        std::string kname = "__tzd_kernel_" + name;
        cures = cuModuleGetFunction(&root.cuKernel, root.cuMod, kname.c_str());
        if (cures != CUDA_SUCCESS || !root.cuKernel) {
            throw std::runtime_error("GPU 加载错误: cuModuleGetFunction 失败 (" + kname + ")");
        }
        root.compiled = true;
#else
        throw std::runtime_error("GPU 编译错误: 当前构建未启用 WITH_CUDA 支持");
#endif
    }

    // Compile debug-instrumented variant ONLY when breakpoints are active in this @JitToGpu function
    void compileDebugKernel(const std::string& name, const std::vector<int>& bpLines) {
        auto it = m_funcs.find(name);
        if (it == m_funcs.end()) return;
        GpuFunctionDef& root = it->second;

        std::string key;
        for (int ln : bpLines) key += std::to_string(ln) + ",";
        if (root.debugCuKernel && root.debugBpKey == key) return;

#ifdef WITH_CUDA
        if (root.debugCuMod) {
            cuModuleUnload(root.debugCuMod);
            root.debugCuMod = nullptr;
            root.debugCuKernel = nullptr;
        }
        root.debugLineVarNames.clear();

        std::unordered_set<int> bpSet(bpLines.begin(), bpLines.end());
        std::vector<std::string> depOrder;
        std::unordered_set<std::string> visited;
        std::unordered_map<std::string, std::string> devCodeMap;
        std::vector<std::string> sharedCpuCalls;
        std::vector<std::string> sharedInjOrder;
        std::unordered_set<std::string> sharedInjSet;

        GpuCudaCodegen kernelGen(m_funcs, m_injected, root, true, &sharedCpuCalls, false, &sharedInjOrder, &sharedInjSet, false, &bpSet, true, &root.debugLineVarNames);
        std::string kernelCode = kernelGen.generateFunction();

        std::vector<std::string> worklist(kernelGen.calledDeps.begin(), kernelGen.calledDeps.end());
        while (!worklist.empty()) {
            std::string depName = worklist.back();
            worklist.pop_back();
            if (visited.count(depName)) continue;
            visited.insert(depName);
            auto dit = m_funcs.find(depName);
            if (dit == m_funcs.end()) continue;
            GpuCudaCodegen devGen(m_funcs, m_injected, dit->second, false, &sharedCpuCalls, false, &sharedInjOrder, &sharedInjSet, false, &bpSet, true, &root.debugLineVarNames);
            devCodeMap[depName] = devGen.generateFunction();
            depOrder.push_back(depName);
            for (const auto& sub : devGen.calledDeps) {
                if (!visited.count(sub)) worklist.push_back(sub);
            }
        }

        root.debugUsedInjected = sharedInjOrder;
        root.debugUsesCpuCall = !sharedCpuCalls.empty();
        root.debugCpuCallTargets = sharedCpuCalls;
        bool needInjCtx = !sharedInjOrder.empty() && !depOrder.empty();
        if (root.debugUsesCpuCall || needInjCtx || sharedInjOrder.size() != kernelGen.usedInjectedOrder.size()) {
            sharedCpuCalls.clear();
            root.debugLineVarNames.clear();
            GpuCudaCodegen kernelGen2(m_funcs, m_injected, root, true, &sharedCpuCalls, root.debugUsesCpuCall, &sharedInjOrder, &sharedInjSet, needInjCtx, &bpSet, true, &root.debugLineVarNames);
            kernelCode = kernelGen2.generateFunction();
            for (const auto& depName : depOrder) {
                GpuCudaCodegen devGen2(m_funcs, m_injected, m_funcs.at(depName), false, &sharedCpuCalls, root.debugUsesCpuCall, &sharedInjOrder, &sharedInjSet, needInjCtx, &bpSet, true, &root.debugLineVarNames);
                devCodeMap[depName] = devGen2.generateFunction();
            }
            root.debugUsedInjected = sharedInjOrder;
            root.debugCpuCallTargets = sharedCpuCalls;
        }

        std::stringstream tu;
        tu << "__device__ __forceinline__ void __tzd_print_val(int v) { printf(\"%d\", v); }\n"
           << "__device__ __forceinline__ void __tzd_print_val(unsigned int v) { printf(\"%u\", v); }\n"
           << "__device__ __forceinline__ void __tzd_print_val(long long v) { printf(\"%lld\", v); }\n"
           << "__device__ __forceinline__ void __tzd_print_val(unsigned long long v) { printf(\"%llu\", v); }\n"
           << "__device__ __forceinline__ void __tzd_print_val(float v) { printf(\"%g\", (double)v); }\n"
           << "__device__ __forceinline__ void __tzd_print_val(double v) { printf(\"%g\", v); }\n"
           << "__device__ __forceinline__ void __tzd_print_val(bool v) { printf(\"%s\", v ? \"true\" : \"false\"); }\n"
           << "__device__ __forceinline__ void __tzd_print_val(const char* v) { printf(\"%s\", v ? v : \"null\"); }\n"
           << "struct __TzdGpuDbgHit { int hit; int line; int tid; int varCount; double vals[16]; };\n";
        if (needInjCtx) {
            tu << "struct __TzdGpuInjCtx {\n";
            for (const auto& injName : sharedInjOrder) {
                auto iit = m_injected.find(injName);
                if (iit == m_injected.end()) continue;
                const auto& iv = iit->second;
                if (iv.kind == GpuInjectedValue::INJ_SCALAR) tu << "    double " << injName << ";\n";
                else if (iv.kind == GpuInjectedValue::INJ_ARRAY) tu << "    double* __restrict__ " << injName << ";\n";
                else if (iv.kind == GpuInjectedValue::INJ_OBJECT) {
                    for (const auto& fk : iv.fieldOrder) {
                        const auto& fv = iv.fields.at(fk);
                        if (fv.kind == GpuInjectedValue::INJ_SCALAR) tu << "    double " << injName << "_" << fk << ";\n";
                        else if (fv.kind == GpuInjectedValue::INJ_ARRAY) tu << "    double* __restrict__ " << injName << "_" << fk << ";\n";
                    }
                }
            }
            tu << "};\n";
        }
        if (root.debugUsesCpuCall) {
            tu << "struct __TzdGpuCpuCallItem { int funcId; int argCount; double args[8]; };\n"
               << "struct __TzdGpuCpuCallCtx { int* count; __TzdGpuCpuCallItem* items; int capacity; };\n"
               << "__device__ __forceinline__ void __tzd_cpu_call(__TzdGpuCpuCallCtx ctx, int funcId, int argc, "
               << "double a0=0, double a1=0, double a2=0, double a3=0, double a4=0, double a5=0, double a6=0, double a7=0) {\n"
               << "    int idx = atomicAdd(ctx.count, 1);\n"
               << "    if (idx < ctx.capacity) {\n"
               << "        ctx.items[idx].funcId = funcId; ctx.items[idx].argCount = argc;\n"
               << "        ctx.items[idx].args[0] = a0; ctx.items[idx].args[1] = a1;\n"
               << "        ctx.items[idx].args[2] = a2; ctx.items[idx].args[3] = a3;\n"
               << "        ctx.items[idx].args[4] = a4; ctx.items[idx].args[5] = a5;\n"
               << "        ctx.items[idx].args[6] = a6; ctx.items[idx].args[7] = a7;\n"
               << "    }\n"
               << "}\n";
        }
        for (const auto& dn : depOrder) {
            const auto& ddef = m_funcs.at(dn);
            if (ddef.retKind == GpuRetKind::RET_MAP) {
                tu << "struct __TzdGpuMap_" << dn << " {\n";
                for (const auto& mf : ddef.mapFields) tu << "    " << mf.cudaType << " " << mf.key << ";\n";
                tu << "};\n";
            } else if (ddef.retKind == GpuRetKind::RET_TUPLE) {
                tu << "struct __TzdGpuTuple_" << dn << " {\n";
                for (size_t ti = 0; ti < ddef.tupleCount; ++ti) tu << "    " << ddef.retCudaType << " _" << ti << ";\n";
                tu << "};\n";
            }
        }
        for (const auto& dn : depOrder) {
            const auto& ddef = m_funcs.at(dn);
            if (ddef.retKind == GpuRetKind::RET_MAP) tu << "__device__ __TzdGpuMap_" << dn;
            else if (ddef.retKind == GpuRetKind::RET_TUPLE) tu << "__device__ __TzdGpuTuple_" << dn;
            else if (ddef.retKind == GpuRetKind::RET_SCALAR) tu << "__device__ " << ddef.retCudaType;
            else tu << "__device__ void";
            tu << " __tzd_dev_" << dn << "(";
            bool ffirst = true;
            if (root.debugUsesCpuCall) { tu << "__TzdGpuCpuCallCtx"; ffirst = false; }
            if (needInjCtx) { if (!ffirst) tu << ", "; tu << "__TzdGpuInjCtx"; ffirst = false; }
            if (!ffirst) tu << ", ";
            tu << "__TzdGpuDbgHit*";
            for (size_t i = 0; i < ddef.params.size(); ++i) {
                tu << ", " << (ddef.params[i].isArray ? (ddef.params[i].cudaElemType + "*") : ddef.params[i].cudaElemType);
            }
            tu << ");\n";
        }
        for (auto rit = depOrder.rbegin(); rit != depOrder.rend(); ++rit) tu << devCodeMap[*rit] << "\n";
        tu << kernelCode;
        std::string dbgSrc = tu.str();

        cudaFree(0);
        int maj = 0, minn = 0;
        cudaDeviceGetAttribute(&maj, cudaDevAttrComputeCapabilityMajor, 0);
        cudaDeviceGetAttribute(&minn, cudaDevAttrComputeCapabilityMinor, 0);
        char arch[32];
        snprintf(arch, sizeof(arch), "--gpu-architecture=compute_%d%d", maj, minn);
        nvrtcProgram prog;
        std::string fname = name + "_dbg.cu";
        if (nvrtcCreateProgram(&prog, dbgSrc.c_str(), fname.c_str(), 0, nullptr, nullptr) != NVRTC_SUCCESS) {
            throw std::runtime_error("GPU 调试编译错误: nvrtcCreateProgram 失败");
        }
        const char* opts[] = { arch, "--use_fast_math" };
        if (nvrtcCompileProgram(prog, 2, opts) != NVRTC_SUCCESS) {
            size_t ls = 0; nvrtcGetProgramLogSize(prog, &ls);
            std::vector<char> log(ls + 1, 0);
            if (ls > 0) nvrtcGetProgramLog(prog, log.data());
            nvrtcDestroyProgram(&prog);
            throw std::runtime_error("GPU 调试 NVRTC 编译错误:\n" + std::string(log.data()));
        }
        size_t psz = 0; nvrtcGetPTXSize(prog, &psz);
        std::vector<char> ptx(psz);
        nvrtcGetPTX(prog, ptx.data());
        nvrtcDestroyProgram(&prog);

        if (cuModuleLoadData(&root.debugCuMod, ptx.data()) != CUDA_SUCCESS) {
            throw std::runtime_error("GPU 调试加载错误: cuModuleLoadData 失败");
        }
        std::string kname = "__tzd_kernel_" + name;
        if (cuModuleGetFunction(&root.debugCuKernel, root.debugCuMod, kname.c_str()) != CUDA_SUCCESS || !root.debugCuKernel) {
            throw std::runtime_error("GPU 调试加载错误: cuModuleGetFunction 失败");
        }
        root.debugBpKey = key;
#endif
    }

    // Launch a compiled @JitToGpu kernel from CPU
    TzdValue launch(const std::string& name, const std::vector<TzdValue>& args,
                    int64_t gridDimX = 0, int64_t blockDimX = 0, bool explicitLaunch = false) {
        tzd_policy::enforceFeature(tzd_policy::POLICY_GPU_JIT, "@JitToGpu GPU JIT");
        auto it = m_funcs.find(name);
        if (it == m_funcs.end()) {
            throw std::runtime_error("GPU 调用错误: 未找到 @JitToGpu 函数 '" + name + "'");
        }
        GpuFunctionDef& def = it->second;
        if (!def.compiled) compileFunction(name);

        if (args.size() != def.params.size()) {
            throw std::runtime_error("GPU 调用错误: 函数 '" + name + "' 期望 " +
                std::to_string(def.params.size()) + " 个参数，但传入了 " + std::to_string(args.size()) + " 个");
        }

#ifdef WITH_CUDA
        // Determine element count N from array arguments
        int64_t arrayLen = -1;
        for (size_t i = 0; i < def.params.size(); ++i) {
            if (def.params[i].isArray) {
                int64_t len = 0;
                if (args[i].type == TzdValue::ARRAY) {
                    len = args[i].isNativeDoubleArr ? (int64_t)args[i].nativeArr.size() : (int64_t)args[i].arrVal.size();
                } else {
                    throw std::runtime_error("GPU 调用错误: 参数 '" + def.params[i].name + "' 期望数组类型");
                }
                if (arrayLen < 0 || len < arrayLen) arrayLen = len;
            }
        }

        unsigned int block = (blockDimX > 0) ? (unsigned int)blockDimX : 256;
        unsigned int grid = 1;
        int64_t nElems = 1;

        if (explicitLaunch && gridDimX > 0) {
            grid = (unsigned int)gridDimX;
            int64_t totalThreads = (int64_t)grid * (int64_t)block;
            nElems = (arrayLen >= 0) ? (std::min)(arrayLen, totalThreads) : totalThreads;
        } else {
            if (arrayLen >= 0) {
                nElems = arrayLen;
                if (nElems == 0) {
                    if (def.retKind == GpuRetKind::RET_MAP) {
                        std::unordered_map<std::string, TzdValue> emptyMap;
                        for (const auto& mf : def.mapFields) {
                            TzdValue arr; arr.type = TzdValue::ARRAY; arr.isNativeDoubleArr = true;
                            emptyMap[mf.key] = std::move(arr);
                        }
                        return TzdValue(emptyMap);
                    }
                    if (def.retKind == GpuRetKind::RET_TUPLE) {
                        std::vector<TzdValue> emptyTup(def.tupleCount);
                        for (size_t ti = 0; ti < def.tupleCount; ++ti) {
                            emptyTup[ti].type = TzdValue::ARRAY;
                            emptyTup[ti].isNativeDoubleArr = true;
                        }
                        return TzdValue(emptyTup);
                    }
                    if (def.retKind == GpuRetKind::RET_SCALAR) {
                        TzdValue arr; arr.type = TzdValue::ARRAY; arr.isNativeDoubleArr = true;
                        return arr;
                    }
                    return TzdValue();
                }
                if (blockDimX <= 0) block = (nElems < 256) ? (unsigned int)nElems : 256;
                grid = (unsigned int)((nElems + block - 1) / block);
            } else {
                nElems = 1;
                block = 1;
                grid = 1;
            }
        }

        // Allocate device buffers (pooled!) & marshal arguments (zero-malloc scalar slots)
        struct DevBuf {
            void* ptr = nullptr;
            size_t bytes = 0;
            size_t cap = 0;
            std::string elemType;
        };
        struct PooledItem {
            void* ptr = nullptr;
            size_t cap = 0;
        };
        union ScalarSlot {
            double d;
            float f;
            int i;
            long long ll;
            bool b;
            void* p;
        };
        std::vector<DevBuf> inputDevBufs(def.params.size());
        std::vector<PooledItem> injDevBufs;
        std::vector<DevBuf> outDevBufs;
        ScalarSlot fixedSlots[64];
        std::vector<ScalarSlot> extraSlots;
        size_t slotIdx = 0;
        auto allocScalarSlot = [&]() -> ScalarSlot* {
            if (slotIdx < 64) return &fixedSlots[slotIdx++];
            extraSlots.emplace_back();
            return &extraSlots.back();
        };
        std::vector<void*> kernelParams;
        kernelParams.reserve(def.params.size() + 24);

        auto acquireDevBuf = [&](size_t needed, size_t& outCap) -> void* {
            for (size_t pi = 0; pi < m_devPool.size(); ++pi) {
                if (m_devPool[pi].cap >= needed && m_devPool[pi].cap <= needed * 4 + 4096) {
                    void* p = m_devPool[pi].ptr;
                    outCap = m_devPool[pi].cap;
                    m_devPool[pi] = m_devPool.back();
                    m_devPool.pop_back();
                    return p;
                }
            }
            void* dptr = nullptr;
            if (cudaMalloc(&dptr, needed) != cudaSuccess) {
                throw std::runtime_error("GPU 内存错误: cudaMalloc 分配缓冲区失败 (" + std::to_string(needed) + " bytes)");
            }
            outCap = needed;
            return dptr;
        };
        auto releaseDevBuf = [&](void* ptr, size_t cap) {
            if (!ptr) return;
            if (m_devPool.size() < 64) {
                m_devPool.push_back({ptr, cap});
            } else {
                cudaFree(ptr);
            }
        };

        auto cleanup = [&]() {
            for (auto& db : inputDevBufs) {
                if (db.ptr) { releaseDevBuf(db.ptr, db.cap); db.ptr = nullptr; }
            }
            for (auto& ip : injDevBufs) {
                if (ip.ptr) releaseDevBuf(ip.ptr, ip.cap);
            }
            injDevBufs.clear();
            for (auto& ob : outDevBufs) {
                if (ob.ptr) { releaseDevBuf(ob.ptr, ob.cap); ob.ptr = nullptr; }
            }
        };

        thread_local std::vector<float> tlFloat;
        thread_local std::vector<double> tlDouble;
        thread_local std::vector<int> tlInt;
        thread_local std::vector<long long> tlLL;
        thread_local std::vector<uint8_t> tlU8;

        auto tLaunchStart = m_debugMode ? std::chrono::high_resolution_clock::now() : std::chrono::high_resolution_clock::time_point{};

        try {
            for (size_t i = 0; i < def.params.size(); ++i) {
                const auto& ps = def.params[i];
                const TzdValue& av = args[i];
                if (ps.isArray) {
                    size_t count = av.isNativeDoubleArr ? av.nativeArr.size() : av.arrVal.size();
                    size_t elemSz = (ps.cudaElemType == "float" || ps.cudaElemType == "int") ? 4 :
                                    (ps.cudaElemType == "bool" ? 1 : 8);
                    size_t bytes = (std::max)((size_t)1, count) * elemSz;
                    size_t cap = 0;
                    void* dptr = acquireDevBuf(bytes, cap);
                    inputDevBufs[i] = {dptr, bytes, cap, ps.cudaElemType};

                    if (count > 0) {
                        if (ps.cudaElemType == "float") {
                            tlFloat.resize(count);
                            if (av.isNativeDoubleArr) {
                                for (size_t j = 0; j < count; ++j) tlFloat[j] = (float)av.nativeArr[j];
                            } else {
                                for (size_t j = 0; j < count; ++j) tlFloat[j] = (float)TzdInterpreter::getAsDoubleInternal(av.arrVal[j]);
                            }
                            cudaMemcpy(dptr, tlFloat.data(), count * sizeof(float), cudaMemcpyHostToDevice);
                        } else if (ps.cudaElemType == "double") {
                            if (av.isNativeDoubleArr) {
                                cudaMemcpy(dptr, av.nativeArr.data(), count * sizeof(double), cudaMemcpyHostToDevice);
                            } else {
                                tlDouble.resize(count);
                                for (size_t j = 0; j < count; ++j) tlDouble[j] = TzdInterpreter::getAsDoubleInternal(av.arrVal[j]);
                                cudaMemcpy(dptr, tlDouble.data(), count * sizeof(double), cudaMemcpyHostToDevice);
                            }
                        } else if (ps.cudaElemType == "int") {
                            tlInt.resize(count);
                            if (av.isNativeDoubleArr) {
                                for (size_t j = 0; j < count; ++j) tlInt[j] = (int)av.nativeArr[j];
                            } else {
                                for (size_t j = 0; j < count; ++j) tlInt[j] = (int)TzdInterpreter::getAsInt64Internal(av.arrVal[j]);
                            }
                            cudaMemcpy(dptr, tlInt.data(), count * sizeof(int), cudaMemcpyHostToDevice);
                        } else {
                            tlLL.resize(count);
                            if (av.isNativeDoubleArr) {
                                for (size_t j = 0; j < count; ++j) tlLL[j] = (long long)av.nativeArr[j];
                            } else {
                                for (size_t j = 0; j < count; ++j) tlLL[j] = (long long)TzdInterpreter::getAsInt64Internal(av.arrVal[j]);
                            }
                            cudaMemcpy(dptr, tlLL.data(), count * sizeof(long long), cudaMemcpyHostToDevice);
                        }
                    }
                    kernelParams.push_back(&inputDevBufs[i].ptr);
                } else {
                    ScalarSlot* s = allocScalarSlot();
                    if (ps.cudaElemType == "float") {
                        s->f = (float)TzdInterpreter::getAsDoubleInternal(av);
                        kernelParams.push_back(&s->f);
                    } else if (ps.cudaElemType == "int") {
                        s->i = (int)TzdInterpreter::getAsInt64Internal(av);
                        kernelParams.push_back(&s->i);
                    } else if (ps.cudaElemType == "long long") {
                        s->ll = (long long)TzdInterpreter::getAsInt64Internal(av);
                        kernelParams.push_back(&s->ll);
                    } else if (ps.cudaElemType == "bool") {
                        s->b = TzdInterpreter::isTruthy(av);
                        kernelParams.push_back(&s->b);
                    } else {
                        s->d = TzdInterpreter::getAsDoubleInternal(av);
                        kernelParams.push_back(&s->d);
                    }
                }
            }

            // Marshal injected gpu.* values & objects
            auto pushInjectedField = [&](const GpuInjectedValue& iv) {
                if (iv.kind == GpuInjectedValue::INJ_SCALAR) {
                    ScalarSlot* s = allocScalarSlot();
                    s->d = iv.dVal;
                    kernelParams.push_back(&s->d);
                } else if (iv.kind == GpuInjectedValue::INJ_ARRAY) {
                    size_t bytes = (std::max)((size_t)1, iv.arrVal.size()) * sizeof(double);
                    size_t cap = 0;
                    void* dptr = acquireDevBuf(bytes, cap);
                    injDevBufs.push_back({dptr, cap});
                    if (!iv.arrVal.empty()) {
                        cudaMemcpy(dptr, iv.arrVal.data(), iv.arrVal.size() * sizeof(double), cudaMemcpyHostToDevice);
                    }
                    ScalarSlot* s = allocScalarSlot();
                    s->p = dptr;
                    kernelParams.push_back(&s->p);
                }
            };
            for (const auto& injName : def.usedInjected) {
                auto iit = m_injected.find(injName);
                if (iit == m_injected.end()) {
                    throw std::runtime_error("GPU 调用错误: gpu." + injName + " 尚未通过 gpu.inject() 注入");
                }
                const auto& iv = iit->second;
                if (iv.kind == GpuInjectedValue::INJ_OBJECT) {
                    for (const auto& fk : iv.fieldOrder) {
                        pushInjectedField(iv.fields.at(fk));
                    }
                } else {
                    pushInjectedField(iv);
                }
            }

            // Allocate output buffers (pooled!)
            if (def.retKind == GpuRetKind::RET_MAP) {
                outDevBufs.resize(def.mapFields.size());
                for (size_t k = 0; k < def.mapFields.size(); ++k) {
                    size_t elemSz = (def.mapFields[k].cudaType == "float") ? sizeof(float) : sizeof(double);
                    size_t bytes = (size_t)nElems * elemSz;
                    size_t cap = 0;
                    void* dptr = acquireDevBuf(bytes, cap);
                    outDevBufs[k] = {dptr, bytes, cap, def.mapFields[k].cudaType};
                    kernelParams.push_back(&outDevBufs[k].ptr);
                }
            } else if (def.retKind == GpuRetKind::RET_TUPLE) {
                outDevBufs.resize(def.tupleCount);
                size_t elemSz = (def.retCudaType == "float" || def.retCudaType == "int") ? 4 :
                                (def.retCudaType == "bool" ? 1 : 8);
                size_t bytes = (size_t)nElems * elemSz;
                for (size_t k = 0; k < def.tupleCount; ++k) {
                    size_t cap = 0;
                    void* dptr = acquireDevBuf(bytes, cap);
                    outDevBufs[k] = {dptr, bytes, cap, def.retCudaType};
                    kernelParams.push_back(&outDevBufs[k].ptr);
                }
            } else if (def.retKind == GpuRetKind::RET_SCALAR) {
                outDevBufs.resize(1);
                size_t elemSz = (def.retCudaType == "float" || def.retCudaType == "int") ? 4 :
                                (def.retCudaType == "bool" ? 1 : 8);
                size_t bytes = (size_t)nElems * elemSz;
                size_t cap = 0;
                void* dptr = acquireDevBuf(bytes, cap);
                outDevBufs[0] = {dptr, bytes, cap, def.retCudaType};
                kernelParams.push_back(&outDevBufs[0].ptr);
            }

            struct HostGpuCpuCallItem { int funcId; int argCount; double args[8]; };
            struct HostGpuDbgHit { int hit; int line; int tid; int varCount; double vals[16]; };

            // Zero-overhead check: only instrument/activate GPU breakpoints when debugger is active AND breakpoints fall in this kernel
            bool hasGpuBps = false;
            std::vector<int> activeBpLines;
            std::string dbgSrcFile;
            if (TzdDebugger::g_DebugActive && TzdDebugger::hasAnyBreakpoints()) {
                dbgSrcFile = !def.sourceFile.empty() ? def.sourceFile :
                    (g_CurrentInterpreter ? g_CurrentInterpreter->m_currentExecutingFile : "");
                activeBpLines = TzdDebugger::getBreakpointsInRange(dbgSrcFile, def.startLine, def.endLine);
                if (!activeBpLines.empty()) {
                    hasGpuBps = true;
                    compileDebugKernel(name, activeBpLines);
                }
            }

            int* d_cpuCallCount = nullptr;
            HostGpuCpuCallItem* d_cpuCallItems = nullptr;
            int cpuCallCap = 0;
            const bool activeUsesCpuCall = hasGpuBps ? def.debugUsesCpuCall : def.usesCpuCall;
            const auto& activeCpuTargets = hasGpuBps ? def.debugCpuCallTargets : def.cpuCallTargets;
            if (activeUsesCpuCall) {
                cpuCallCap = (int)(std::max)((int64_t)1024, nElems * 4);
                size_t cntCap = 0, itemsCap = 0;
                d_cpuCallCount = (int*)acquireDevBuf(sizeof(int), cntCap);
                injDevBufs.push_back({d_cpuCallCount, cntCap});
                d_cpuCallItems = (HostGpuCpuCallItem*)acquireDevBuf((size_t)cpuCallCap * sizeof(HostGpuCpuCallItem), itemsCap);
                injDevBufs.push_back({d_cpuCallItems, itemsCap});
                cudaMemset(d_cpuCallCount, 0, sizeof(int));
                kernelParams.push_back(&d_cpuCallCount);
                kernelParams.push_back(&d_cpuCallItems);
                kernelParams.push_back(&cpuCallCap);
            }

            HostGpuDbgHit* d_dbgHit = nullptr;
            if (hasGpuBps) {
                size_t dbgCap = 0;
                d_dbgHit = (HostGpuDbgHit*)acquireDevBuf(sizeof(HostGpuDbgHit), dbgCap);
                injDevBufs.push_back({d_dbgHit, dbgCap});
                cudaMemset(d_dbgHit, 0, sizeof(HostGpuDbgHit));
                kernelParams.push_back(&d_dbgHit);
            }

            long long nArg = nElems;
            kernelParams.push_back(&nArg);

            CUfunction launchFn = (hasGpuBps && def.debugCuKernel) ? def.debugCuKernel : def.cuKernel;
            CUresult lres = cuLaunchKernel(
                launchFn,
                grid, 1, 1,
                block, 1, 1,
                0, nullptr,
                kernelParams.data(), nullptr
            );
            if (lres != CUDA_SUCCESS) {
                throw std::runtime_error("GPU 执行错误 [" + name + " <<<grid:" + std::to_string(grid) + ", block:" + std::to_string(block) + ">>>]: cuLaunchKernel 失败 (" + std::to_string((int)lres) + ")");
            }
            cudaError_t sres = cudaDeviceSynchronize();
            if (sres != cudaSuccess) {
                throw std::runtime_error("GPU 执行错误 [" + name + " <<<grid:" + std::to_string(grid) + ", block:" + std::to_string(block) + ">>>]: " + std::string(cudaGetErrorName(sres)) + " - " + std::string(cudaGetErrorString(sres)));
            }
            fflush(stdout);

            if (hasGpuBps && d_dbgHit) {
                HostGpuDbgHit hostDbg{};
                cudaMemcpy(&hostDbg, d_dbgHit, sizeof(HostGpuDbgHit), cudaMemcpyDeviceToHost);
                if (hostDbg.hit != 0 && g_CurrentInterpreter) {
                    std::unordered_map<std::string, TzdValue> gpuLocals;
                    gpuLocals["_gpu_tid"] = TzdValue((int64_t)hostDbg.tid);
                    auto vnit = def.debugLineVarNames.find(hostDbg.line);
                    if (vnit != def.debugLineVarNames.end()) {
                        int vc = (std::min)(hostDbg.varCount, (int)vnit->second.size());
                        for (int vi = 0; vi < vc && vi < 16; ++vi) {
                            gpuLocals[vnit->second[(size_t)vi]] = TzdValue(hostDbg.vals[vi]);
                        }
                    }
                    TzdDebugger::suspendAtGpuBreakpoint(g_CurrentInterpreter, dbgSrcFile, hostDbg.line, name + " [GPU]", gpuLocals);
                }
            }

            int hostCallCount = 0;
            if (activeUsesCpuCall && d_cpuCallCount) {
                cudaMemcpy(&hostCallCount, d_cpuCallCount, sizeof(int), cudaMemcpyDeviceToHost);
                if (hostCallCount > 0 && g_CurrentInterpreter) {
                    int nRead = (std::min)(hostCallCount, cpuCallCap);
                    std::vector<HostGpuCpuCallItem> hostItems((size_t)nRead);
                    cudaMemcpy(hostItems.data(), d_cpuCallItems, (size_t)nRead * sizeof(HostGpuCpuCallItem), cudaMemcpyDeviceToHost);
                    for (int ci = 0; ci < nRead; ++ci) {
                        const auto& item = hostItems[(size_t)ci];
                        if (item.funcId < 0 || item.funcId >= (int)activeCpuTargets.size()) continue;
                        const std::string& targetName = activeCpuTargets[(size_t)item.funcId];
                        if (m_debugMode) {
                            std::fprintf(stderr, "[GPU JIT DEBUG] CPU callback '%s' (argc=%d)\n", targetName.c_str(), item.argCount);
                        }
                        TzdValue fnVal;
                        bool found = false;
                        for (auto sit = g_CurrentInterpreter->scopes.rbegin(); sit != g_CurrentInterpreter->scopes.rend(); ++sit) {
                            auto fit = sit->find(targetName);
                            if (fit != sit->end() && (fit->second.type == TzdValue::FUNCTION || fit->second.type == TzdValue::NATIVE_FUNCTION)) {
                                fnVal = fit->second;
                                found = true;
                                break;
                            }
                        }
                        if (!found) {
                            throw std::runtime_error("GPU->CPU 调用错误: 在当前 CPU 上下文中找不到函数 '" + targetName + "'");
                        }
                        int ac = (std::max)(0, (std::min)(item.argCount, 8));
                        std::vector<TzdValue> cbArgs((size_t)ac);
                        for (int ai = 0; ai < ac; ++ai) {
                            cbArgs[(size_t)ai] = TzdValue(item.args[ai]);
                        }
                        g_CurrentInterpreter->callFunction(fnVal, cbArgs);
                    }
                }
            }

            // Copy results back to host
            TzdValue retVal;
            auto copyDeviceToNativeArray = [&](const DevBuf& ob) -> TzdValue {
                TzdValue arr;
                arr.type = TzdValue::ARRAY;
                arr.isNativeDoubleArr = true;
                arr.nativeArr.resize((size_t)nElems);
                if (ob.elemType == "float") {
                    tlFloat.resize((size_t)nElems);
                    cudaMemcpy(tlFloat.data(), ob.ptr, (size_t)nElems * sizeof(float), cudaMemcpyDeviceToHost);
                    for (int64_t j = 0; j < nElems; ++j) arr.nativeArr[(size_t)j] = (double)tlFloat[(size_t)j];
                } else if (ob.elemType == "double") {
                    cudaMemcpy(arr.nativeArr.data(), ob.ptr, (size_t)nElems * sizeof(double), cudaMemcpyDeviceToHost);
                } else if (ob.elemType == "int") {
                    tlInt.resize((size_t)nElems);
                    cudaMemcpy(tlInt.data(), ob.ptr, (size_t)nElems * sizeof(int), cudaMemcpyDeviceToHost);
                    for (int64_t j = 0; j < nElems; ++j) arr.nativeArr[(size_t)j] = (double)tlInt[(size_t)j];
                } else if (ob.elemType == "bool") {
                    tlU8.resize((size_t)nElems);
                    cudaMemcpy(tlU8.data(), ob.ptr, (size_t)nElems, cudaMemcpyDeviceToHost);
                    arr.isNativeDoubleArr = false;
                    arr.nativeArr.clear();
                    arr.arrVal.resize((size_t)nElems);
                    for (int64_t j = 0; j < nElems; ++j) arr.arrVal[(size_t)j] = TzdValue(tlU8[(size_t)j] != 0);
                    return arr;
                } else {
                    tlLL.resize((size_t)nElems);
                    cudaMemcpy(tlLL.data(), ob.ptr, (size_t)nElems * sizeof(long long), cudaMemcpyDeviceToHost);
                    for (int64_t j = 0; j < nElems; ++j) arr.nativeArr[(size_t)j] = (double)tlLL[(size_t)j];
                }
                arr.syncFastBuf();
                return arr;
            };

            if (def.retKind == GpuRetKind::RET_MAP) {
                std::unordered_map<std::string, TzdValue> mapOut;
                for (size_t k = 0; k < def.mapFields.size(); ++k) {
                    mapOut[def.mapFields[k].key] = copyDeviceToNativeArray(outDevBufs[k]);
                }
                retVal = TzdValue(mapOut);
            } else if (def.retKind == GpuRetKind::RET_TUPLE) {
                std::vector<TzdValue> tupOut(def.tupleCount);
                for (size_t k = 0; k < def.tupleCount; ++k) {
                    tupOut[k] = copyDeviceToNativeArray(outDevBufs[k]);
                }
                retVal = TzdValue(tupOut);
            } else if (def.retKind == GpuRetKind::RET_SCALAR) {
                retVal = copyDeviceToNativeArray(outDevBufs[0]);
            }

            if (m_debugMode) {
                double ms = std::chrono::duration<double, std::milli>(std::chrono::high_resolution_clock::now() - tLaunchStart).count();
                std::fprintf(stderr, "[GPU JIT DEBUG] Launch '%s' <<<%u, %u>>> nElems=%lld cpuCalls=%d elapsed=%.3fms (pool=%zu)\n",
                             name.c_str(), grid, block, (long long)nElems, hostCallCount, ms, m_devPool.size());
                std::fflush(stderr);
            }

            cleanup();
            return retVal;
        } catch (...) {
            cleanup();
            throw;
        }
#else
        throw std::runtime_error("GPU 执行错误: 当前构建未启用 WITH_CUDA 支持");
#endif
    }

private:
    struct PooledDevBuf {
        void* ptr = nullptr;
        size_t cap = 0;
    };
    std::unordered_map<std::string, GpuFunctionDef> m_funcs;
    std::unordered_map<std::string, GpuInjectedValue> m_injected;
    std::vector<PooledDevBuf> m_devPool;
    bool m_debugMode = false;
};

} // namespace tzd_gpu
