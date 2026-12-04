grammar TzdLang;

// --- 1. ??????? ---
program
    : statement* EOF
    ;

// --- 2. ???????? ---
qualifiedName
    : IDENTIFIER ('.' IDENTIFIER)*
    ;

// --- 3. ??? (Statement) ---
statement
    : block                                                                 # BlockStmt
    | classDeclaration                                                      # ClassDeclStmt
    | moduleDeclaration                                                     # ModuleDeclStmt
    | annotationDeclaration                                                 # AnnotationDeclStmt
    | enumDeclaration                                                       # EnumDeclStmt
    | functionDeclaration                                                   # FunDeclStmt
    | nativeFunctionDeclaration                                             # NativeFunDeclStmt
    | KW_VAR? '(' IDENTIFIER (',' IDENTIFIER)+ ')' ASSIGN expression ';'    # TupleUnpackStmt
    | variableDeclaration ';'                                               # VarDeclStmt
    | importStatement                                                       # ImportStmt
    | KW_RET expression? ';'                                                # ReturnStmt
    | KW_IF '(' expression ')' statement (KW_ELSE statement)?               # IfStmt
    | KW_WHILE '(' expression ')' statement                                 # WhileStmt
    | KW_FOR '(' forInit? ';' cond=expression? ';' step=expression? ')' statement # ForStmt
    | KW_FOR '(' forEachInit ':' expression ')' statement                   # ForEachStmt
    | KW_BREAK ';'                                                          # BreakStmt
    | KW_CONTINUE ';'                                                       # ContinueStmt
    | KW_SWITCH '(' expression ')' '{' switchCase* switchDefault? '}'     # SwitchStmt
    | KW_TRY block KW_CATCH '(' IDENTIFIER ')' block                       # TryCatchStmt
    | KW_THROW expression ';'                                               # ThrowStmt
    | expression ';'                                                        # ExprStmt
    | ';'                                                                   # EmptyStmt
    ;

switchCase
    : KW_CASE expression ':' statement*
    ;

switchDefault
    : KW_DEFAULT ':' statement*
    ;

// --- 4. OOP ???? ---

// ?????: class @Name(args)
annotationDeclaration
    : KW_CLASS '@' IDENTIFIER '(' paramList? ')' 
    ;

// ??????
enumDeclaration
    : KW_ENUM IDENTIFIER '{' enumList? '}'
    ;
enumList : IDENTIFIER (',' IDENTIFIER)* ;

// ????
// ???: class org.tzd.Test : Parent {} 
// ???: class Test extends org.tzd.Base {}
classDeclaration
    : annotationUsage? KW_CLASS qualifiedName (':' qualifiedName)? '{' classBody '}' 
    | annotationUsage? KW_CLASS qualifiedName (KW_EXTENDS qualifiedName)? '{' classBody '}'
    ;

classBody : classMember* ;

classMember
    : annotationUsage? accessModifier? memberDecl
    | nativeFunctionDeclaration
    ;

memberDecl
    // ??????: var int bb;
    : KW_VAR typeType IDENTIFIER (ASSIGN expression)? ';'            # FieldVarDecl
    // ??????: let int bb; (let????????????????)
    | KW_LET typeType IDENTIFIER (ASSIGN expression)? ';'            # FieldLetDecl
    // ???????: const bb = 0;
    | KW_CONST IDENTIFIER (':' typeType)? ASSIGN expression ';'      # FieldConstDecl
    // ???????
    | KW_STATIC KW_FUN IDENTIFIER '(' paramList? ')' (ARROW typeType)? block           # MethodStaticDecl
    // 抽象方法
    | KW_ABSTRACT KW_FUN IDENTIFIER '(' paramList? ')' (ARROW typeType)? ';'           # MethodAbstractDecl
    // 普通实例方法
    | KW_FUN IDENTIFIER '(' paramList? ')' (ARROW typeType)? block                     # MethodDecl
    // ??????: Test() {} (??????????????????????��????)
    | IDENTIFIER '(' paramList? ')' block                            # ConstructorDecl
    ;

annotationUsage : '@' IDENTIFIER ('(' exprList? ')')? ;

accessModifier : KW_PUBLIC | KW_PRIVATE | KW_PROTECTED ;


// ???????
functionDeclaration
    : annotationUsage? KW_FUN IDENTIFIER '(' paramList? ')' (ARROW typeType)? block
    ;

