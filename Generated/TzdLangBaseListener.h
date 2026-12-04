
// Generated from Grammar/TzdLang.g4 by ANTLR 4.13.1

#pragma once


#include "antlr4-runtime.h"
#include "TzdLangListener.h"


/**
 * This class provides an empty implementation of TzdLangListener,
 * which can be extended to create a listener which only needs to handle a subset
 * of the available methods.
 */
class  TzdLangBaseListener : public TzdLangListener {
public:

  virtual void enterProgram(TzdLangParser::ProgramContext * /*ctx*/) override { }
  virtual void exitProgram(TzdLangParser::ProgramContext * /*ctx*/) override { }

  virtual void enterQualifiedName(TzdLangParser::QualifiedNameContext * /*ctx*/) override { }
  virtual void exitQualifiedName(TzdLangParser::QualifiedNameContext * /*ctx*/) override { }

  virtual void enterBlockStmt(TzdLangParser::BlockStmtContext * /*ctx*/) override { }
  virtual void exitBlockStmt(TzdLangParser::BlockStmtContext * /*ctx*/) override { }

  virtual void enterClassDeclStmt(TzdLangParser::ClassDeclStmtContext * /*ctx*/) override { }
  virtual void exitClassDeclStmt(TzdLangParser::ClassDeclStmtContext * /*ctx*/) override { }

  virtual void enterModuleDeclStmt(TzdLangParser::ModuleDeclStmtContext * /*ctx*/) override { }
  virtual void exitModuleDeclStmt(TzdLangParser::ModuleDeclStmtContext * /*ctx*/) override { }

  virtual void enterAnnotationDeclStmt(TzdLangParser::AnnotationDeclStmtContext * /*ctx*/) override { }
  virtual void exitAnnotationDeclStmt(TzdLangParser::AnnotationDeclStmtContext * /*ctx*/) override { }

  virtual void enterEnumDeclStmt(TzdLangParser::EnumDeclStmtContext * /*ctx*/) override { }
  virtual void exitEnumDeclStmt(TzdLangParser::EnumDeclStmtContext * /*ctx*/) override { }

  virtual void enterFunDeclStmt(TzdLangParser::FunDeclStmtContext * /*ctx*/) override { }
  virtual void exitFunDeclStmt(TzdLangParser::FunDeclStmtContext * /*ctx*/) override { }

  virtual void enterNativeFunDeclStmt(TzdLangParser::NativeFunDeclStmtContext * /*ctx*/) override { }
  virtual void exitNativeFunDeclStmt(TzdLangParser::NativeFunDeclStmtContext * /*ctx*/) override { }

  virtual void enterTupleUnpackStmt(TzdLangParser::TupleUnpackStmtContext * /*ctx*/) override { }
  virtual void exitTupleUnpackStmt(TzdLangParser::TupleUnpackStmtContext * /*ctx*/) override { }

  virtual void enterVarDeclStmt(TzdLangParser::VarDeclStmtContext * /*ctx*/) override { }
  virtual void exitVarDeclStmt(TzdLangParser::VarDeclStmtContext * /*ctx*/) override { }

  virtual void enterImportStmt(TzdLangParser::ImportStmtContext * /*ctx*/) override { }
  virtual void exitImportStmt(TzdLangParser::ImportStmtContext * /*ctx*/) override { }

  virtual void enterReturnStmt(TzdLangParser::ReturnStmtContext * /*ctx*/) override { }
  virtual void exitReturnStmt(TzdLangParser::ReturnStmtContext * /*ctx*/) override { }

  virtual void enterIfStmt(TzdLangParser::IfStmtContext * /*ctx*/) override { }
  virtual void exitIfStmt(TzdLangParser::IfStmtContext * /*ctx*/) override { }

  virtual void enterWhileStmt(TzdLangParser::WhileStmtContext * /*ctx*/) override { }
  virtual void exitWhileStmt(TzdLangParser::WhileStmtContext * /*ctx*/) override { }

  virtual void enterForStmt(TzdLangParser::ForStmtContext * /*ctx*/) override { }
  virtual void exitForStmt(TzdLangParser::ForStmtContext * /*ctx*/) override { }

  virtual void enterForEachStmt(TzdLangParser::ForEachStmtContext * /*ctx*/) override { }
  virtual void exitForEachStmt(TzdLangParser::ForEachStmtContext * /*ctx*/) override { }

  virtual void enterBreakStmt(TzdLangParser::BreakStmtContext * /*ctx*/) override { }
  virtual void exitBreakStmt(TzdLangParser::BreakStmtContext * /*ctx*/) override { }

