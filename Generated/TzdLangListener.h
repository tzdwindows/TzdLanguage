
// Generated from Grammar/TzdLang.g4 by ANTLR 4.13.1

#pragma once


#include "antlr4-runtime.h"
#include "TzdLangParser.h"


/**
 * This interface defines an abstract listener for a parse tree produced by TzdLangParser.
 */
class  TzdLangListener : public antlr4::tree::ParseTreeListener {
public:

  virtual void enterProgram(TzdLangParser::ProgramContext *ctx) = 0;
  virtual void exitProgram(TzdLangParser::ProgramContext *ctx) = 0;

  virtual void enterQualifiedName(TzdLangParser::QualifiedNameContext *ctx) = 0;
  virtual void exitQualifiedName(TzdLangParser::QualifiedNameContext *ctx) = 0;

  virtual void enterBlockStmt(TzdLangParser::BlockStmtContext *ctx) = 0;
  virtual void exitBlockStmt(TzdLangParser::BlockStmtContext *ctx) = 0;

  virtual void enterClassDeclStmt(TzdLangParser::ClassDeclStmtContext *ctx) = 0;
  virtual void exitClassDeclStmt(TzdLangParser::ClassDeclStmtContext *ctx) = 0;

  virtual void enterModuleDeclStmt(TzdLangParser::ModuleDeclStmtContext *ctx) = 0;
  virtual void exitModuleDeclStmt(TzdLangParser::ModuleDeclStmtContext *ctx) = 0;

  virtual void enterAnnotationDeclStmt(TzdLangParser::AnnotationDeclStmtContext *ctx) = 0;
  virtual void exitAnnotationDeclStmt(TzdLangParser::AnnotationDeclStmtContext *ctx) = 0;

  virtual void enterEnumDeclStmt(TzdLangParser::EnumDeclStmtContext *ctx) = 0;
  virtual void exitEnumDeclStmt(TzdLangParser::EnumDeclStmtContext *ctx) = 0;

  virtual void enterFunDeclStmt(TzdLangParser::FunDeclStmtContext *ctx) = 0;
  virtual void exitFunDeclStmt(TzdLangParser::FunDeclStmtContext *ctx) = 0;

  virtual void enterNativeFunDeclStmt(TzdLangParser::NativeFunDeclStmtContext *ctx) = 0;
  virtual void exitNativeFunDeclStmt(TzdLangParser::NativeFunDeclStmtContext *ctx) = 0;

  virtual void enterTupleUnpackStmt(TzdLangParser::TupleUnpackStmtContext *ctx) = 0;
  virtual void exitTupleUnpackStmt(TzdLangParser::TupleUnpackStmtContext *ctx) = 0;

  virtual void enterVarDeclStmt(TzdLangParser::VarDeclStmtContext *ctx) = 0;
  virtual void exitVarDeclStmt(TzdLangParser::VarDeclStmtContext *ctx) = 0;

  virtual void enterImportStmt(TzdLangParser::ImportStmtContext *ctx) = 0;
  virtual void exitImportStmt(TzdLangParser::ImportStmtContext *ctx) = 0;

  virtual void enterReturnStmt(TzdLangParser::ReturnStmtContext *ctx) = 0;
  virtual void exitReturnStmt(TzdLangParser::ReturnStmtContext *ctx) = 0;

  virtual void enterIfStmt(TzdLangParser::IfStmtContext *ctx) = 0;
  virtual void exitIfStmt(TzdLangParser::IfStmtContext *ctx) = 0;

  virtual void enterWhileStmt(TzdLangParser::WhileStmtContext *ctx) = 0;
  virtual void exitWhileStmt(TzdLangParser::WhileStmtContext *ctx) = 0;

  virtual void enterForStmt(TzdLangParser::ForStmtContext *ctx) = 0;
  virtual void exitForStmt(TzdLangParser::ForStmtContext *ctx) = 0;

  virtual void enterForEachStmt(TzdLangParser::ForEachStmtContext *ctx) = 0;
  virtual void exitForEachStmt(TzdLangParser::ForEachStmtContext *ctx) = 0;

  virtual void enterBreakStmt(TzdLangParser::BreakStmtContext *ctx) = 0;
  virtual void exitBreakStmt(TzdLangParser::BreakStmtContext *ctx) = 0;

