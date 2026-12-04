#pragma once
// 1. ??????? (C++ Standard Library)
#include <map>
#include <unordered_map>
#include <unordered_set>
#include <string>
#include <memory>
#include <any>

#include "llvm/Support/Compiler.h"
#include "llvm/IR/Type.h"
#include "llvm/IR/LLVMContext.h"
#include "llvm/IR/Module.h"
#include "llvm/IR/IRBuilder.h"
#include "llvm/IR/GlobalVariable.h"

#include "llvm/ExecutionEngine/Orc/LLJIT.h"
#include "llvm/ExecutionEngine/Orc/ThreadSafeModule.h"

#include "TzdLangBaseVisitor.h"
#include "TzdOop.h"

// Forward declaration to break circular include dependency
// (TzdOop.h includes TzdInterpreter.h which includes TzdJit.h which includes TzdOop.h)
class TzdClassDef;

struct TzdJitConfig {
    int optLevel = 3;                  // 0 = Off/Debug, 1 = Basic, 2 = Standard, 3 = Aggressive (Default)
    int inlineThreshold = 500;         // Inlining threshold (0 = disable, 250 = default, 500 = aggressive)
    bool enableAstInlining = true;     // AST-level small function inlining
    bool enableMathIntrinsics = true;  // Direct LLVM math intrinsics
    bool enableLoopUnroll = true;      // Loop unrolling for O2/O3
    bool enableFastMath = false;     // Strict IEEE 754 by default; opt-in for reassoc/nsz/contract
    bool enableJitDebug = false;       // JIT debugging interface / safepoints
    int maxInlineDepth = 8;            // Max nested inlining depth
    int maxInlineStmts = 60;           // Max statements in inlined function
};

struct JittedFunctionInfo {
    std::string name;
    std::string internalName;
    std::string functionName;
    std::string internalSymbolName;
    void* entryAddress = nullptr;
    void* workerAddress = nullptr;
    void* nativeWorkerAddress = nullptr;
    void* nativeAddress = nullptr;
    int optLevel = 2;
    int paramCount = 0;
    size_t irInstructionCount = 0;
    std::string irDump;
    std::string llvmIR;
    bool inlined = false;
    bool isInlined = false;
};

struct TzdCpuProfile {
    std::string cpuName = "generic";
    uint32_t osPageSize = 4096;
    uint32_t cacheLineBytes = 64;
    uint32_t l1dSizeKB = 32;
    uint32_t l2SizeKB = 256;
    uint32_t l3SizeKB = 8192;
    uint32_t physicalCores = 1;
    uint32_t logicalCores = 1;
    uint32_t vaBits = 48;
    uint32_t simdWidthBytes = 16; // 16=SSE2, 32=AVX/AVX2, 64=AVX-512
    bool hasSSE2 = true;
    bool hasAVX = false;
    bool hasAVX2 = false;
    bool hasFMA = false;
    bool hasAVX512F = false;
    bool canBitFold48 = true;
    size_t arenaCommitStep = 8ULL * 1024 * 1024;
    std::string fingerprint;
};

/**
 * TzdJitEngine: LLVM ORC JIT Engine with Multi-Tier Optimization & Debug Interface
 */
class TzdJitEngine {
public:
    static const TzdCpuProfile& getCpuProfile();
    TzdJitEngine();
    ~TzdJitEngine();
    void registerRuntimeSymbols();
    void addModule(llvm::orc::ThreadSafeModule TSM, std::vector<uint8_t>* outObjBytes = nullptr);
    bool addCachedObjectFile(const void* data, size_t size);
    void jitModule(std::unique_ptr<llvm::Module> M);
    llvm::Expected<llvm::orc::ExecutorAddr>
        lookupSymbol(const std::string& name);
    void* lookupSymbolAsPtr(const std::string& name);
    llvm::LLVMContext& getContext();
    llvm::orc::ThreadSafeContext& getThreadSafeContext();

    // Register worker pointer for on-demand compiled functions (TCO support)
    void registerWorkerForSymbol(const std::string& internalName);