  virtual void enterContinueStmt(TzdLangParser::ContinueStmtContext * /*ctx*/) override { }
  virtual void exitContinueStmt(TzdLangParser::ContinueStmtContext * /*ctx*/) override { }

  virtual void enterSwitchStmt(TzdLangParser::SwitchStmtContext * /*ctx*/) override { }
  virtual void exitSwitchStmt(TzdLangParser::SwitchStmtContext * /*ctx*/) override { }

  virtual void enterTryCatchStmt(TzdLangParser::TryCatchStmtContext * /*ctx*/) override { }
  virtual void exitTryCatchStmt(TzdLangParser::TryCatchStmtContext * /*ctx*/) override { }

  virtual void enterThrowStmt(TzdLangParser::ThrowStmtContext * /*ctx*/) override { }
  virtual void exitThrowStmt(TzdLangParser::ThrowStmtContext * /*ctx*/) override { }

  virtual void enterExprStmt(TzdLangParser::ExprStmtContext * /*ctx*/) override { }
  virtual void exitExprStmt(TzdLangParser::ExprStmtContext * /*ctx*/) override { }

  virtual void enterEmptyStmt(TzdLangParser::EmptyStmtContext * /*ctx*/) override { }
  virtual void exitEmptyStmt(TzdLangParser::EmptyStmtContext * /*ctx*/) override { }

  virtual void enterSwitchCase(TzdLangParser::SwitchCaseContext * /*ctx*/) override { }
  virtual void exitSwitchCase(TzdLangParser::SwitchCaseContext * /*ctx*/) override { }

  virtual void enterSwitchDefault(TzdLangParser::SwitchDefaultContext * /*ctx*/) override { }
  virtual void exitSwitchDefault(TzdLangParser::SwitchDefaultContext * /*ctx*/) override { }

  virtual void enterAnnotationDeclaration(TzdLangParser::AnnotationDeclarationContext * /*ctx*/) override { }
  virtual void exitAnnotationDeclaration(TzdLangParser::AnnotationDeclarationContext * /*ctx*/) override { }

  virtual void enterEnumDeclaration(TzdLangParser::EnumDeclarationContext * /*ctx*/) override { }
  virtual void exitEnumDeclaration(TzdLangParser::EnumDeclarationContext * /*ctx*/) override { }

  virtual void enterEnumList(TzdLangParser::EnumListContext * /*ctx*/) override { }
  virtual void exitEnumList(TzdLangParser::EnumListContext * /*ctx*/) override { }

  virtual void enterClassDeclaration(TzdLangParser::ClassDeclarationContext * /*ctx*/) override { }
  virtual void exitClassDeclaration(TzdLangParser::ClassDeclarationContext * /*ctx*/) override { }

  virtual void enterClassBody(TzdLangParser::ClassBodyContext * /*ctx*/) override { }
  virtual void exitClassBody(TzdLangParser::ClassBodyContext * /*ctx*/) override { }

  virtual void enterClassMember(TzdLangParser::ClassMemberContext * /*ctx*/) override { }
  virtual void exitClassMember(TzdLangParser::ClassMemberContext * /*ctx*/) override { }

  virtual void enterFieldVarDecl(TzdLangParser::FieldVarDeclContext * /*ctx*/) override { }
  virtual void exitFieldVarDecl(TzdLangParser::FieldVarDeclContext * /*ctx*/) override { }

  virtual void enterFieldLetDecl(TzdLangParser::FieldLetDeclContext * /*ctx*/) override { }
  virtual void exitFieldLetDecl(TzdLangParser::FieldLetDeclContext * /*ctx*/) override { }

  virtual void enterFieldConstDecl(TzdLangParser::FieldConstDeclContext * /*ctx*/) override { }
  virtual void exitFieldConstDecl(TzdLangParser::FieldConstDeclContext * /*ctx*/) override { }

  virtual void enterMethodStaticDecl(TzdLangParser::MethodStaticDeclContext * /*ctx*/) override { }
  virtual void exitMethodStaticDecl(TzdLangParser::MethodStaticDeclContext * /*ctx*/) override { }

  virtual void enterMethodAbstractDecl(TzdLangParser::MethodAbstractDeclContext * /*ctx*/) override { }
  virtual void exitMethodAbstractDecl(TzdLangParser::MethodAbstractDeclContext * /*ctx*/) override { }

  virtual void enterMethodDecl(TzdLangParser::MethodDeclContext * /*ctx*/) override { }
  virtual void exitMethodDecl(TzdLangParser::MethodDeclContext * /*ctx*/) override { }