  virtual void enterContinueStmt(TzdLangParser::ContinueStmtContext *ctx) = 0;
  virtual void exitContinueStmt(TzdLangParser::ContinueStmtContext *ctx) = 0;

  virtual void enterSwitchStmt(TzdLangParser::SwitchStmtContext *ctx) = 0;
  virtual void exitSwitchStmt(TzdLangParser::SwitchStmtContext *ctx) = 0;

  virtual void enterTryCatchStmt(TzdLangParser::TryCatchStmtContext *ctx) = 0;
  virtual void exitTryCatchStmt(TzdLangParser::TryCatchStmtContext *ctx) = 0;

  virtual void enterThrowStmt(TzdLangParser::ThrowStmtContext *ctx) = 0;
  virtual void exitThrowStmt(TzdLangParser::ThrowStmtContext *ctx) = 0;

  virtual void enterExprStmt(TzdLangParser::ExprStmtContext *ctx) = 0;
  virtual void exitExprStmt(TzdLangParser::ExprStmtContext *ctx) = 0;

  virtual void enterEmptyStmt(TzdLangParser::EmptyStmtContext *ctx) = 0;
  virtual void exitEmptyStmt(TzdLangParser::EmptyStmtContext *ctx) = 0;

  virtual void enterSwitchCase(TzdLangParser::SwitchCaseContext *ctx) = 0;
  virtual void exitSwitchCase(TzdLangParser::SwitchCaseContext *ctx) = 0;

  virtual void enterSwitchDefault(TzdLangParser::SwitchDefaultContext *ctx) = 0;
  virtual void exitSwitchDefault(TzdLangParser::SwitchDefaultContext *ctx) = 0;

  virtual void enterAnnotationDeclaration(TzdLangParser::AnnotationDeclarationContext *ctx) = 0;
  virtual void exitAnnotationDeclaration(TzdLangParser::AnnotationDeclarationContext *ctx) = 0;

  virtual void enterEnumDeclaration(TzdLangParser::EnumDeclarationContext *ctx) = 0;
  virtual void exitEnumDeclaration(TzdLangParser::EnumDeclarationContext *ctx) = 0;

  virtual void enterEnumList(TzdLangParser::EnumListContext *ctx) = 0;
  virtual void exitEnumList(TzdLangParser::EnumListContext *ctx) = 0;

  virtual void enterClassDeclaration(TzdLangParser::ClassDeclarationContext *ctx) = 0;
  virtual void exitClassDeclaration(TzdLangParser::ClassDeclarationContext *ctx) = 0;

  virtual void enterClassBody(TzdLangParser::ClassBodyContext *ctx) = 0;
  virtual void exitClassBody(TzdLangParser::ClassBodyContext *ctx) = 0;

  virtual void enterClassMember(TzdLangParser::ClassMemberContext *ctx) = 0;
  virtual void exitClassMember(TzdLangParser::ClassMemberContext *ctx) = 0;

  virtual void enterFieldVarDecl(TzdLangParser::FieldVarDeclContext *ctx) = 0;
  virtual void exitFieldVarDecl(TzdLangParser::FieldVarDeclContext *ctx) = 0;

  virtual void enterFieldLetDecl(TzdLangParser::FieldLetDeclContext *ctx) = 0;
  virtual void exitFieldLetDecl(TzdLangParser::FieldLetDeclContext *ctx) = 0;

  virtual void enterFieldConstDecl(TzdLangParser::FieldConstDeclContext *ctx) = 0;
  virtual void exitFieldConstDecl(TzdLangParser::FieldConstDeclContext *ctx) = 0;

  virtual void enterMethodStaticDecl(TzdLangParser::MethodStaticDeclContext *ctx) = 0;
  virtual void exitMethodStaticDecl(TzdLangParser::MethodStaticDeclContext *ctx) = 0;

  virtual void enterMethodAbstractDecl(TzdLangParser::MethodAbstractDeclContext *ctx) = 0;
  virtual void exitMethodAbstractDecl(TzdLangParser::MethodAbstractDeclContext *ctx) = 0;

  virtual void enterMethodDecl(TzdLangParser::MethodDeclContext *ctx) = 0;
  virtual void exitMethodDecl(TzdLangParser::MethodDeclContext *ctx) = 0;