    // DataLayout / Triple
    const llvm::DataLayout& getDataLayout() const;
    std::string getTargetTriple() const;
    void executeFunction(const std::string& name, void* interp = nullptr, void* retVal = nullptr);

    // --- Optimization Level & Inlining Configuration ---
    static TzdJitConfig& getConfig();
    static void setOptLevel(int level);
    static int getOptLevel();
    static void setInlineThreshold(int threshold);
    static int getInlineThreshold();
    static void setJitDebugEnabled(bool enabled);
    static bool isJitDebugEnabled();
    static void setAstInliningEnabled(bool enabled);
    static bool isAstInliningEnabled();

    // --- JIT Debug & Inspection Registry ---
    static void registerJittedFunction(const JittedFunctionInfo& info);
    static std::vector<JittedFunctionInfo> getJittedFunctions();
    static JittedFunctionInfo* getJittedFunction(const std::string& name);
    static std::string dumpJitIR(const std::string& name);
    static size_t getJitCompiledCount();
    static size_t getTotalInlinedCalls();
    static void recordInlinedCall();

private:
    void initLLJIT();

private:
    std::unique_ptr<llvm::orc::LLJIT> m_lljit;
    llvm::orc::ThreadSafeContext m_tsc;
};

class TzdCompiler : public TzdLangBaseVisitor {
public:
    TzdCompiler(TzdJitEngine& jit, const std::string& moduleName);
    virtual ~TzdCompiler();

    llvm::Value* toNativeBool(llvm::Value* val);

    // Inline rt_store_native_to_ptr: direct GEP+Store on TzdValue fields
    void inlineStoreNativeToPtr(llvm::Value* dest, llvm::Value* nativeDouble);
    // Inline rt_to_double_fast: direct GEP+Load on TzdValue.dVal
    llvm::Value* inlineToDoubleFast(llvm::Value* src);
    // Inline bump-pointer arena alloc + direct GEP field access for CompactNumeric escaping objects
    llvm::Value* emitArenaAllocCompact(const std::string& className, int fieldCount, const std::vector<std::pair<int, llvm::Value*>>& fieldStores, uint32_t instanceFlags = 1u);
    llvm::Value* emitFastGetFieldDouble(llvm::Value* objValPtr, int fieldIdx);
    void emitFastSetFieldDouble(llvm::Value* objValPtr, int fieldIdx, llvm::Value* dVal);
    llvm::Value* emitFastGetFieldDoubleFromInst(llvm::Value* instPtr, llvm::Value* objValPtr, int fieldIdx, bool knownCompact = false);
    void emitFastSetFieldDoubleFromInst(llvm::Value* instPtr, llvm::Value* objValPtr, int fieldIdx, llvm::Value* dVal, bool knownCompact = false);
    llvm::Value* emitFastArrayIndexPtr(llvm::Value* container, llvm::Value* idxI64, llvm::Value* indexRaw);
    llvm::Value* emitFastLoadInstFromArray(const std::string& containerName, llvm::Value* container, llvm::Value* idxI64, llvm::Value* indexRaw, const std::string& idxExprText = "");
    void emitFastCopyInstanceValue(llvm::Value* dstPtr, llvm::Value* srcPtr);
    void emitSimdCopy(llvm::Value* dstPtr, llvm::Value* srcPtr, uint32_t bytes);
    void emitAvx2Copy64(llvm::Value* dstPtr, llvm::Value* srcPtr);
    llvm::Value* emitPackTaggedInstPtr(llvm::Value* rawInstPtr, uint16_t classId, bool isCompact);
    llvm::Value* emitUntagInstPtr(llvm::Value* taggedPtr);
    llvm::Value* emitTaggedIsCompact(llvm::Value* taggedPtr);
    llvm::Value* emitTaggedClassId(llvm::Value* taggedPtr);
    llvm::Value* emitCachedGlobalVarPtr(const std::string& name, int line, int col);

    // Advanced Inlining (AST-level small function inlining & math intrinsics)
    bool tryInlineFunction(const std::string& funcName, const std::vector<TzdLangParser::ExpressionContext*>& exprs, llvm::Value*& result, llvm::Value* receiverVal = nullptr, const std::string& explicitClassName = "", const std::string& receiverVarName = "");
    bool tryInlineMathIntrinsic(const std::string& funcName, const std::vector<TzdLangParser::ExpressionContext*>& exprs, llvm::Value*& result);