// Native 函数声明
nativeFunctionDeclaration
    : annotationUsage? KW_NATIVE KW_FUN IDENTIFIER '(' paramList? ')' (ARROW typeType)?
      '(' nativeAttrList? ')' ';'
    ;
nativeAttrList : nativeAttr (',' nativeAttr)* ;
nativeAttr : (IDENTIFIER | nativePropKey) '=' (STRING | INTEGER) ;
nativePropKey : T_INT | T_STRING | T_FLOAT | T_BOOL | T_VOID | T_PTR | T_FUNCTION | KW_RET | 'type' | 'fun' | 'dll' | 'prototype';

// ??????????? (???????)
variableDeclaration
    : typeType IDENTIFIER ('=' expression)?        // int a = 1;
    | KW_VAR IDENTIFIER ('=' expression)?          // var a = 1; (??????)
    | IDENTIFIER ':' typeType ('=' expression)?    // a : int = 1; (???????)
    ;

forInit : variableDeclaration | expression ;
forEachInit : (typeType | KW_VAR)? IDENTIFIER ;
moduleDeclaration
    : {_input->LT(1)->getText() == "module"}? IDENTIFIER qualifiedName block
    ;
importStatement : KW_IMPORT STRING (IDENTIFIER qualifiedName)? (IDENTIFIER IDENTIFIER)? ';' ;
paramList : param (',' param)* ;
param : typeType ELLIPSIS IDENTIFIER
      | ELLIPSIS IDENTIFIER
      | typeType IDENTIFIER
      | (IDENTIFIER | T_INT | T_STRING | T_FLOAT | T_BOOL | T_VOID | T_PTR | T_FUNCTION | KW_RET) (':' typeType)? ;
block : '{' statement* '}' ;

// --- 5. ????? (Expression) ---
expression
    : '(' typeType ')' expression                   # CastExpr
    | expression '[' expression ']'                  # IndexExpr
    | expression (INC | DEC)                         # PostfixExpr
    | <assoc=right> expression POW expression        # PowerExpr
    | (INC | DEC) expression                         # PrefixExpr
    | (PLUS | MINUS | NOT | BIT_NOT | GXXX) expression # UnaryExpr
    // ??????: obj in org.tzd.Test ?? val in int
    | expression KW_IN (qualifiedName | typeType)    # TypeCheckExpr  
    | expression (MUL | DIV | MOD) expression         # MultiplicativeExpr
    | expression (PLUS | MINUS) expression           # AdditiveExpr
    | expression (SHL | SHR | USHR) expression       # ShiftExpr
    | expression (GT | LT | GE | LE) expression       # RelationalExpr
    | expression (EEQ | NEQ) expression               # EqualityExpr
    | expression BIT_AND expression                  # BitAndExpr
    | expression BIT_XOR expression                  # BitXorExpr
    | expression BIT_OR expression                   # BitOrExpr
    | expression AND expression                      # LogicalAndExpr
    | expression OR expression                       # LogicalOrExpr
    | <assoc=right> expression 
      (ASSIGN | PLUS_ASSIGN | MIN_ASSIGN | MUL_ASSIGN | DIV_ASSIGN | MOD_ASSIGN | AND_ASSIGN | OR_ASSIGN | XOR_ASSIGN | SHL_ASSIGN | SHR_ASSIGN | USHR_ASSIGN) 
      expression                                     # AssignmentExpr
    | atom                                           # AtomExpr
    ;

atom
    : '(' expression ')'                               # ParenExpr
    | '(' expression ',' expression (',' expression)* ')' # TupleLiteralExpr
    | '[' exprList? ']'                                # ArrayLiteralExpr
    | '{' mapEntryList? '}'                            # MapLiteralExpr
    | '{' exprList? '}'                                # ArrayLiteralExpr
    | INTEGER                                          # IntExpr
    | FLOAT                                            # FloatExpr
    | STRING                                           # StringExpr
    | KW_TRUE                                          # BoolTrueExpr
    | KW_FALSE                                         # BoolFalseExpr
    | KW_NULL                                          # NullExpr
    | IDENTIFIER                                       # IdExpr
    | KW_SUPER '(' exprList? ')'                       # SuperExpr    
    | printFunction                                    # PrintFunExpr
    | atom '(' exprList? ')'                           # CallExpr 
    | atom TRIPLE_LT gpuLaunchConfig? USHR '(' exprList? ')' # GpuLaunchExpr
    | atom '.' IDENTIFIER                              # MemberAccessExpr
    // New: new org.tzd.Test() { ... }
    | KW_NEW qualifiedName '(' exprList? ')' classOverrideBlock? # NewExpr 
    | KW_FUN '(' paramList? ')' (ARROW typeType)? block                  # LambdaExpr
    ;