  virtual void enterConstructorDecl(TzdLangParser::ConstructorDeclContext *ctx) = 0;
  virtual void exitConstructorDecl(TzdLangParser::ConstructorDeclContext *ctx) = 0;

  virtual void enterAnnotationUsage(TzdLangParser::AnnotationUsageContext *ctx) = 0;
  virtual void exitAnnotationUsage(TzdLangParser::AnnotationUsageContext *ctx) = 0;

  virtual void enterAccessModifier(TzdLangParser::AccessModifierContext *ctx) = 0;
  virtual void exitAccessModifier(TzdLangParser::AccessModifierContext *ctx) = 0;

  virtual void enterFunctionDeclaration(TzdLangParser::FunctionDeclarationContext *ctx) = 0;
  virtual void exitFunctionDeclaration(TzdLangParser::FunctionDeclarationContext *ctx) = 0;

  virtual void enterNativeFunctionDeclaration(TzdLangParser::NativeFunctionDeclarationContext *ctx) = 0;
  virtual void exitNativeFunctionDeclaration(TzdLangParser::NativeFunctionDeclarationContext *ctx) = 0;

  virtual void enterNativeAttrList(TzdLangParser::NativeAttrListContext *ctx) = 0;
  virtual void exitNativeAttrList(TzdLangParser::NativeAttrListContext *ctx) = 0;

  virtual void enterNativeAttr(TzdLangParser::NativeAttrContext *ctx) = 0;
  virtual void exitNativeAttr(TzdLangParser::NativeAttrContext *ctx) = 0;

  virtual void enterNativePropKey(TzdLangParser::NativePropKeyContext *ctx) = 0;
  virtual void exitNativePropKey(TzdLangParser::NativePropKeyContext *ctx) = 0;

  virtual void enterVariableDeclaration(TzdLangParser::VariableDeclarationContext *ctx) = 0;
  virtual void exitVariableDeclaration(TzdLangParser::VariableDeclarationContext *ctx) = 0;

  virtual void enterForInit(TzdLangParser::ForInitContext *ctx) = 0;
  virtual void exitForInit(TzdLangParser::ForInitContext *ctx) = 0;

  virtual void enterForEachInit(TzdLangParser::ForEachInitContext *ctx) = 0;
  virtual void exitForEachInit(TzdLangParser::ForEachInitContext *ctx) = 0;

  virtual void enterModuleDeclaration(TzdLangParser::ModuleDeclarationContext *ctx) = 0;
  virtual void exitModuleDeclaration(TzdLangParser::ModuleDeclarationContext *ctx) = 0;

  virtual void enterImportStatement(TzdLangParser::ImportStatementContext *ctx) = 0;
  virtual void exitImportStatement(TzdLangParser::ImportStatementContext *ctx) = 0;

  virtual void enterParamList(TzdLangParser::ParamListContext *ctx) = 0;
  virtual void exitParamList(TzdLangParser::ParamListContext *ctx) = 0;

  virtual void enterParam(TzdLangParser::ParamContext *ctx) = 0;
  virtual void exitParam(TzdLangParser::ParamContext *ctx) = 0;

  virtual void enterBlock(TzdLangParser::BlockContext *ctx) = 0;
  virtual void exitBlock(TzdLangParser::BlockContext *ctx) = 0;

  virtual void enterTypeCheckExpr(TzdLangParser::TypeCheckExprContext *ctx) = 0;
  virtual void exitTypeCheckExpr(TzdLangParser::TypeCheckExprContext *ctx) = 0;

  virtual void enterBitAndExpr(TzdLangParser::BitAndExprContext *ctx) = 0;
  virtual void exitBitAndExpr(TzdLangParser::BitAndExprContext *ctx) = 0;

  virtual void enterRelationalExpr(TzdLangParser::RelationalExprContext *ctx) = 0;
  virtual void exitRelationalExpr(TzdLangParser::RelationalExprContext *ctx) = 0;

  virtual void enterAssignmentExpr(TzdLangParser::AssignmentExprContext *ctx) = 0;
  virtual void exitAssignmentExpr(TzdLangParser::AssignmentExprContext *ctx) = 0;