    std::unique_ptr<llvm::Module> getModule();
     std::unique_ptr<llvm::Module> extractModule();

     llvm::AllocaInst* CreateEntryBlockAlloca(const std::string& VarName) {
         llvm::Function* TheFunction = m_builder.GetInsertBlock()->getParent();
         llvm::IRBuilder<> TmpB(&TheFunction->getEntryBlock(), TheFunction->getEntryBlock().begin());
         return TmpB.CreateAlloca(m_ptrTy, nullptr, VarName);
     }

     llvm::AllocaInst* CreateEntryBlockAlloca(llvm::Type* Ty, llvm::Value* ArraySize, const std::string& Name);

     void initLLVMTypes();

     llvm::AllocaInst* CreateEntryBlockAlloca(llvm::Type* Ty, const std::string& Name, llvm::Value* ArraySize = nullptr);

    void compileNamedFunction(TzdLangParser::BlockContext* block, TzdLangParser::ParamListContext* params, const std::string& internalName, const std::string& explicitReturnType = "");
    void compileNamedFunction(TzdLangParser::BlockContext* block, const std::vector<std::string>& paramNames, const std::string& internalName, const std::string& explicitReturnType = "");
    void compileClassMethod(TzdLangParser::ClassDeclarationContext* classCtx, TzdLangParser::MethodDeclContext* methodCtx);
    void compileClassMethod(TzdLangParser::ClassDeclarationContext* classCtx, TzdLangParser::MethodDeclContext* methodCtx, const std::string& internalName);
    void compileConstructor(TzdLangParser::ClassDeclarationContext* classCtx, TzdLangParser::ConstructorDeclContext* ctorCtx, const std::string& internalName);
    void compileNamedFunction(TzdLangParser::FunctionDeclarationContext* ctx, const std::string& internalName);

    void setupExternalFunctions();
    llvm::Function* getRtFunc(const std::string& name);
    llvm::orc::ThreadSafeModule extractThreadSafeModule();
    llvm::Value* boxToTzdValue(llvm::Value* val);
    llvm::Value* emitTruthyCond(TzdLangParser::ExpressionContext* exprCtx);
    llvm::Value* emitStringLiteralSlot(const std::string& str);
    llvm::Value* emitSelectorValue(const std::string& name);
    const std::string& getInitSymbolName() const { return m_initSymbolName; }
    const std::vector<std::string>& getRelocStrings() const { return m_relocStringsOrder; }
    const std::vector<std::string>& getRelocSelectors() const { return m_relocSelectorsOrder; }

    virtual std::any visitProgram(TzdLangParser::ProgramContext* ctx) override;
    virtual std::any visitFunctionDeclaration(TzdLangParser::FunctionDeclarationContext* ctx) override;
    virtual std::any visitReturnStmt(TzdLangParser::ReturnStmtContext* ctx) override;

    virtual std::any visitFunDeclStmt(TzdLangParser::FunDeclStmtContext* ctx) override;
    virtual std::any visitNativeFunDeclStmt(TzdLangParser::NativeFunDeclStmtContext* ctx) override;
    virtual std::any visitClassDeclStmt(TzdLangParser::ClassDeclStmtContext* ctx) override;
    virtual std::any visitModuleDeclStmt(TzdLangParser::ModuleDeclStmtContext* ctx) override;
    virtual std::any visitExprStmt(TzdLangParser::ExprStmtContext* ctx) override;
    virtual std::any visitVarDeclStmt(TzdLangParser::VarDeclStmtContext* ctx) override;
    virtual std::any visitTupleUnpackStmt(TzdLangParser::TupleUnpackStmtContext* ctx) override;
    virtual std::any visitVariableDeclaration(TzdLangParser::VariableDeclarationContext* ctx) override;
    virtual std::any visitLambdaExpr(TzdLangParser::LambdaExprContext* ctx) override;