  virtual void enterConstructorDecl(TzdLangParser::ConstructorDeclContext * /*ctx*/) override { }
  virtual void exitConstructorDecl(TzdLangParser::ConstructorDeclContext * /*ctx*/) override { }

  virtual void enterAnnotationUsage(TzdLangParser::AnnotationUsageContext * /*ctx*/) override { }
  virtual void exitAnnotationUsage(TzdLangParser::AnnotationUsageContext * /*ctx*/) override { }

  virtual void enterAccessModifier(TzdLangParser::AccessModifierContext * /*ctx*/) override { }
  virtual void exitAccessModifier(TzdLangParser::AccessModifierContext * /*ctx*/) override { }

  virtual void enterFunctionDeclaration(TzdLangParser::FunctionDeclarationContext * /*ctx*/) override { }
  virtual void exitFunctionDeclaration(TzdLangParser::FunctionDeclarationContext * /*ctx*/) override { }

  virtual void enterNativeFunctionDeclaration(TzdLangParser::NativeFunctionDeclarationContext * /*ctx*/) override { }
  virtual void exitNativeFunctionDeclaration(TzdLangParser::NativeFunctionDeclarationContext * /*ctx*/) override { }

  virtual void enterNativeAttrList(TzdLangParser::NativeAttrListContext * /*ctx*/) override { }
  virtual void exitNativeAttrList(TzdLangParser::NativeAttrListContext * /*ctx*/) override { }

  virtual void enterNativeAttr(TzdLangParser::NativeAttrContext * /*ctx*/) override { }
  virtual void exitNativeAttr(TzdLangParser::NativeAttrContext * /*ctx*/) override { }

  virtual void enterNativePropKey(TzdLangParser::NativePropKeyContext * /*ctx*/) override { }
  virtual void exitNativePropKey(TzdLangParser::NativePropKeyContext * /*ctx*/) override { }

  virtual void enterVariableDeclaration(TzdLangParser::VariableDeclarationContext * /*ctx*/) override { }
  virtual void exitVariableDeclaration(TzdLangParser::VariableDeclarationContext * /*ctx*/) override { }

  virtual void enterForInit(TzdLangParser::ForInitContext * /*ctx*/) override { }
  virtual void exitForInit(TzdLangParser::ForInitContext * /*ctx*/) override { }

  virtual void enterForEachInit(TzdLangParser::ForEachInitContext * /*ctx*/) override { }
  virtual void exitForEachInit(TzdLangParser::ForEachInitContext * /*ctx*/) override { }

  virtual void enterModuleDeclaration(TzdLangParser::ModuleDeclarationContext * /*ctx*/) override { }
  virtual void exitModuleDeclaration(TzdLangParser::ModuleDeclarationContext * /*ctx*/) override { }

  virtual void enterImportStatement(TzdLangParser::ImportStatementContext * /*ctx*/) override { }
  virtual void exitImportStatement(TzdLangParser::ImportStatementContext * /*ctx*/) override { }

  virtual void enterParamList(TzdLangParser::ParamListContext * /*ctx*/) override { }
  virtual void exitParamList(TzdLangParser::ParamListContext * /*ctx*/) override { }

  virtual void enterParam(TzdLangParser::ParamContext * /*ctx*/) override { }
  virtual void exitParam(TzdLangParser::ParamContext * /*ctx*/) override { }

  virtual void enterBlock(TzdLangParser::BlockContext * /*ctx*/) override { }
  virtual void exitBlock(TzdLangParser::BlockContext * /*ctx*/) override { }

  virtual void enterTypeCheckExpr(TzdLangParser::TypeCheckExprContext * /*ctx*/) override { }
  virtual void exitTypeCheckExpr(TzdLangParser::TypeCheckExprContext * /*ctx*/) override { }

  virtual void enterBitAndExpr(TzdLangParser::BitAndExprContext * /*ctx*/) override { }
  virtual void exitBitAndExpr(TzdLangParser::BitAndExprContext * /*ctx*/) override { }

  virtual void enterRelationalExpr(TzdLangParser::RelationalExprContext * /*ctx*/) override { }
  virtual void exitRelationalExpr(TzdLangParser::RelationalExprContext * /*ctx*/) override { }

  virtual void enterAssignmentExpr(TzdLangParser::AssignmentExprContext * /*ctx*/) override { }
  virtual void exitAssignmentExpr(TzdLangParser::AssignmentExprContext * /*ctx*/) override { }

  virtual void enterAtomExpr(TzdLangParser::AtomExprContext * /*ctx*/) override { }
  virtual void exitAtomExpr(TzdLangParser::AtomExprContext * /*ctx*/) override { }