classOverrideBlock : '{' classMember* '}' ;

printFunction : KW_PRINT '(' exprList? ')' ;
exprList : expression (',' expression)* ;
mapEntryList : mapEntry (',' mapEntry)* ','? ;
mapEntry : mapKey ':' expression ;
mapKey : STRING | IDENTIFIER | INTEGER | '(' expression ')' ;
gpuLaunchConfig : mapEntryList | exprList ;


// ???????
typeType 
    : T_INT | T_FLOAT | T_STRING | T_BOOL | T_VOID | T_PTR | T_FUNCTION
    | qualifiedName  // 类型限定名 (如 org.tzd.Test)
    | typeType '[' ']' 
    ;

// --- 6. ??????? (Lexer) ---
KW_VAR : 'var';
KW_CONST : 'const';
KW_LET : 'let';
KW_STATIC : 'static';
KW_ABSTRACT : 'abstract';
KW_ENUM : 'enum';
KW_IN : 'in';
KW_SUPER : 'super';

KW_NATIVE : 'native';
KW_IMPORT : 'import';
KW_PRINT : 'print' | 'printf' | 'out';
KW_CLASS : 'class';
KW_EXTENDS : 'extends';
KW_PUBLIC : 'public';
KW_PRIVATE : 'private';
KW_PROTECTED : 'protected';
KW_FUN : 'fun';
KW_RET : 'return' | 'ret';
KW_IF : 'if';
KW_ELSE : 'else';
KW_WHILE : 'while';
KW_FOR : 'for';
KW_BREAK : 'break';
KW_CONTINUE : 'continue';
KW_SWITCH : 'switch';
KW_CASE : 'case';
KW_DEFAULT : 'default';
KW_NEW : 'new';
KW_TRUE : 'true';
KW_FALSE : 'false';
KW_NULL : 'null';
KW_THROW : 'throw';
KW_TRY : 'try';
KW_CATCH : 'catch';

T_INT : 'int';
T_FLOAT : 'float';
T_STRING : 'string';
T_BOOL : 'bool';
T_VOID : 'void';
T_PTR    : 'ptr' | 'pointer' | 'hwnd';
T_FUNCTION : 'function' | 'fn';

INC : '++'; DEC : '--';
GXXX : 'gxxx';
TRIPLE_LT : '<<<';
USHR_ASSIGN : '>>>=';
SHR_ASSIGN  : '>>=';
SHL_ASSIGN  : '<<=';
USHR        : '>>>';
SHR         : '>>';
SHL         : '<<';
AND_ASSIGN  : '&=';
OR_ASSIGN   : '|=';
XOR_ASSIGN  : '^=';
MOD_ASSIGN  : '%=';
PLUS_ASSIGN : '+=';
MIN_ASSIGN  : '-=';
MUL_ASSIGN  : '*=';
DIV_ASSIGN  : '/=';
EEQ         : '==';
NEQ         : '!=';
GE          : '>=';
LE          : '<=';
AND         : '&&';
OR          : '||';
POW         : '**';
BIT_NOT     : '~';
BIT_AND     : '&';
BIT_OR      : '|';
BIT_XOR     : '^';
ARROW       : '->';
PLUS        : '+';
MINUS       : '-';
MUL         : '*';
DIV         : '/';
MOD         : '%';
NOT         : '!';
GT          : '>';
LT          : '<';
ASSIGN      : '=';
ELLIPSIS    : '...';

IDENTIFIER : [a-zA-Z_] [a-zA-Z0-9_]* ;
INTEGER : [0-9]+ | '0' [xX] [0-9a-fA-F]+ ;
FLOAT : [0-9]+ '.' [0-9]+ ;
STRING : ('"' ( '\\' . | ~["\\] )* '"' | '\'' ( '\\' . | ~['\\] )* '\'') ;
LINE_COMMENT : '//' ~[\r\n]* -> skip ;
BLOCK_COMMENT : '/*' .*? '*/' -> skip ;
WS : [ \t\r\n]+ -> skip ;