    virtual std::any visitBlock(TzdLangParser::BlockContext* ctx) override;
    virtual std::any visitArrayLiteralExpr(TzdLangParser::ArrayLiteralExprContext* ctx) override;
    virtual std::any visitTupleLiteralExpr(TzdLangParser::TupleLiteralExprContext* ctx) override;
    virtual std::any visitMapLiteralExpr(TzdLangParser::MapLiteralExprContext* ctx) override;
    virtual std::any visitIndexExpr(TzdLangParser::IndexExprContext* ctx) override;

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
    virtual std::any visitPrefixExpr(TzdLangParser::PrefixExprContext* ctx) override;
    virtual std::any visitWhileStmt(TzdLangParser::WhileStmtContext* ctx) override;
    bool tryEmitCanonicalSumReduction(TzdLangParser::WhileStmtContext* ctx);
    virtual std::any visitBreakStmt(TzdLangParser::BreakStmtContext* ctx) override;
    virtual std::any visitContinueStmt(TzdLangParser::ContinueStmtContext* ctx) override;
    virtual std::any visitSwitchStmt(TzdLangParser::SwitchStmtContext* ctx) override;
    virtual std::any visitIfStmt(TzdLangParser::IfStmtContext* ctx) override;
    virtual std::any visitForInit(TzdLangParser::ForInitContext* ctx) override;

    virtual std::any visitRelationalExpr(TzdLangParser::RelationalExprContext* ctx) override;
    virtual std::any visitEqualityExpr(TzdLangParser::EqualityExprContext* ctx) override;
    virtual std::any visitLogicalAndExpr(TzdLangParser::LogicalAndExprContext* ctx) override;
    virtual std::any visitLogicalOrExpr(TzdLangParser::LogicalOrExprContext* ctx) override;
    virtual std::any visitParenExpr(TzdLangParser::ParenExprContext* ctx) override;

    virtual std::any visitCastExpr(TzdLangParser::CastExprContext* ctx) override;
    virtual std::any visitAssignmentExpr(TzdLangParser::AssignmentExprContext* ctx) override;
    llvm::Value* ensureNativeDouble(llvm::Value* v);
    virtual std::any visitIdExpr(TzdLangParser::IdExprContext* ctx) override;
    virtual std::any visitIntExpr(TzdLangParser::IntExprContext* ctx) override;
    virtual std::any visitFloatExpr(TzdLangParser::FloatExprContext* ctx) override;
    virtual std::any visitStringExpr(TzdLangParser::StringExprContext* ctx) override;
    virtual std::any visitBoolTrueExpr(TzdLangParser::BoolTrueExprContext* ctx) override;
    virtual std::any visitBoolFalseExpr(TzdLangParser::BoolFalseExprContext* ctx) override;
    virtual std::any visitImportStmt(TzdLangParser::ImportStmtContext* ctx) override;
    virtual std::any visitPrintFunExpr(TzdLangParser::PrintFunExprContext* ctx) override;

    virtual std::any visitClassDeclaration(TzdLangParser::ClassDeclarationContext* ctx) override;
    virtual std::any visitNewExpr(TzdLangParser::NewExprContext* ctx) override;
    virtual std::any visitMemberAccessExpr(TzdLangParser::MemberAccessExprContext* ctx) override;
    virtual std::any visitTypeCheckExpr(TzdLangParser::TypeCheckExprContext* ctx) override;
    virtual std::any visitAnnotationDeclaration(TzdLangParser::AnnotationDeclarationContext* ctx) override;
    virtual std::any visitEnumDeclaration(TzdLangParser::EnumDeclarationContext* ctx) override;
    virtual std::any visitSuperExpr(TzdLangParser::SuperExprContext* ctx) override;
    virtual std::any visitCallExpr(TzdLangParser::CallExprContext* ctx) override;
    virtual std::any visitGpuLaunchExpr(TzdLangParser::GpuLaunchExprContext* ctx) override;
    virtual std::any visitNullExpr(TzdLangParser::NullExprContext* ctx) override;
    virtual std::any visitTryCatchStmt(TzdLangParser::TryCatchStmtContext* ctx) override;
    virtual std::any visitThrowStmt(TzdLangParser::ThrowStmtContext* ctx) override;

private:
    TzdJitEngine& m_jitEngine;
    llvm::orc::ThreadSafeContext m_tsc;
    llvm::LLVMContext& m_context;
    llvm::IRBuilder<> m_builder;
    std::unique_ptr<llvm::Module> m_module;