  virtual void enterBitOrExpr(TzdLangParser::BitOrExprContext * /*ctx*/) override { }
  virtual void exitBitOrExpr(TzdLangParser::BitOrExprContext * /*ctx*/) override { }

  virtual void enterUnaryExpr(TzdLangParser::UnaryExprContext * /*ctx*/) override { }
  virtual void exitUnaryExpr(TzdLangParser::UnaryExprContext * /*ctx*/) override { }

  virtual void enterLogicalAndExpr(TzdLangParser::LogicalAndExprContext * /*ctx*/) override { }
  virtual void exitLogicalAndExpr(TzdLangParser::LogicalAndExprContext * /*ctx*/) override { }

  virtual void enterIndexExpr(TzdLangParser::IndexExprContext * /*ctx*/) override { }
  virtual void exitIndexExpr(TzdLangParser::IndexExprContext * /*ctx*/) override { }

  virtual void enterPrefixExpr(TzdLangParser::PrefixExprContext * /*ctx*/) override { }
  virtual void exitPrefixExpr(TzdLangParser::PrefixExprContext * /*ctx*/) override { }

  virtual void enterPostfixExpr(TzdLangParser::PostfixExprContext * /*ctx*/) override { }
  virtual void exitPostfixExpr(TzdLangParser::PostfixExprContext * /*ctx*/) override { }

  virtual void enterPowerExpr(TzdLangParser::PowerExprContext * /*ctx*/) override { }
  virtual void exitPowerExpr(TzdLangParser::PowerExprContext * /*ctx*/) override { }

  virtual void enterMultiplicativeExpr(TzdLangParser::MultiplicativeExprContext * /*ctx*/) override { }
  virtual void exitMultiplicativeExpr(TzdLangParser::MultiplicativeExprContext * /*ctx*/) override { }

  virtual void enterLogicalOrExpr(TzdLangParser::LogicalOrExprContext * /*ctx*/) override { }
  virtual void exitLogicalOrExpr(TzdLangParser::LogicalOrExprContext * /*ctx*/) override { }

  virtual void enterEqualityExpr(TzdLangParser::EqualityExprContext * /*ctx*/) override { }
  virtual void exitEqualityExpr(TzdLangParser::EqualityExprContext * /*ctx*/) override { }

  virtual void enterAdditiveExpr(TzdLangParser::AdditiveExprContext * /*ctx*/) override { }
  virtual void exitAdditiveExpr(TzdLangParser::AdditiveExprContext * /*ctx*/) override { }

  virtual void enterCastExpr(TzdLangParser::CastExprContext * /*ctx*/) override { }
  virtual void exitCastExpr(TzdLangParser::CastExprContext * /*ctx*/) override { }

  virtual void enterShiftExpr(TzdLangParser::ShiftExprContext * /*ctx*/) override { }
  virtual void exitShiftExpr(TzdLangParser::ShiftExprContext * /*ctx*/) override { }

  virtual void enterBitXorExpr(TzdLangParser::BitXorExprContext * /*ctx*/) override { }
  virtual void exitBitXorExpr(TzdLangParser::BitXorExprContext * /*ctx*/) override { }

  virtual void enterBoolTrueExpr(TzdLangParser::BoolTrueExprContext * /*ctx*/) override { }
  virtual void exitBoolTrueExpr(TzdLangParser::BoolTrueExprContext * /*ctx*/) override { }

  virtual void enterStringExpr(TzdLangParser::StringExprContext * /*ctx*/) override { }
  virtual void exitStringExpr(TzdLangParser::StringExprContext * /*ctx*/) override { }

  virtual void enterFloatExpr(TzdLangParser::FloatExprContext * /*ctx*/) override { }
  virtual void exitFloatExpr(TzdLangParser::FloatExprContext * /*ctx*/) override { }

  virtual void enterBoolFalseExpr(TzdLangParser::BoolFalseExprContext * /*ctx*/) override { }
  virtual void exitBoolFalseExpr(TzdLangParser::BoolFalseExprContext * /*ctx*/) override { }

  virtual void enterIdExpr(TzdLangParser::IdExprContext * /*ctx*/) override { }
  virtual void exitIdExpr(TzdLangParser::IdExprContext * /*ctx*/) override { }

  virtual void enterSuperExpr(TzdLangParser::SuperExprContext * /*ctx*/) override { }
  virtual void exitSuperExpr(TzdLangParser::SuperExprContext * /*ctx*/) override { }

  virtual void enterGpuLaunchExpr(TzdLangParser::GpuLaunchExprContext * /*ctx*/) override { }
  virtual void exitGpuLaunchExpr(TzdLangParser::GpuLaunchExprContext * /*ctx*/) override { }