  virtual void enterAtomExpr(TzdLangParser::AtomExprContext *ctx) = 0;
  virtual void exitAtomExpr(TzdLangParser::AtomExprContext *ctx) = 0;

  virtual void enterBitOrExpr(TzdLangParser::BitOrExprContext *ctx) = 0;
  virtual void exitBitOrExpr(TzdLangParser::BitOrExprContext *ctx) = 0;

  virtual void enterUnaryExpr(TzdLangParser::UnaryExprContext *ctx) = 0;
  virtual void exitUnaryExpr(TzdLangParser::UnaryExprContext *ctx) = 0;

  virtual void enterLogicalAndExpr(TzdLangParser::LogicalAndExprContext *ctx) = 0;
  virtual void exitLogicalAndExpr(TzdLangParser::LogicalAndExprContext *ctx) = 0;

  virtual void enterIndexExpr(TzdLangParser::IndexExprContext *ctx) = 0;
  virtual void exitIndexExpr(TzdLangParser::IndexExprContext *ctx) = 0;

  virtual void enterPrefixExpr(TzdLangParser::PrefixExprContext *ctx) = 0;
  virtual void exitPrefixExpr(TzdLangParser::PrefixExprContext *ctx) = 0;

  virtual void enterPostfixExpr(TzdLangParser::PostfixExprContext *ctx) = 0;
  virtual void exitPostfixExpr(TzdLangParser::PostfixExprContext *ctx) = 0;

  virtual void enterPowerExpr(TzdLangParser::PowerExprContext *ctx) = 0;
  virtual void exitPowerExpr(TzdLangParser::PowerExprContext *ctx) = 0;

  virtual void enterMultiplicativeExpr(TzdLangParser::MultiplicativeExprContext *ctx) = 0;
  virtual void exitMultiplicativeExpr(TzdLangParser::MultiplicativeExprContext *ctx) = 0;

  virtual void enterLogicalOrExpr(TzdLangParser::LogicalOrExprContext *ctx) = 0;
  virtual void exitLogicalOrExpr(TzdLangParser::LogicalOrExprContext *ctx) = 0;

  virtual void enterEqualityExpr(TzdLangParser::EqualityExprContext *ctx) = 0;
  virtual void exitEqualityExpr(TzdLangParser::EqualityExprContext *ctx) = 0;

  virtual void enterAdditiveExpr(TzdLangParser::AdditiveExprContext *ctx) = 0;
  virtual void exitAdditiveExpr(TzdLangParser::AdditiveExprContext *ctx) = 0;

  virtual void enterCastExpr(TzdLangParser::CastExprContext *ctx) = 0;
  virtual void exitCastExpr(TzdLangParser::CastExprContext *ctx) = 0;

  virtual void enterShiftExpr(TzdLangParser::ShiftExprContext *ctx) = 0;
  virtual void exitShiftExpr(TzdLangParser::ShiftExprContext *ctx) = 0;

  virtual void enterBitXorExpr(TzdLangParser::BitXorExprContext *ctx) = 0;
  virtual void exitBitXorExpr(TzdLangParser::BitXorExprContext *ctx) = 0;

  virtual void enterBoolTrueExpr(TzdLangParser::BoolTrueExprContext *ctx) = 0;
  virtual void exitBoolTrueExpr(TzdLangParser::BoolTrueExprContext *ctx) = 0;

  virtual void enterStringExpr(TzdLangParser::StringExprContext *ctx) = 0;
  virtual void exitStringExpr(TzdLangParser::StringExprContext *ctx) = 0;

  virtual void enterFloatExpr(TzdLangParser::FloatExprContext *ctx) = 0;
  virtual void exitFloatExpr(TzdLangParser::FloatExprContext *ctx) = 0;

  virtual void enterBoolFalseExpr(TzdLangParser::BoolFalseExprContext *ctx) = 0;
  virtual void exitBoolFalseExpr(TzdLangParser::BoolFalseExprContext *ctx) = 0;

  virtual void enterIdExpr(TzdLangParser::IdExprContext *ctx) = 0;
  virtual void exitIdExpr(TzdLangParser::IdExprContext *ctx) = 0;

  virtual void enterSuperExpr(TzdLangParser::SuperExprContext *ctx) = 0;
  virtual void exitSuperExpr(TzdLangParser::SuperExprContext *ctx) = 0;