    std::unordered_map<std::string, llvm::Value*> m_namedValues;

    struct HoistedArrayInfo {
        llvm::Value* container = nullptr;
        llvm::Value* fastBuf = nullptr;
        llvm::Value* fastLen = nullptr;
        llvm::Value* hasBuf = nullptr;
        llvm::Value* hasInstBuf = nullptr;
        std::string safeIndexVar;
        llvm::Value* safeFastCond = nullptr;
        bool inFastLoop = false;
        bool isInstArray = false;
        uint64_t soaNeededMask = 0;
        int soaFieldCount = 0;
        std::string soaElemClass;
        std::unordered_map<int, llvm::Value*> soaFieldPtrs;
    };
    std::unordered_map<std::string, HoistedArrayInfo> m_hoistedArrays;
    std::unordered_map<std::string, llvm::AllocaInst*> m_shadowI64IndVars;
    std::unordered_map<std::string, std::unordered_map<std::string, llvm::AllocaInst*>> m_varFieldAllocas;
    std::unordered_map<std::string, llvm::AllocaInst*> m_lastNewFieldAllocas;

    llvm::Type* m_ptrTy;
    llvm::Type* m_doubleTy;
    llvm::Type* m_boolTy;
    llvm::Type* m_voidTy;
    llvm::Value* m_currentRetPtr;
    std::string m_currentReturnType;
    std::unordered_map<std::string, llvm::GlobalVariable*> m_relocStringSlots;
    std::unordered_map<std::string, llvm::GlobalVariable*> m_globalSlotCaches;
    std::unordered_map<std::string, llvm::GlobalVariable*> m_relocSelectorSlots;
    std::vector<std::string> m_relocStringsOrder;
    std::vector<std::string> m_relocSelectorsOrder;
    std::string m_initSymbolName;
    llvm::GlobalVariable* m_globalRet;

    llvm::Type* m_int32Ty;
    llvm::StructType* m_tzdValueTy;

    const int TYPE_FIELD_INDEX = 1;
    const int DVAL_INDEX = 3;

    std::unordered_map<std::string, llvm::Value*> m_nativeDoubleLocals;
    std::unordered_set<std::string> m_declaredLocals;
    llvm::Value* castToNativeDouble(llvm::Value* val);
    llvm::Value* castToNativeI64(llvm::Value* val);
    llvm::Value* boxDouble(llvm::Value* nativeVal);

    struct LoopLabels {
        llvm::BasicBlock* continueBB = nullptr;
        llvm::BasicBlock* breakBB = nullptr;
    };
    std::vector<LoopLabels> m_loopStack;
    std::vector<llvm::BasicBlock*> m_switchEndStack;

    bool emitMemberIncDec(llvm::Value*& result, TzdLangParser::ExpressionContext* lhsCtx, bool isInc, bool isPrefix);

private:
    TzdClassDef* m_currentClassDef = nullptr;
    std::unordered_map<std::string, int> m_currentClassFieldMap;
    TzdSelector internSelectorConstant(const std::string& name);
    std::unordered_map<std::string, TzdSelector> m_selectorIds;
    std::unordered_map<std::string, std::string> m_varClassTypes;
    std::unordered_map<std::string, std::string> m_varDeclaredTypes;
    std::unordered_map<std::string, std::string> m_arrayElemClass;
    struct LocalArrayElemRef {
        std::string arrName;
        llvm::Value* idxI64 = nullptr;
        std::string className;
    };
    std::unordered_map<std::string, LocalArrayElemRef> m_localArrayElems;
    std::unordered_map<std::string, llvm::AllocaInst*> m_localInstancePtrs;
    std::unordered_map<std::string, llvm::AllocaInst*> m_localTaggedInstPtrs;
    std::unordered_set<std::string> m_localCompactInsts;
    llvm::Value* m_lastCompactInstPtr = nullptr;
    llvm::AllocaInst* m_tlsArenaSlot = nullptr;
};