  virtual void enterLambdaExpr(TzdLangParser::LambdaExprContext * /*ctx*/) override { }
  virtual void exitLambdaExpr(TzdLangParser::LambdaExprContext * /*ctx*/) override { }

  virtual void enterNullExpr(TzdLangParser::NullExprContext * /*ctx*/) override { }
  virtual void exitNullExpr(TzdLangParser::NullExprContext * /*ctx*/) override { }

  virtual void enterPrintFunExpr(TzdLangParser::PrintFunExprContext * /*ctx*/) override { }
  virtual void exitPrintFunExpr(TzdLangParser::PrintFunExprContext * /*ctx*/) override { }

  virtual void enterArrayLiteralExpr(TzdLangParser::ArrayLiteralExprContext * /*ctx*/) override { }
  virtual void exitArrayLiteralExpr(TzdLangParser::ArrayLiteralExprContext * /*ctx*/) override { }

  virtual void enterMapLiteralExpr(TzdLangParser::MapLiteralExprContext * /*ctx*/) override { }
  virtual void exitMapLiteralExpr(TzdLangParser::MapLiteralExprContext * /*ctx*/) override { }

  virtual void enterNewExpr(TzdLangParser::NewExprContext * /*ctx*/) override { }
  virtual void exitNewExpr(TzdLangParser::NewExprContext * /*ctx*/) override { }

  virtual void enterTupleLiteralExpr(TzdLangParser::TupleLiteralExprContext * /*ctx*/) override { }
  virtual void exitTupleLiteralExpr(TzdLangParser::TupleLiteralExprContext * /*ctx*/) override { }

  virtual void enterCallExpr(TzdLangParser::CallExprContext * /*ctx*/) override { }
  virtual void exitCallExpr(TzdLangParser::CallExprContext * /*ctx*/) override { }

  virtual void enterIntExpr(TzdLangParser::IntExprContext * /*ctx*/) override { }
  virtual void exitIntExpr(TzdLangParser::IntExprContext * /*ctx*/) override { }

  virtual void enterParenExpr(TzdLangParser::ParenExprContext * /*ctx*/) override { }
  virtual void exitParenExpr(TzdLangParser::ParenExprContext * /*ctx*/) override { }

  virtual void enterMemberAccessExpr(TzdLangParser::MemberAccessExprContext * /*ctx*/) override { }
  virtual void exitMemberAccessExpr(TzdLangParser::MemberAccessExprContext * /*ctx*/) override { }

  virtual void enterClassOverrideBlock(TzdLangParser::ClassOverrideBlockContext * /*ctx*/) override { }
  virtual void exitClassOverrideBlock(TzdLangParser::ClassOverrideBlockContext * /*ctx*/) override { }

  virtual void enterPrintFunction(TzdLangParser::PrintFunctionContext * /*ctx*/) override { }
  virtual void exitPrintFunction(TzdLangParser::PrintFunctionContext * /*ctx*/) override { }

  virtual void enterExprList(TzdLangParser::ExprListContext * /*ctx*/) override { }
  virtual void exitExprList(TzdLangParser::ExprListContext * /*ctx*/) override { }

  virtual void enterMapEntryList(TzdLangParser::MapEntryListContext * /*ctx*/) override { }
  virtual void exitMapEntryList(TzdLangParser::MapEntryListContext * /*ctx*/) override { }

  virtual void enterMapEntry(TzdLangParser::MapEntryContext * /*ctx*/) override { }
  virtual void exitMapEntry(TzdLangParser::MapEntryContext * /*ctx*/) override { }

  virtual void enterMapKey(TzdLangParser::MapKeyContext * /*ctx*/) override { }
  virtual void exitMapKey(TzdLangParser::MapKeyContext * /*ctx*/) override { }

  virtual void enterGpuLaunchConfig(TzdLangParser::GpuLaunchConfigContext * /*ctx*/) override { }
  virtual void exitGpuLaunchConfig(TzdLangParser::GpuLaunchConfigContext * /*ctx*/) override { }

  virtual void enterTypeType(TzdLangParser::TypeTypeContext * /*ctx*/) override { }
  virtual void exitTypeType(TzdLangParser::TypeTypeContext * /*ctx*/) override { }


  virtual void enterEveryRule(antlr4::ParserRuleContext * /*ctx*/) override { }
  virtual void exitEveryRule(antlr4::ParserRuleContext * /*ctx*/) override { }
  virtual void visitTerminal(antlr4::tree::TerminalNode * /*node*/) override { }
  virtual void visitErrorNode(antlr4::tree::ErrorNode * /*node*/) override { }

};