  virtual void enterGpuLaunchExpr(TzdLangParser::GpuLaunchExprContext *ctx) = 0;
  virtual void exitGpuLaunchExpr(TzdLangParser::GpuLaunchExprContext *ctx) = 0;

  virtual void enterLambdaExpr(TzdLangParser::LambdaExprContext *ctx) = 0;
  virtual void exitLambdaExpr(TzdLangParser::LambdaExprContext *ctx) = 0;

  virtual void enterNullExpr(TzdLangParser::NullExprContext *ctx) = 0;
  virtual void exitNullExpr(TzdLangParser::NullExprContext *ctx) = 0;

  virtual void enterPrintFunExpr(TzdLangParser::PrintFunExprContext *ctx) = 0;
  virtual void exitPrintFunExpr(TzdLangParser::PrintFunExprContext *ctx) = 0;

  virtual void enterArrayLiteralExpr(TzdLangParser::ArrayLiteralExprContext *ctx) = 0;
  virtual void exitArrayLiteralExpr(TzdLangParser::ArrayLiteralExprContext *ctx) = 0;

  virtual void enterMapLiteralExpr(TzdLangParser::MapLiteralExprContext *ctx) = 0;
  virtual void exitMapLiteralExpr(TzdLangParser::MapLiteralExprContext *ctx) = 0;

  virtual void enterNewExpr(TzdLangParser::NewExprContext *ctx) = 0;
  virtual void exitNewExpr(TzdLangParser::NewExprContext *ctx) = 0;

  virtual void enterTupleLiteralExpr(TzdLangParser::TupleLiteralExprContext *ctx) = 0;
  virtual void exitTupleLiteralExpr(TzdLangParser::TupleLiteralExprContext *ctx) = 0;

  virtual void enterCallExpr(TzdLangParser::CallExprContext *ctx) = 0;
  virtual void exitCallExpr(TzdLangParser::CallExprContext *ctx) = 0;

  virtual void enterIntExpr(TzdLangParser::IntExprContext *ctx) = 0;
  virtual void exitIntExpr(TzdLangParser::IntExprContext *ctx) = 0;

  virtual void enterParenExpr(TzdLangParser::ParenExprContext *ctx) = 0;
  virtual void exitParenExpr(TzdLangParser::ParenExprContext *ctx) = 0;

  virtual void enterMemberAccessExpr(TzdLangParser::MemberAccessExprContext *ctx) = 0;
  virtual void exitMemberAccessExpr(TzdLangParser::MemberAccessExprContext *ctx) = 0;

  virtual void enterClassOverrideBlock(TzdLangParser::ClassOverrideBlockContext *ctx) = 0;
  virtual void exitClassOverrideBlock(TzdLangParser::ClassOverrideBlockContext *ctx) = 0;

  virtual void enterPrintFunction(TzdLangParser::PrintFunctionContext *ctx) = 0;
  virtual void exitPrintFunction(TzdLangParser::PrintFunctionContext *ctx) = 0;

  virtual void enterExprList(TzdLangParser::ExprListContext *ctx) = 0;
  virtual void exitExprList(TzdLangParser::ExprListContext *ctx) = 0;

  virtual void enterMapEntryList(TzdLangParser::MapEntryListContext *ctx) = 0;
  virtual void exitMapEntryList(TzdLangParser::MapEntryListContext *ctx) = 0;

  virtual void enterMapEntry(TzdLangParser::MapEntryContext *ctx) = 0;
  virtual void exitMapEntry(TzdLangParser::MapEntryContext *ctx) = 0;

  virtual void enterMapKey(TzdLangParser::MapKeyContext *ctx) = 0;
  virtual void exitMapKey(TzdLangParser::MapKeyContext *ctx) = 0;

  virtual void enterGpuLaunchConfig(TzdLangParser::GpuLaunchConfigContext *ctx) = 0;
  virtual void exitGpuLaunchConfig(TzdLangParser::GpuLaunchConfigContext *ctx) = 0;

  virtual void enterTypeType(TzdLangParser::TypeTypeContext *ctx) = 0;
  virtual void exitTypeType(TzdLangParser::TypeTypeContext *ctx) = 0;


};

