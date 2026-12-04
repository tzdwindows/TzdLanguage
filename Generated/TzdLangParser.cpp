
// Generated from Grammar/TzdLang.g4 by ANTLR 4.13.1


#include "TzdLangListener.h"
#include "TzdLangVisitor.h"

#include "TzdLangParser.h"


using namespace antlrcpp;

using namespace antlr4;

namespace {

struct TzdLangParserStaticData final {
  TzdLangParserStaticData(std::vector<std::string> ruleNames,
                        std::vector<std::string> literalNames,
                        std::vector<std::string> symbolicNames)
      : ruleNames(std::move(ruleNames)), literalNames(std::move(literalNames)),
        symbolicNames(std::move(symbolicNames)),
        vocabulary(this->literalNames, this->symbolicNames) {}

  TzdLangParserStaticData(const TzdLangParserStaticData&) = delete;
  TzdLangParserStaticData(TzdLangParserStaticData&&) = delete;
  TzdLangParserStaticData& operator=(const TzdLangParserStaticData&) = delete;
  TzdLangParserStaticData& operator=(TzdLangParserStaticData&&) = delete;

  std::vector<antlr4::dfa::DFA> decisionToDFA;
  antlr4::atn::PredictionContextCache sharedContextCache;
  const std::vector<std::string> ruleNames;
  const std::vector<std::string> literalNames;
  const std::vector<std::string> symbolicNames;
  const antlr4::dfa::Vocabulary vocabulary;
  antlr4::atn::SerializedATNView serializedATN;
  std::unique_ptr<antlr4::atn::ATN> atn;
};

::antlr4::internal::OnceFlag tzdlangParserOnceFlag;
#if ANTLR4_USE_THREAD_LOCAL_CACHE
static thread_local
#endif
TzdLangParserStaticData *tzdlangParserStaticData = nullptr;

void tzdlangParserInitialize() {
#if ANTLR4_USE_THREAD_LOCAL_CACHE
  if (tzdlangParserStaticData != nullptr) {
    return;
  }
#else
  assert(tzdlangParserStaticData == nullptr);
#endif
  auto staticData = std::make_unique<TzdLangParserStaticData>(
    std::vector<std::string>{
      "program", "qualifiedName", "statement", "switchCase", "switchDefault", 
      "annotationDeclaration", "enumDeclaration", "enumList", "classDeclaration", 
      "classBody", "classMember", "memberDecl", "annotationUsage", "accessModifier", 
      "functionDeclaration", "nativeFunctionDeclaration", "nativeAttrList", 
      "nativeAttr", "nativePropKey", "variableDeclaration", "forInit", "forEachInit", 
      "moduleDeclaration", "importStatement", "paramList", "param", "block", 
      "expression", "atom", "classOverrideBlock", "printFunction", "exprList", 
      "mapEntryList", "mapEntry", "mapKey", "gpuLaunchConfig", "typeType"
    },
    std::vector<std::string>{
      "", "'.'", "'('", "','", "')'", "';'", "':'", "'{'", "'}'", "'@'", 
      "'type'", "'dll'", "'prototype'", "'['", "']'", "'var'", "'const'", 
      "'let'", "'static'", "'abstract'", "'enum'", "'in'", "'super'", "'native'", 
      "'import'", "", "'class'", "'extends'", "'public'", "'private'", "'protected'", 
      "'fun'", "", "'if'", "'else'", "'while'", "'for'", "'break'", "'continue'", 
      "'switch'", "'case'", "'default'", "'new'", "'true'", "'false'", "'null'", 
      "'throw'", "'try'", "'catch'", "'int'", "'float'", "'string'", "'bool'", 
      "'void'", "", "", "'++'", "'--'", "'gxxx'", "'<<<'", "'>>>='", "'>>='", 
      "'<<='", "'>>>'", "'>>'", "'<<'", "'&='", "'|='", "'^='", "'%='", 
      "'+='", "'-='", "'*='", "'/='", "'=='", "'!='", "'>='", "'<='", "'&&'", 
      "'||'", "'**'", "'~'", "'&'", "'|'", "'^'", "'->'", "'+'", "'-'", 
      "'*'", "'/'", "'%'", "'!'", "'>'", "'<'", "'='", "'...'"
    },
    std::vector<std::string>{
      "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "KW_VAR", 
      "KW_CONST", "KW_LET", "KW_STATIC", "KW_ABSTRACT", "KW_ENUM", "KW_IN", 
      "KW_SUPER", "KW_NATIVE", "KW_IMPORT", "KW_PRINT", "KW_CLASS", "KW_EXTENDS", 
      "KW_PUBLIC", "KW_PRIVATE", "KW_PROTECTED", "KW_FUN", "KW_RET", "KW_IF", 
      "KW_ELSE", "KW_WHILE", "KW_FOR", "KW_BREAK", "KW_CONTINUE", "KW_SWITCH", 
      "KW_CASE", "KW_DEFAULT", "KW_NEW", "KW_TRUE", "KW_FALSE", "KW_NULL", 
      "KW_THROW", "KW_TRY", "KW_CATCH", "T_INT", "T_FLOAT", "T_STRING", 
      "T_BOOL", "T_VOID", "T_PTR", "T_FUNCTION", "INC", "DEC", "GXXX", "TRIPLE_LT", 
      "USHR_ASSIGN", "SHR_ASSIGN", "SHL_ASSIGN", "USHR", "SHR", "SHL", "AND_ASSIGN", 
      "OR_ASSIGN", "XOR_ASSIGN", "MOD_ASSIGN", "PLUS_ASSIGN", "MIN_ASSIGN", 
      "MUL_ASSIGN", "DIV_ASSIGN", "EEQ", "NEQ", "GE", "LE", "AND", "OR", 
      "POW", "BIT_NOT", "BIT_AND", "BIT_OR", "BIT_XOR", "ARROW", "PLUS", 
      "MINUS", "MUL", "DIV", "MOD", "NOT", "GT", "LT", "ASSIGN", "ELLIPSIS", 
      "IDENTIFIER", "INTEGER", "FLOAT", "STRING", "LINE_COMMENT", "BLOCK_COMMENT", 
      "WS"
    }
  );
  static const int32_t serializedATNSegment[] = {
  	4,1,102,740,2,0,7,0,2,1,7,1,2,2,7,2,2,3,7,3,2,4,7,4,2,5,7,5,2,6,7,6,2,
  	7,7,7,2,8,7,8,2,9,7,9,2,10,7,10,2,11,7,11,2,12,7,12,2,13,7,13,2,14,7,
  	14,2,15,7,15,2,16,7,16,2,17,7,17,2,18,7,18,2,19,7,19,2,20,7,20,2,21,7,
  	21,2,22,7,22,2,23,7,23,2,24,7,24,2,25,7,25,2,26,7,26,2,27,7,27,2,28,7,
  	28,2,29,7,29,2,30,7,30,2,31,7,31,2,32,7,32,2,33,7,33,2,34,7,34,2,35,7,
  	35,2,36,7,36,1,0,5,0,76,8,0,10,0,12,0,79,9,0,1,0,1,0,1,1,1,1,1,1,5,1,
  	86,8,1,10,1,12,1,89,9,1,1,2,1,2,1,2,1,2,1,2,1,2,1,2,1,2,3,2,99,8,2,1,
  	2,1,2,1,2,1,2,4,2,105,8,2,11,2,12,2,106,1,2,1,2,1,2,1,2,1,2,1,2,1,2,1,
  	2,1,2,1,2,1,2,3,2,120,8,2,1,2,1,2,1,2,1,2,1,2,1,2,1,2,1,2,3,2,130,8,2,
  	1,2,1,2,1,2,1,2,1,2,1,2,1,2,1,2,1,2,3,2,141,8,2,1,2,1,2,3,2,145,8,2,1,
  	2,1,2,3,2,149,8,2,1,2,1,2,1,2,1,2,1,2,1,2,1,2,1,2,1,2,1,2,1,2,1,2,1,2,
  	1,2,1,2,1,2,1,2,1,2,1,2,1,2,5,2,171,8,2,10,2,12,2,174,9,2,1,2,3,2,177,
  	8,2,1,2,1,2,1,2,1,2,1,2,1,2,1,2,1,2,1,2,1,2,1,2,1,2,1,2,1,2,1,2,1,2,1,
  	2,1,2,3,2,197,8,2,1,3,1,3,1,3,1,3,5,3,203,8,3,10,3,12,3,206,9,3,1,4,1,
  	4,1,4,5,4,211,8,4,10,4,12,4,214,9,4,1,5,1,5,1,5,1,5,1,5,3,5,221,8,5,1,
  	5,1,5,1,6,1,6,1,6,1,6,3,6,229,8,6,1,6,1,6,1,7,1,7,1,7,5,7,236,8,7,10,
  	7,12,7,239,9,7,1,8,3,8,242,8,8,1,8,1,8,1,8,1,8,3,8,248,8,8,1,8,1,8,1,
  	8,1,8,1,8,3,8,255,8,8,1,8,1,8,1,8,1,8,3,8,261,8,8,1,8,1,8,1,8,1,8,3,8,
  	267,8,8,1,9,5,9,270,8,9,10,9,12,9,273,9,9,1,10,3,10,276,8,10,1,10,3,10,
  	279,8,10,1,10,1,10,3,10,283,8,10,1,11,1,11,1,11,1,11,1,11,3,11,290,8,
  	11,1,11,1,11,1,11,1,11,1,11,1,11,1,11,3,11,299,8,11,1,11,1,11,1,11,1,
  	11,1,11,1,11,3,11,307,8,11,1,11,1,11,1,11,1,11,1,11,1,11,1,11,1,11,1,
  	11,3,11,318,8,11,1,11,1,11,1,11,3,11,323,8,11,1,11,1,11,1,11,1,11,1,11,
  	1,11,3,11,331,8,11,1,11,1,11,1,11,3,11,336,8,11,1,11,1,11,1,11,1,11,1,
  	11,3,11,343,8,11,1,11,1,11,1,11,3,11,348,8,11,1,11,1,11,1,11,1,11,3,11,
  	354,8,11,1,11,1,11,3,11,358,8,11,1,12,1,12,1,12,1,12,3,12,364,8,12,1,
  	12,3,12,367,8,12,1,13,1,13,1,14,3,14,372,8,14,1,14,1,14,1,14,1,14,3,14,
  	378,8,14,1,14,1,14,1,14,3,14,383,8,14,1,14,1,14,1,15,3,15,388,8,15,1,
  	15,1,15,1,15,1,15,1,15,3,15,395,8,15,1,15,1,15,1,15,3,15,400,8,15,1,15,
  	1,15,3,15,404,8,15,1,15,1,15,1,15,1,16,1,16,1,16,5,16,412,8,16,10,16,
  	12,16,415,9,16,1,17,1,17,3,17,419,8,17,1,17,1,17,1,17,1,18,1,18,1,19,
  	1,19,1,19,1,19,3,19,430,8,19,1,19,1,19,1,19,1,19,3,19,436,8,19,1,19,1,
  	19,1,19,1,19,1,19,3,19,443,8,19,3,19,445,8,19,1,20,1,20,3,20,449,8,20,
  	1,21,1,21,3,21,453,8,21,1,21,1,21,1,22,1,22,1,22,1,22,1,22,1,23,1,23,
  	1,23,1,23,3,23,466,8,23,1,23,1,23,3,23,470,8,23,1,23,1,23,1,24,1,24,1,
  	24,5,24,477,8,24,10,24,12,24,480,9,24,1,25,1,25,1,25,1,25,1,25,1,25,1,
  	25,1,25,1,25,1,25,1,25,1,25,3,25,494,8,25,3,25,496,8,25,1,26,1,26,5,26,
  	500,8,26,10,26,12,26,503,9,26,1,26,1,26,1,27,1,27,1,27,1,27,1,27,1,27,
  	1,27,1,27,1,27,1,27,1,27,3,27,518,8,27,1,27,1,27,1,27,1,27,1,27,1,27,
  	1,27,1,27,1,27,1,27,1,27,1,27,1,27,1,27,1,27,1,27,1,27,1,27,1,27,1,27,
  	1,27,1,27,1,27,1,27,1,27,1,27,1,27,1,27,1,27,1,27,1,27,1,27,1,27,1,27,
  	1,27,1,27,1,27,1,27,1,27,1,27,1,27,1,27,1,27,1,27,1,27,1,27,1,27,3,27,
  	567,8,27,5,27,569,8,27,10,27,12,27,572,9,27,1,28,1,28,1,28,1,28,1,28,
  	1,28,1,28,1,28,1,28,1,28,1,28,5,28,585,8,28,10,28,12,28,588,9,28,1,28,
  	1,28,1,28,1,28,3,28,594,8,28,1,28,1,28,1,28,3,28,599,8,28,1,28,1,28,1,
  	28,3,28,604,8,28,1,28,1,28,1,28,1,28,1,28,1,28,1,28,1,28,1,28,1,28,1,
  	28,3,28,617,8,28,1,28,1,28,1,28,1,28,1,28,1,28,3,28,625,8,28,1,28,1,28,
  	3,28,629,8,28,1,28,1,28,1,28,3,28,634,8,28,1,28,1,28,1,28,3,28,639,8,
  	28,1,28,3,28,642,8,28,1,28,1,28,1,28,3,28,647,8,28,1,28,1,28,1,28,1,28,
  	3,28,653,8,28,1,28,1,28,1,28,3,28,658,8,28,1,28,1,28,1,28,1,28,5,28,664,
  	8,28,10,28,12,28,667,9,28,1,29,1,29,5,29,671,8,29,10,29,12,29,674,9,29,
  	1,29,1,29,1,30,1,30,1,30,3,30,681,8,30,1,30,1,30,1,31,1,31,1,31,5,31,
  	688,8,31,10,31,12,31,691,9,31,1,32,1,32,1,32,5,32,696,8,32,10,32,12,32,
  	699,9,32,1,32,3,32,702,8,32,1,33,1,33,1,33,1,33,1,34,1,34,1,34,1,34,1,
  	34,1,34,1,34,3,34,715,8,34,1,35,1,35,3,35,719,8,35,1,36,1,36,1,36,1,36,
  	1,36,1,36,1,36,1,36,1,36,3,36,730,8,36,1,36,1,36,1,36,5,36,735,8,36,10,
  	36,12,36,738,9,36,1,36,0,3,54,56,72,37,0,2,4,6,8,10,12,14,16,18,20,22,
  	24,26,28,30,32,34,36,38,40,42,44,46,48,50,52,54,56,58,60,62,64,66,68,
  	70,72,0,12,1,0,28,30,2,0,97,97,99,99,3,0,10,12,31,32,49,55,3,0,32,32,
  	49,55,96,96,1,0,56,57,4,0,58,58,81,81,86,87,91,91,1,0,88,90,1,0,86,87,
  	1,0,63,65,2,0,76,77,92,93,1,0,74,75,3,0,60,62,66,73,94,94,857,0,77,1,
  	0,0,0,2,82,1,0,0,0,4,196,1,0,0,0,6,198,1,0,0,0,8,207,1,0,0,0,10,215,1,
  	0,0,0,12,224,1,0,0,0,14,232,1,0,0,0,16,266,1,0,0,0,18,271,1,0,0,0,20,
  	282,1,0,0,0,22,357,1,0,0,0,24,359,1,0,0,0,26,368,1,0,0,0,28,371,1,0,0,
  	0,30,387,1,0,0,0,32,408,1,0,0,0,34,418,1,0,0,0,36,423,1,0,0,0,38,444,
  	1,0,0,0,40,448,1,0,0,0,42,452,1,0,0,0,44,456,1,0,0,0,46,461,1,0,0,0,48,
  	473,1,0,0,0,50,495,1,0,0,0,52,497,1,0,0,0,54,517,1,0,0,0,56,641,1,0,0,
  	0,58,668,1,0,0,0,60,677,1,0,0,0,62,684,1,0,0,0,64,692,1,0,0,0,66,703,
  	1,0,0,0,68,714,1,0,0,0,70,718,1,0,0,0,72,729,1,0,0,0,74,76,3,4,2,0,75,
  	74,1,0,0,0,76,79,1,0,0,0,77,75,1,0,0,0,77,78,1,0,0,0,78,80,1,0,0,0,79,
  	77,1,0,0,0,80,81,5,0,0,1,81,1,1,0,0,0,82,87,5,96,0,0,83,84,5,1,0,0,84,
  	86,5,96,0,0,85,83,1,0,0,0,86,89,1,0,0,0,87,85,1,0,0,0,87,88,1,0,0,0,88,
  	3,1,0,0,0,89,87,1,0,0,0,90,197,3,52,26,0,91,197,3,16,8,0,92,197,3,44,
  	22,0,93,197,3,10,5,0,94,197,3,12,6,0,95,197,3,28,14,0,96,197,3,30,15,
  	0,97,99,5,15,0,0,98,97,1,0,0,0,98,99,1,0,0,0,99,100,1,0,0,0,100,101,5,
  	2,0,0,101,104,5,96,0,0,102,103,5,3,0,0,103,105,5,96,0,0,104,102,1,0,0,
  	0,105,106,1,0,0,0,106,104,1,0,0,0,106,107,1,0,0,0,107,108,1,0,0,0,108,
  	109,5,4,0,0,109,110,5,94,0,0,110,111,3,54,27,0,111,112,5,5,0,0,112,197,
  	1,0,0,0,113,114,3,38,19,0,114,115,5,5,0,0,115,197,1,0,0,0,116,197,3,46,
  	23,0,117,119,5,32,0,0,118,120,3,54,27,0,119,118,1,0,0,0,119,120,1,0,0,
  	0,120,121,1,0,0,0,121,197,5,5,0,0,122,123,5,33,0,0,123,124,5,2,0,0,124,
  	125,3,54,27,0,125,126,5,4,0,0,126,129,3,4,2,0,127,128,5,34,0,0,128,130,
  	3,4,2,0,129,127,1,0,0,0,129,130,1,0,0,0,130,197,1,0,0,0,131,132,5,35,
  	0,0,132,133,5,2,0,0,133,134,3,54,27,0,134,135,5,4,0,0,135,136,3,4,2,0,
  	136,197,1,0,0,0,137,138,5,36,0,0,138,140,5,2,0,0,139,141,3,40,20,0,140,
  	139,1,0,0,0,140,141,1,0,0,0,141,142,1,0,0,0,142,144,5,5,0,0,143,145,3,
  	54,27,0,144,143,1,0,0,0,144,145,1,0,0,0,145,146,1,0,0,0,146,148,5,5,0,
  	0,147,149,3,54,27,0,148,147,1,0,0,0,148,149,1,0,0,0,149,150,1,0,0,0,150,
  	151,5,4,0,0,151,197,3,4,2,0,152,153,5,36,0,0,153,154,5,2,0,0,154,155,
  	3,42,21,0,155,156,5,6,0,0,156,157,3,54,27,0,157,158,5,4,0,0,158,159,3,
  	4,2,0,159,197,1,0,0,0,160,161,5,37,0,0,161,197,5,5,0,0,162,163,5,38,0,
  	0,163,197,5,5,0,0,164,165,5,39,0,0,165,166,5,2,0,0,166,167,3,54,27,0,
  	167,168,5,4,0,0,168,172,5,7,0,0,169,171,3,6,3,0,170,169,1,0,0,0,171,174,
  	1,0,0,0,172,170,1,0,0,0,172,173,1,0,0,0,173,176,1,0,0,0,174,172,1,0,0,
  	0,175,177,3,8,4,0,176,175,1,0,0,0,176,177,1,0,0,0,177,178,1,0,0,0,178,
  	179,5,8,0,0,179,197,1,0,0,0,180,181,5,47,0,0,181,182,3,52,26,0,182,183,
  	5,48,0,0,183,184,5,2,0,0,184,185,5,96,0,0,185,186,5,4,0,0,186,187,3,52,
  	26,0,187,197,1,0,0,0,188,189,5,46,0,0,189,190,3,54,27,0,190,191,5,5,0,
  	0,191,197,1,0,0,0,192,193,3,54,27,0,193,194,5,5,0,0,194,197,1,0,0,0,195,
  	197,5,5,0,0,196,90,1,0,0,0,196,91,1,0,0,0,196,92,1,0,0,0,196,93,1,0,0,
  	0,196,94,1,0,0,0,196,95,1,0,0,0,196,96,1,0,0,0,196,98,1,0,0,0,196,113,
  	1,0,0,0,196,116,1,0,0,0,196,117,1,0,0,0,196,122,1,0,0,0,196,131,1,0,0,
  	0,196,137,1,0,0,0,196,152,1,0,0,0,196,160,1,0,0,0,196,162,1,0,0,0,196,
  	164,1,0,0,0,196,180,1,0,0,0,196,188,1,0,0,0,196,192,1,0,0,0,196,195,1,
  	0,0,0,197,5,1,0,0,0,198,199,5,40,0,0,199,200,3,54,27,0,200,204,5,6,0,
  	0,201,203,3,4,2,0,202,201,1,0,0,0,203,206,1,0,0,0,204,202,1,0,0,0,204,
  	205,1,0,0,0,205,7,1,0,0,0,206,204,1,0,0,0,207,208,5,41,0,0,208,212,5,
  	6,0,0,209,211,3,4,2,0,210,209,1,0,0,0,211,214,1,0,0,0,212,210,1,0,0,0,
  	212,213,1,0,0,0,213,9,1,0,0,0,214,212,1,0,0,0,215,216,5,26,0,0,216,217,
  	5,9,0,0,217,218,5,96,0,0,218,220,5,2,0,0,219,221,3,48,24,0,220,219,1,
  	0,0,0,220,221,1,0,0,0,221,222,1,0,0,0,222,223,5,4,0,0,223,11,1,0,0,0,
  	224,225,5,20,0,0,225,226,5,96,0,0,226,228,5,7,0,0,227,229,3,14,7,0,228,
  	227,1,0,0,0,228,229,1,0,0,0,229,230,1,0,0,0,230,231,5,8,0,0,231,13,1,
  	0,0,0,232,237,5,96,0,0,233,234,5,3,0,0,234,236,5,96,0,0,235,233,1,0,0,
  	0,236,239,1,0,0,0,237,235,1,0,0,0,237,238,1,0,0,0,238,15,1,0,0,0,239,
  	237,1,0,0,0,240,242,3,24,12,0,241,240,1,0,0,0,241,242,1,0,0,0,242,243,
  	1,0,0,0,243,244,5,26,0,0,244,247,3,2,1,0,245,246,5,6,0,0,246,248,3,2,
  	1,0,247,245,1,0,0,0,247,248,1,0,0,0,248,249,1,0,0,0,249,250,5,7,0,0,250,
  	251,3,18,9,0,251,252,5,8,0,0,252,267,1,0,0,0,253,255,3,24,12,0,254,253,
  	1,0,0,0,254,255,1,0,0,0,255,256,1,0,0,0,256,257,5,26,0,0,257,260,3,2,
  	1,0,258,259,5,27,0,0,259,261,3,2,1,0,260,258,1,0,0,0,260,261,1,0,0,0,
  	261,262,1,0,0,0,262,263,5,7,0,0,263,264,3,18,9,0,264,265,5,8,0,0,265,
  	267,1,0,0,0,266,241,1,0,0,0,266,254,1,0,0,0,267,17,1,0,0,0,268,270,3,
  	20,10,0,269,268,1,0,0,0,270,273,1,0,0,0,271,269,1,0,0,0,271,272,1,0,0,
  	0,272,19,1,0,0,0,273,271,1,0,0,0,274,276,3,24,12,0,275,274,1,0,0,0,275,
  	276,1,0,0,0,276,278,1,0,0,0,277,279,3,26,13,0,278,277,1,0,0,0,278,279,
  	1,0,0,0,279,280,1,0,0,0,280,283,3,22,11,0,281,283,3,30,15,0,282,275,1,
  	0,0,0,282,281,1,0,0,0,283,21,1,0,0,0,284,285,5,15,0,0,285,286,3,72,36,
  	0,286,289,5,96,0,0,287,288,5,94,0,0,288,290,3,54,27,0,289,287,1,0,0,0,
  	289,290,1,0,0,0,290,291,1,0,0,0,291,292,5,5,0,0,292,358,1,0,0,0,293,294,
  	5,17,0,0,294,295,3,72,36,0,295,298,5,96,0,0,296,297,5,94,0,0,297,299,
  	3,54,27,0,298,296,1,0,0,0,298,299,1,0,0,0,299,300,1,0,0,0,300,301,5,5,
  	0,0,301,358,1,0,0,0,302,303,5,16,0,0,303,306,5,96,0,0,304,305,5,6,0,0,
  	305,307,3,72,36,0,306,304,1,0,0,0,306,307,1,0,0,0,307,308,1,0,0,0,308,
  	309,5,94,0,0,309,310,3,54,27,0,310,311,5,5,0,0,311,358,1,0,0,0,312,313,
  	5,18,0,0,313,314,5,31,0,0,314,315,5,96,0,0,315,317,5,2,0,0,316,318,3,
  	48,24,0,317,316,1,0,0,0,317,318,1,0,0,0,318,319,1,0,0,0,319,322,5,4,0,
  	0,320,321,5,85,0,0,321,323,3,72,36,0,322,320,1,0,0,0,322,323,1,0,0,0,
  	323,324,1,0,0,0,324,358,3,52,26,0,325,326,5,19,0,0,326,327,5,31,0,0,327,
  	328,5,96,0,0,328,330,5,2,0,0,329,331,3,48,24,0,330,329,1,0,0,0,330,331,
  	1,0,0,0,331,332,1,0,0,0,332,335,5,4,0,0,333,334,5,85,0,0,334,336,3,72,
  	36,0,335,333,1,0,0,0,335,336,1,0,0,0,336,337,1,0,0,0,337,358,5,5,0,0,
  	338,339,5,31,0,0,339,340,5,96,0,0,340,342,5,2,0,0,341,343,3,48,24,0,342,
  	341,1,0,0,0,342,343,1,0,0,0,343,344,1,0,0,0,344,347,5,4,0,0,345,346,5,
  	85,0,0,346,348,3,72,36,0,347,345,1,0,0,0,347,348,1,0,0,0,348,349,1,0,
  	0,0,349,358,3,52,26,0,350,351,5,96,0,0,351,353,5,2,0,0,352,354,3,48,24,
  	0,353,352,1,0,0,0,353,354,1,0,0,0,354,355,1,0,0,0,355,356,5,4,0,0,356,
  	358,3,52,26,0,357,284,1,0,0,0,357,293,1,0,0,0,357,302,1,0,0,0,357,312,
  	1,0,0,0,357,325,1,0,0,0,357,338,1,0,0,0,357,350,1,0,0,0,358,23,1,0,0,
  	0,359,360,5,9,0,0,360,366,5,96,0,0,361,363,5,2,0,0,362,364,3,62,31,0,
  	363,362,1,0,0,0,363,364,1,0,0,0,364,365,1,0,0,0,365,367,5,4,0,0,366,361,
  	1,0,0,0,366,367,1,0,0,0,367,25,1,0,0,0,368,369,7,0,0,0,369,27,1,0,0,0,
  	370,372,3,24,12,0,371,370,1,0,0,0,371,372,1,0,0,0,372,373,1,0,0,0,373,
  	374,5,31,0,0,374,375,5,96,0,0,375,377,5,2,0,0,376,378,3,48,24,0,377,376,
  	1,0,0,0,377,378,1,0,0,0,378,379,1,0,0,0,379,382,5,4,0,0,380,381,5,85,
  	0,0,381,383,3,72,36,0,382,380,1,0,0,0,382,383,1,0,0,0,383,384,1,0,0,0,
  	384,385,3,52,26,0,385,29,1,0,0,0,386,388,3,24,12,0,387,386,1,0,0,0,387,
  	388,1,0,0,0,388,389,1,0,0,0,389,390,5,23,0,0,390,391,5,31,0,0,391,392,
  	5,96,0,0,392,394,5,2,0,0,393,395,3,48,24,0,394,393,1,0,0,0,394,395,1,
  	0,0,0,395,396,1,0,0,0,396,399,5,4,0,0,397,398,5,85,0,0,398,400,3,72,36,
  	0,399,397,1,0,0,0,399,400,1,0,0,0,400,401,1,0,0,0,401,403,5,2,0,0,402,
  	404,3,32,16,0,403,402,1,0,0,0,403,404,1,0,0,0,404,405,1,0,0,0,405,406,
  	5,4,0,0,406,407,5,5,0,0,407,31,1,0,0,0,408,413,3,34,17,0,409,410,5,3,
  	0,0,410,412,3,34,17,0,411,409,1,0,0,0,412,415,1,0,0,0,413,411,1,0,0,0,
  	413,414,1,0,0,0,414,33,1,0,0,0,415,413,1,0,0,0,416,419,5,96,0,0,417,419,
  	3,36,18,0,418,416,1,0,0,0,418,417,1,0,0,0,419,420,1,0,0,0,420,421,5,94,
  	0,0,421,422,7,1,0,0,422,35,1,0,0,0,423,424,7,2,0,0,424,37,1,0,0,0,425,
  	426,3,72,36,0,426,429,5,96,0,0,427,428,5,94,0,0,428,430,3,54,27,0,429,
  	427,1,0,0,0,429,430,1,0,0,0,430,445,1,0,0,0,431,432,5,15,0,0,432,435,
  	5,96,0,0,433,434,5,94,0,0,434,436,3,54,27,0,435,433,1,0,0,0,435,436,1,
  	0,0,0,436,445,1,0,0,0,437,438,5,96,0,0,438,439,5,6,0,0,439,442,3,72,36,
  	0,440,441,5,94,0,0,441,443,3,54,27,0,442,440,1,0,0,0,442,443,1,0,0,0,
  	443,445,1,0,0,0,444,425,1,0,0,0,444,431,1,0,0,0,444,437,1,0,0,0,445,39,
  	1,0,0,0,446,449,3,38,19,0,447,449,3,54,27,0,448,446,1,0,0,0,448,447,1,
  	0,0,0,449,41,1,0,0,0,450,453,3,72,36,0,451,453,5,15,0,0,452,450,1,0,0,
  	0,452,451,1,0,0,0,452,453,1,0,0,0,453,454,1,0,0,0,454,455,5,96,0,0,455,
  	43,1,0,0,0,456,457,4,22,0,0,457,458,5,96,0,0,458,459,3,2,1,0,459,460,
  	3,52,26,0,460,45,1,0,0,0,461,462,5,24,0,0,462,465,5,99,0,0,463,464,5,
  	96,0,0,464,466,3,2,1,0,465,463,1,0,0,0,465,466,1,0,0,0,466,469,1,0,0,
  	0,467,468,5,96,0,0,468,470,5,96,0,0,469,467,1,0,0,0,469,470,1,0,0,0,470,
  	471,1,0,0,0,471,472,5,5,0,0,472,47,1,0,0,0,473,478,3,50,25,0,474,475,
  	5,3,0,0,475,477,3,50,25,0,476,474,1,0,0,0,477,480,1,0,0,0,478,476,1,0,
  	0,0,478,479,1,0,0,0,479,49,1,0,0,0,480,478,1,0,0,0,481,482,3,72,36,0,
  	482,483,5,95,0,0,483,484,5,96,0,0,484,496,1,0,0,0,485,486,5,95,0,0,486,
  	496,5,96,0,0,487,488,3,72,36,0,488,489,5,96,0,0,489,496,1,0,0,0,490,493,
  	7,3,0,0,491,492,5,6,0,0,492,494,3,72,36,0,493,491,1,0,0,0,493,494,1,0,
  	0,0,494,496,1,0,0,0,495,481,1,0,0,0,495,485,1,0,0,0,495,487,1,0,0,0,495,
  	490,1,0,0,0,496,51,1,0,0,0,497,501,5,7,0,0,498,500,3,4,2,0,499,498,1,
  	0,0,0,500,503,1,0,0,0,501,499,1,0,0,0,501,502,1,0,0,0,502,504,1,0,0,0,
  	503,501,1,0,0,0,504,505,5,8,0,0,505,53,1,0,0,0,506,507,6,27,-1,0,507,
  	508,5,2,0,0,508,509,3,72,36,0,509,510,5,4,0,0,510,511,3,54,27,19,511,
  	518,1,0,0,0,512,513,7,4,0,0,513,518,3,54,27,15,514,515,7,5,0,0,515,518,
  	3,54,27,14,516,518,3,56,28,0,517,506,1,0,0,0,517,512,1,0,0,0,517,514,
  	1,0,0,0,517,516,1,0,0,0,518,570,1,0,0,0,519,520,10,16,0,0,520,521,5,80,
  	0,0,521,569,3,54,27,16,522,523,10,12,0,0,523,524,7,6,0,0,524,569,3,54,
  	27,13,525,526,10,11,0,0,526,527,7,7,0,0,527,569,3,54,27,12,528,529,10,
  	10,0,0,529,530,7,8,0,0,530,569,3,54,27,11,531,532,10,9,0,0,532,533,7,
  	9,0,0,533,569,3,54,27,10,534,535,10,8,0,0,535,536,7,10,0,0,536,569,3,
  	54,27,9,537,538,10,7,0,0,538,539,5,82,0,0,539,569,3,54,27,8,540,541,10,
  	6,0,0,541,542,5,84,0,0,542,569,3,54,27,7,543,544,10,5,0,0,544,545,5,83,
  	0,0,545,569,3,54,27,6,546,547,10,4,0,0,547,548,5,78,0,0,548,569,3,54,
  	27,5,549,550,10,3,0,0,550,551,5,79,0,0,551,569,3,54,27,4,552,553,10,2,
  	0,0,553,554,7,11,0,0,554,569,3,54,27,2,555,556,10,18,0,0,556,557,5,13,
  	0,0,557,558,3,54,27,0,558,559,5,14,0,0,559,569,1,0,0,0,560,561,10,17,
  	0,0,561,569,7,4,0,0,562,563,10,13,0,0,563,566,5,21,0,0,564,567,3,2,1,
  	0,565,567,3,72,36,0,566,564,1,0,0,0,566,565,1,0,0,0,567,569,1,0,0,0,568,
  	519,1,0,0,0,568,522,1,0,0,0,568,525,1,0,0,0,568,528,1,0,0,0,568,531,1,
  	0,0,0,568,534,1,0,0,0,568,537,1,0,0,0,568,540,1,0,0,0,568,543,1,0,0,0,
  	568,546,1,0,0,0,568,549,1,0,0,0,568,552,1,0,0,0,568,555,1,0,0,0,568,560,
  	1,0,0,0,568,562,1,0,0,0,569,572,1,0,0,0,570,568,1,0,0,0,570,571,1,0,0,
  	0,571,55,1,0,0,0,572,570,1,0,0,0,573,574,6,28,-1,0,574,575,5,2,0,0,575,
  	576,3,54,27,0,576,577,5,4,0,0,577,642,1,0,0,0,578,579,5,2,0,0,579,580,
  	3,54,27,0,580,581,5,3,0,0,581,586,3,54,27,0,582,583,5,3,0,0,583,585,3,
  	54,27,0,584,582,1,0,0,0,585,588,1,0,0,0,586,584,1,0,0,0,586,587,1,0,0,
  	0,587,589,1,0,0,0,588,586,1,0,0,0,589,590,5,4,0,0,590,642,1,0,0,0,591,
  	593,5,13,0,0,592,594,3,62,31,0,593,592,1,0,0,0,593,594,1,0,0,0,594,595,
  	1,0,0,0,595,642,5,14,0,0,596,598,5,7,0,0,597,599,3,64,32,0,598,597,1,
  	0,0,0,598,599,1,0,0,0,599,600,1,0,0,0,600,642,5,8,0,0,601,603,5,7,0,0,
  	602,604,3,62,31,0,603,602,1,0,0,0,603,604,1,0,0,0,604,605,1,0,0,0,605,
  	642,5,8,0,0,606,642,5,97,0,0,607,642,5,98,0,0,608,642,5,99,0,0,609,642,
  	5,43,0,0,610,642,5,44,0,0,611,642,5,45,0,0,612,642,5,96,0,0,613,614,5,
  	22,0,0,614,616,5,2,0,0,615,617,3,62,31,0,616,615,1,0,0,0,616,617,1,0,
  	0,0,617,618,1,0,0,0,618,642,5,4,0,0,619,642,3,60,30,0,620,621,5,42,0,
  	0,621,622,3,2,1,0,622,624,5,2,0,0,623,625,3,62,31,0,624,623,1,0,0,0,624,
  	625,1,0,0,0,625,626,1,0,0,0,626,628,5,4,0,0,627,629,3,58,29,0,628,627,
  	1,0,0,0,628,629,1,0,0,0,629,642,1,0,0,0,630,631,5,31,0,0,631,633,5,2,
  	0,0,632,634,3,48,24,0,633,632,1,0,0,0,633,634,1,0,0,0,634,635,1,0,0,0,
  	635,638,5,4,0,0,636,637,5,85,0,0,637,639,3,72,36,0,638,636,1,0,0,0,638,
  	639,1,0,0,0,639,640,1,0,0,0,640,642,3,52,26,0,641,573,1,0,0,0,641,578,
  	1,0,0,0,641,591,1,0,0,0,641,596,1,0,0,0,641,601,1,0,0,0,641,606,1,0,0,
  	0,641,607,1,0,0,0,641,608,1,0,0,0,641,609,1,0,0,0,641,610,1,0,0,0,641,
  	611,1,0,0,0,641,612,1,0,0,0,641,613,1,0,0,0,641,619,1,0,0,0,641,620,1,
  	0,0,0,641,630,1,0,0,0,642,665,1,0,0,0,643,644,10,5,0,0,644,646,5,2,0,
  	0,645,647,3,62,31,0,646,645,1,0,0,0,646,647,1,0,0,0,647,648,1,0,0,0,648,
  	664,5,4,0,0,649,650,10,4,0,0,650,652,5,59,0,0,651,653,3,70,35,0,652,651,
  	1,0,0,0,652,653,1,0,0,0,653,654,1,0,0,0,654,655,5,63,0,0,655,657,5,2,
  	0,0,656,658,3,62,31,0,657,656,1,0,0,0,657,658,1,0,0,0,658,659,1,0,0,0,
  	659,664,5,4,0,0,660,661,10,3,0,0,661,662,5,1,0,0,662,664,5,96,0,0,663,
  	643,1,0,0,0,663,649,1,0,0,0,663,660,1,0,0,0,664,667,1,0,0,0,665,663,1,
  	0,0,0,665,666,1,0,0,0,666,57,1,0,0,0,667,665,1,0,0,0,668,672,5,7,0,0,
  	669,671,3,20,10,0,670,669,1,0,0,0,671,674,1,0,0,0,672,670,1,0,0,0,672,
  	673,1,0,0,0,673,675,1,0,0,0,674,672,1,0,0,0,675,676,5,8,0,0,676,59,1,
  	0,0,0,677,678,5,25,0,0,678,680,5,2,0,0,679,681,3,62,31,0,680,679,1,0,
  	0,0,680,681,1,0,0,0,681,682,1,0,0,0,682,683,5,4,0,0,683,61,1,0,0,0,684,
  	689,3,54,27,0,685,686,5,3,0,0,686,688,3,54,27,0,687,685,1,0,0,0,688,691,
  	1,0,0,0,689,687,1,0,0,0,689,690,1,0,0,0,690,63,1,0,0,0,691,689,1,0,0,
  	0,692,697,3,66,33,0,693,694,5,3,0,0,694,696,3,66,33,0,695,693,1,0,0,0,
  	696,699,1,0,0,0,697,695,1,0,0,0,697,698,1,0,0,0,698,701,1,0,0,0,699,697,
  	1,0,0,0,700,702,5,3,0,0,701,700,1,0,0,0,701,702,1,0,0,0,702,65,1,0,0,
  	0,703,704,3,68,34,0,704,705,5,6,0,0,705,706,3,54,27,0,706,67,1,0,0,0,
  	707,715,5,99,0,0,708,715,5,96,0,0,709,715,5,97,0,0,710,711,5,2,0,0,711,
  	712,3,54,27,0,712,713,5,4,0,0,713,715,1,0,0,0,714,707,1,0,0,0,714,708,
  	1,0,0,0,714,709,1,0,0,0,714,710,1,0,0,0,715,69,1,0,0,0,716,719,3,64,32,
  	0,717,719,3,62,31,0,718,716,1,0,0,0,718,717,1,0,0,0,719,71,1,0,0,0,720,
  	721,6,36,-1,0,721,730,5,49,0,0,722,730,5,50,0,0,723,730,5,51,0,0,724,
  	730,5,52,0,0,725,730,5,53,0,0,726,730,5,54,0,0,727,730,5,55,0,0,728,730,
  	3,2,1,0,729,720,1,0,0,0,729,722,1,0,0,0,729,723,1,0,0,0,729,724,1,0,0,
  	0,729,725,1,0,0,0,729,726,1,0,0,0,729,727,1,0,0,0,729,728,1,0,0,0,730,
  	736,1,0,0,0,731,732,10,1,0,0,732,733,5,13,0,0,733,735,5,14,0,0,734,731,
  	1,0,0,0,735,738,1,0,0,0,736,734,1,0,0,0,736,737,1,0,0,0,737,73,1,0,0,
  	0,738,736,1,0,0,0,88,77,87,98,106,119,129,140,144,148,172,176,196,204,
  	212,220,228,237,241,247,254,260,266,271,275,278,282,289,298,306,317,322,
  	330,335,342,347,353,357,363,366,371,377,382,387,394,399,403,413,418,429,
  	435,442,444,448,452,465,469,478,493,495,501,517,566,568,570,586,593,598,
  	603,616,624,628,633,638,641,646,652,657,663,665,672,680,689,697,701,714,
  	718,729,736
  };
  staticData->serializedATN = antlr4::atn::SerializedATNView(serializedATNSegment, sizeof(serializedATNSegment) / sizeof(serializedATNSegment[0]));

  antlr4::atn::ATNDeserializer deserializer;
  staticData->atn = deserializer.deserialize(staticData->serializedATN);

  const size_t count = staticData->atn->getNumberOfDecisions();
  staticData->decisionToDFA.reserve(count);
  for (size_t i = 0; i < count; i++) { 
    staticData->decisionToDFA.emplace_back(staticData->atn->getDecisionState(i), i);
  }
  tzdlangParserStaticData = staticData.release();
}

}

TzdLangParser::TzdLangParser(TokenStream *input) : TzdLangParser(input, antlr4::atn::ParserATNSimulatorOptions()) {}

TzdLangParser::TzdLangParser(TokenStream *input, const antlr4::atn::ParserATNSimulatorOptions &options) : Parser(input) {
  TzdLangParser::initialize();
  _interpreter = new atn::ParserATNSimulator(this, *tzdlangParserStaticData->atn, tzdlangParserStaticData->decisionToDFA, tzdlangParserStaticData->sharedContextCache, options);
}

TzdLangParser::~TzdLangParser() {
  delete _interpreter;
}

const atn::ATN& TzdLangParser::getATN() const {
  return *tzdlangParserStaticData->atn;
}

std::string TzdLangParser::getGrammarFileName() const {
  return "TzdLang.g4";
}

const std::vector<std::string>& TzdLangParser::getRuleNames() const {
  return tzdlangParserStaticData->ruleNames;
}

const dfa::Vocabulary& TzdLangParser::getVocabulary() const {
  return tzdlangParserStaticData->vocabulary;
}

antlr4::atn::SerializedATNView TzdLangParser::getSerializedATN() const {
  return tzdlangParserStaticData->serializedATN;
}


//----------------- ProgramContext ------------------------------------------------------------------

TzdLangParser::ProgramContext::ProgramContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* TzdLangParser::ProgramContext::EOF() {
  return getToken(TzdLangParser::EOF, 0);
}

std::vector<TzdLangParser::StatementContext *> TzdLangParser::ProgramContext::statement() {
  return getRuleContexts<TzdLangParser::StatementContext>();
}

TzdLangParser::StatementContext* TzdLangParser::ProgramContext::statement(size_t i) {
  return getRuleContext<TzdLangParser::StatementContext>(i);
}


size_t TzdLangParser::ProgramContext::getRuleIndex() const {
  return TzdLangParser::RuleProgram;
}

void TzdLangParser::ProgramContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterProgram(this);
}

void TzdLangParser::ProgramContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitProgram(this);
}


std::any TzdLangParser::ProgramContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitProgram(this);
  else
    return visitor->visitChildren(this);
}

TzdLangParser::ProgramContext* TzdLangParser::program() {
  ProgramContext *_localctx = _tracker.createInstance<ProgramContext>(_ctx, getState());
  enterRule(_localctx, 0, TzdLangParser::RuleProgram);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    size_t alt;
    enterOuterAlt(_localctx, 1);
    setState(77);
    _errHandler->sync(this);
    alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 0, _ctx);
    while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER) {
      if (alt == 1) {
        setState(74);
        statement(); 
      }
      setState(79);
      _errHandler->sync(this);
      alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 0, _ctx);
    }
    setState(80);
    match(TzdLangParser::EOF);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- QualifiedNameContext ------------------------------------------------------------------

TzdLangParser::QualifiedNameContext::QualifiedNameContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<tree::TerminalNode *> TzdLangParser::QualifiedNameContext::IDENTIFIER() {
  return getTokens(TzdLangParser::IDENTIFIER);
}

tree::TerminalNode* TzdLangParser::QualifiedNameContext::IDENTIFIER(size_t i) {
  return getToken(TzdLangParser::IDENTIFIER, i);
}


size_t TzdLangParser::QualifiedNameContext::getRuleIndex() const {
  return TzdLangParser::RuleQualifiedName;
}

void TzdLangParser::QualifiedNameContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterQualifiedName(this);
}

void TzdLangParser::QualifiedNameContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitQualifiedName(this);
}


std::any TzdLangParser::QualifiedNameContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitQualifiedName(this);
  else
    return visitor->visitChildren(this);
}

TzdLangParser::QualifiedNameContext* TzdLangParser::qualifiedName() {
  QualifiedNameContext *_localctx = _tracker.createInstance<QualifiedNameContext>(_ctx, getState());
  enterRule(_localctx, 2, TzdLangParser::RuleQualifiedName);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    size_t alt;
    enterOuterAlt(_localctx, 1);
    setState(82);
    match(TzdLangParser::IDENTIFIER);
    setState(87);
    _errHandler->sync(this);
    alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 1, _ctx);
    while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER) {
      if (alt == 1) {
        setState(83);
        match(TzdLangParser::T__0);
        setState(84);
        match(TzdLangParser::IDENTIFIER); 
      }
      setState(89);
      _errHandler->sync(this);
      alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 1, _ctx);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- StatementContext ------------------------------------------------------------------

TzdLangParser::StatementContext::StatementContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}


size_t TzdLangParser::StatementContext::getRuleIndex() const {
  return TzdLangParser::RuleStatement;
}

void TzdLangParser::StatementContext::copyFrom(StatementContext *ctx) {
  ParserRuleContext::copyFrom(ctx);
}

//----------------- TupleUnpackStmtContext ------------------------------------------------------------------

std::vector<tree::TerminalNode *> TzdLangParser::TupleUnpackStmtContext::IDENTIFIER() {
  return getTokens(TzdLangParser::IDENTIFIER);
}

tree::TerminalNode* TzdLangParser::TupleUnpackStmtContext::IDENTIFIER(size_t i) {
  return getToken(TzdLangParser::IDENTIFIER, i);
}

tree::TerminalNode* TzdLangParser::TupleUnpackStmtContext::ASSIGN() {
  return getToken(TzdLangParser::ASSIGN, 0);
}

TzdLangParser::ExpressionContext* TzdLangParser::TupleUnpackStmtContext::expression() {
  return getRuleContext<TzdLangParser::ExpressionContext>(0);
}

tree::TerminalNode* TzdLangParser::TupleUnpackStmtContext::KW_VAR() {
  return getToken(TzdLangParser::KW_VAR, 0);
}

TzdLangParser::TupleUnpackStmtContext::TupleUnpackStmtContext(StatementContext *ctx) { copyFrom(ctx); }

void TzdLangParser::TupleUnpackStmtContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterTupleUnpackStmt(this);
}
void TzdLangParser::TupleUnpackStmtContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitTupleUnpackStmt(this);
}

std::any TzdLangParser::TupleUnpackStmtContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitTupleUnpackStmt(this);
  else
    return visitor->visitChildren(this);
}
//----------------- SwitchStmtContext ------------------------------------------------------------------

tree::TerminalNode* TzdLangParser::SwitchStmtContext::KW_SWITCH() {
  return getToken(TzdLangParser::KW_SWITCH, 0);
}

TzdLangParser::ExpressionContext* TzdLangParser::SwitchStmtContext::expression() {
  return getRuleContext<TzdLangParser::ExpressionContext>(0);
}

std::vector<TzdLangParser::SwitchCaseContext *> TzdLangParser::SwitchStmtContext::switchCase() {
  return getRuleContexts<TzdLangParser::SwitchCaseContext>();
}

TzdLangParser::SwitchCaseContext* TzdLangParser::SwitchStmtContext::switchCase(size_t i) {
  return getRuleContext<TzdLangParser::SwitchCaseContext>(i);
}

TzdLangParser::SwitchDefaultContext* TzdLangParser::SwitchStmtContext::switchDefault() {
  return getRuleContext<TzdLangParser::SwitchDefaultContext>(0);
}

TzdLangParser::SwitchStmtContext::SwitchStmtContext(StatementContext *ctx) { copyFrom(ctx); }

void TzdLangParser::SwitchStmtContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterSwitchStmt(this);
}
void TzdLangParser::SwitchStmtContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitSwitchStmt(this);
}

std::any TzdLangParser::SwitchStmtContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitSwitchStmt(this);
  else
    return visitor->visitChildren(this);
}
//----------------- ClassDeclStmtContext ------------------------------------------------------------------

TzdLangParser::ClassDeclarationContext* TzdLangParser::ClassDeclStmtContext::classDeclaration() {
  return getRuleContext<TzdLangParser::ClassDeclarationContext>(0);
}

TzdLangParser::ClassDeclStmtContext::ClassDeclStmtContext(StatementContext *ctx) { copyFrom(ctx); }

void TzdLangParser::ClassDeclStmtContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterClassDeclStmt(this);
}
void TzdLangParser::ClassDeclStmtContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitClassDeclStmt(this);
}

std::any TzdLangParser::ClassDeclStmtContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitClassDeclStmt(this);
  else
    return visitor->visitChildren(this);
}
//----------------- BlockStmtContext ------------------------------------------------------------------

TzdLangParser::BlockContext* TzdLangParser::BlockStmtContext::block() {
  return getRuleContext<TzdLangParser::BlockContext>(0);
}

TzdLangParser::BlockStmtContext::BlockStmtContext(StatementContext *ctx) { copyFrom(ctx); }

void TzdLangParser::BlockStmtContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterBlockStmt(this);
}
void TzdLangParser::BlockStmtContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitBlockStmt(this);
}

std::any TzdLangParser::BlockStmtContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitBlockStmt(this);
  else
    return visitor->visitChildren(this);
}
//----------------- ModuleDeclStmtContext ------------------------------------------------------------------

TzdLangParser::ModuleDeclarationContext* TzdLangParser::ModuleDeclStmtContext::moduleDeclaration() {
  return getRuleContext<TzdLangParser::ModuleDeclarationContext>(0);
}

TzdLangParser::ModuleDeclStmtContext::ModuleDeclStmtContext(StatementContext *ctx) { copyFrom(ctx); }

void TzdLangParser::ModuleDeclStmtContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterModuleDeclStmt(this);
}
void TzdLangParser::ModuleDeclStmtContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitModuleDeclStmt(this);
}

std::any TzdLangParser::ModuleDeclStmtContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitModuleDeclStmt(this);
  else
    return visitor->visitChildren(this);
}
//----------------- ForEachStmtContext ------------------------------------------------------------------

tree::TerminalNode* TzdLangParser::ForEachStmtContext::KW_FOR() {
  return getToken(TzdLangParser::KW_FOR, 0);
}

TzdLangParser::ForEachInitContext* TzdLangParser::ForEachStmtContext::forEachInit() {
  return getRuleContext<TzdLangParser::ForEachInitContext>(0);
}

TzdLangParser::ExpressionContext* TzdLangParser::ForEachStmtContext::expression() {
  return getRuleContext<TzdLangParser::ExpressionContext>(0);
}

TzdLangParser::StatementContext* TzdLangParser::ForEachStmtContext::statement() {
  return getRuleContext<TzdLangParser::StatementContext>(0);
}

TzdLangParser::ForEachStmtContext::ForEachStmtContext(StatementContext *ctx) { copyFrom(ctx); }

void TzdLangParser::ForEachStmtContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterForEachStmt(this);
}
void TzdLangParser::ForEachStmtContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitForEachStmt(this);
}

std::any TzdLangParser::ForEachStmtContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitForEachStmt(this);
  else
    return visitor->visitChildren(this);
}
//----------------- NativeFunDeclStmtContext ------------------------------------------------------------------

TzdLangParser::NativeFunctionDeclarationContext* TzdLangParser::NativeFunDeclStmtContext::nativeFunctionDeclaration() {
  return getRuleContext<TzdLangParser::NativeFunctionDeclarationContext>(0);
}

TzdLangParser::NativeFunDeclStmtContext::NativeFunDeclStmtContext(StatementContext *ctx) { copyFrom(ctx); }

void TzdLangParser::NativeFunDeclStmtContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterNativeFunDeclStmt(this);
}
void TzdLangParser::NativeFunDeclStmtContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitNativeFunDeclStmt(this);
}

std::any TzdLangParser::NativeFunDeclStmtContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitNativeFunDeclStmt(this);
  else
    return visitor->visitChildren(this);
}
//----------------- ContinueStmtContext ------------------------------------------------------------------

tree::TerminalNode* TzdLangParser::ContinueStmtContext::KW_CONTINUE() {
  return getToken(TzdLangParser::KW_CONTINUE, 0);
}

TzdLangParser::ContinueStmtContext::ContinueStmtContext(StatementContext *ctx) { copyFrom(ctx); }

void TzdLangParser::ContinueStmtContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterContinueStmt(this);
}
void TzdLangParser::ContinueStmtContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitContinueStmt(this);
}

std::any TzdLangParser::ContinueStmtContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitContinueStmt(this);
  else
    return visitor->visitChildren(this);
}
//----------------- ImportStmtContext ------------------------------------------------------------------

TzdLangParser::ImportStatementContext* TzdLangParser::ImportStmtContext::importStatement() {
  return getRuleContext<TzdLangParser::ImportStatementContext>(0);
}

TzdLangParser::ImportStmtContext::ImportStmtContext(StatementContext *ctx) { copyFrom(ctx); }

void TzdLangParser::ImportStmtContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterImportStmt(this);
}
void TzdLangParser::ImportStmtContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitImportStmt(this);
}

std::any TzdLangParser::ImportStmtContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitImportStmt(this);
  else
    return visitor->visitChildren(this);
}
//----------------- IfStmtContext ------------------------------------------------------------------

tree::TerminalNode* TzdLangParser::IfStmtContext::KW_IF() {
  return getToken(TzdLangParser::KW_IF, 0);
}

TzdLangParser::ExpressionContext* TzdLangParser::IfStmtContext::expression() {
  return getRuleContext<TzdLangParser::ExpressionContext>(0);
}

std::vector<TzdLangParser::StatementContext *> TzdLangParser::IfStmtContext::statement() {
  return getRuleContexts<TzdLangParser::StatementContext>();
}

TzdLangParser::StatementContext* TzdLangParser::IfStmtContext::statement(size_t i) {
  return getRuleContext<TzdLangParser::StatementContext>(i);
}

tree::TerminalNode* TzdLangParser::IfStmtContext::KW_ELSE() {
  return getToken(TzdLangParser::KW_ELSE, 0);
}

TzdLangParser::IfStmtContext::IfStmtContext(StatementContext *ctx) { copyFrom(ctx); }

void TzdLangParser::IfStmtContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterIfStmt(this);
}
void TzdLangParser::IfStmtContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitIfStmt(this);
}

std::any TzdLangParser::IfStmtContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitIfStmt(this);
  else
    return visitor->visitChildren(this);
}
//----------------- ExprStmtContext ------------------------------------------------------------------

TzdLangParser::ExpressionContext* TzdLangParser::ExprStmtContext::expression() {
  return getRuleContext<TzdLangParser::ExpressionContext>(0);
}

TzdLangParser::ExprStmtContext::ExprStmtContext(StatementContext *ctx) { copyFrom(ctx); }

void TzdLangParser::ExprStmtContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterExprStmt(this);
}
void TzdLangParser::ExprStmtContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitExprStmt(this);
}

std::any TzdLangParser::ExprStmtContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitExprStmt(this);
  else
    return visitor->visitChildren(this);
}
//----------------- WhileStmtContext ------------------------------------------------------------------

tree::TerminalNode* TzdLangParser::WhileStmtContext::KW_WHILE() {
  return getToken(TzdLangParser::KW_WHILE, 0);
}

TzdLangParser::ExpressionContext* TzdLangParser::WhileStmtContext::expression() {
  return getRuleContext<TzdLangParser::ExpressionContext>(0);
}

TzdLangParser::StatementContext* TzdLangParser::WhileStmtContext::statement() {
  return getRuleContext<TzdLangParser::StatementContext>(0);
}

TzdLangParser::WhileStmtContext::WhileStmtContext(StatementContext *ctx) { copyFrom(ctx); }

void TzdLangParser::WhileStmtContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterWhileStmt(this);
}
void TzdLangParser::WhileStmtContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitWhileStmt(this);
}

std::any TzdLangParser::WhileStmtContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitWhileStmt(this);
  else
    return visitor->visitChildren(this);
}
//----------------- AnnotationDeclStmtContext ------------------------------------------------------------------

TzdLangParser::AnnotationDeclarationContext* TzdLangParser::AnnotationDeclStmtContext::annotationDeclaration() {
  return getRuleContext<TzdLangParser::AnnotationDeclarationContext>(0);
}

TzdLangParser::AnnotationDeclStmtContext::AnnotationDeclStmtContext(StatementContext *ctx) { copyFrom(ctx); }

void TzdLangParser::AnnotationDeclStmtContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterAnnotationDeclStmt(this);
}
void TzdLangParser::AnnotationDeclStmtContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitAnnotationDeclStmt(this);
}

std::any TzdLangParser::AnnotationDeclStmtContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitAnnotationDeclStmt(this);
  else
    return visitor->visitChildren(this);
}
//----------------- VarDeclStmtContext ------------------------------------------------------------------

TzdLangParser::VariableDeclarationContext* TzdLangParser::VarDeclStmtContext::variableDeclaration() {
  return getRuleContext<TzdLangParser::VariableDeclarationContext>(0);
}

TzdLangParser::VarDeclStmtContext::VarDeclStmtContext(StatementContext *ctx) { copyFrom(ctx); }

void TzdLangParser::VarDeclStmtContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterVarDeclStmt(this);
}
void TzdLangParser::VarDeclStmtContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitVarDeclStmt(this);
}

std::any TzdLangParser::VarDeclStmtContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitVarDeclStmt(this);
  else
    return visitor->visitChildren(this);
}
//----------------- BreakStmtContext ------------------------------------------------------------------

tree::TerminalNode* TzdLangParser::BreakStmtContext::KW_BREAK() {
  return getToken(TzdLangParser::KW_BREAK, 0);
}

TzdLangParser::BreakStmtContext::BreakStmtContext(StatementContext *ctx) { copyFrom(ctx); }

void TzdLangParser::BreakStmtContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterBreakStmt(this);
}
void TzdLangParser::BreakStmtContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitBreakStmt(this);
}

std::any TzdLangParser::BreakStmtContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitBreakStmt(this);
  else
    return visitor->visitChildren(this);
}
//----------------- EnumDeclStmtContext ------------------------------------------------------------------

TzdLangParser::EnumDeclarationContext* TzdLangParser::EnumDeclStmtContext::enumDeclaration() {
  return getRuleContext<TzdLangParser::EnumDeclarationContext>(0);
}

TzdLangParser::EnumDeclStmtContext::EnumDeclStmtContext(StatementContext *ctx) { copyFrom(ctx); }

void TzdLangParser::EnumDeclStmtContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterEnumDeclStmt(this);
}
void TzdLangParser::EnumDeclStmtContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitEnumDeclStmt(this);
}

std::any TzdLangParser::EnumDeclStmtContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitEnumDeclStmt(this);
  else
    return visitor->visitChildren(this);
}
//----------------- EmptyStmtContext ------------------------------------------------------------------

TzdLangParser::EmptyStmtContext::EmptyStmtContext(StatementContext *ctx) { copyFrom(ctx); }

void TzdLangParser::EmptyStmtContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterEmptyStmt(this);
}
void TzdLangParser::EmptyStmtContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitEmptyStmt(this);
}

std::any TzdLangParser::EmptyStmtContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitEmptyStmt(this);
  else
    return visitor->visitChildren(this);
}
//----------------- ReturnStmtContext ------------------------------------------------------------------

tree::TerminalNode* TzdLangParser::ReturnStmtContext::KW_RET() {
  return getToken(TzdLangParser::KW_RET, 0);
}

TzdLangParser::ExpressionContext* TzdLangParser::ReturnStmtContext::expression() {
  return getRuleContext<TzdLangParser::ExpressionContext>(0);
}

TzdLangParser::ReturnStmtContext::ReturnStmtContext(StatementContext *ctx) { copyFrom(ctx); }

void TzdLangParser::ReturnStmtContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterReturnStmt(this);
}
void TzdLangParser::ReturnStmtContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitReturnStmt(this);
}

std::any TzdLangParser::ReturnStmtContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitReturnStmt(this);
  else
    return visitor->visitChildren(this);
}
//----------------- ForStmtContext ------------------------------------------------------------------

tree::TerminalNode* TzdLangParser::ForStmtContext::KW_FOR() {
  return getToken(TzdLangParser::KW_FOR, 0);
}

TzdLangParser::StatementContext* TzdLangParser::ForStmtContext::statement() {
  return getRuleContext<TzdLangParser::StatementContext>(0);
}

TzdLangParser::ForInitContext* TzdLangParser::ForStmtContext::forInit() {
  return getRuleContext<TzdLangParser::ForInitContext>(0);
}

std::vector<TzdLangParser::ExpressionContext *> TzdLangParser::ForStmtContext::expression() {
  return getRuleContexts<TzdLangParser::ExpressionContext>();
}

TzdLangParser::ExpressionContext* TzdLangParser::ForStmtContext::expression(size_t i) {
  return getRuleContext<TzdLangParser::ExpressionContext>(i);
}

TzdLangParser::ForStmtContext::ForStmtContext(StatementContext *ctx) { copyFrom(ctx); }

void TzdLangParser::ForStmtContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterForStmt(this);
}
void TzdLangParser::ForStmtContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitForStmt(this);
}

std::any TzdLangParser::ForStmtContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitForStmt(this);
  else
    return visitor->visitChildren(this);
}
//----------------- ThrowStmtContext ------------------------------------------------------------------

tree::TerminalNode* TzdLangParser::ThrowStmtContext::KW_THROW() {
  return getToken(TzdLangParser::KW_THROW, 0);
}

TzdLangParser::ExpressionContext* TzdLangParser::ThrowStmtContext::expression() {
  return getRuleContext<TzdLangParser::ExpressionContext>(0);
}

TzdLangParser::ThrowStmtContext::ThrowStmtContext(StatementContext *ctx) { copyFrom(ctx); }

void TzdLangParser::ThrowStmtContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterThrowStmt(this);
}
void TzdLangParser::ThrowStmtContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitThrowStmt(this);
}

std::any TzdLangParser::ThrowStmtContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitThrowStmt(this);
  else
    return visitor->visitChildren(this);
}
//----------------- FunDeclStmtContext ------------------------------------------------------------------

TzdLangParser::FunctionDeclarationContext* TzdLangParser::FunDeclStmtContext::functionDeclaration() {
  return getRuleContext<TzdLangParser::FunctionDeclarationContext>(0);
}

TzdLangParser::FunDeclStmtContext::FunDeclStmtContext(StatementContext *ctx) { copyFrom(ctx); }

void TzdLangParser::FunDeclStmtContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterFunDeclStmt(this);
}
void TzdLangParser::FunDeclStmtContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitFunDeclStmt(this);
}

std::any TzdLangParser::FunDeclStmtContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitFunDeclStmt(this);
  else
    return visitor->visitChildren(this);
}
//----------------- TryCatchStmtContext ------------------------------------------------------------------

tree::TerminalNode* TzdLangParser::TryCatchStmtContext::KW_TRY() {
  return getToken(TzdLangParser::KW_TRY, 0);
}

std::vector<TzdLangParser::BlockContext *> TzdLangParser::TryCatchStmtContext::block() {
  return getRuleContexts<TzdLangParser::BlockContext>();
}

TzdLangParser::BlockContext* TzdLangParser::TryCatchStmtContext::block(size_t i) {
  return getRuleContext<TzdLangParser::BlockContext>(i);
}

tree::TerminalNode* TzdLangParser::TryCatchStmtContext::KW_CATCH() {
  return getToken(TzdLangParser::KW_CATCH, 0);
}

tree::TerminalNode* TzdLangParser::TryCatchStmtContext::IDENTIFIER() {
  return getToken(TzdLangParser::IDENTIFIER, 0);
}

TzdLangParser::TryCatchStmtContext::TryCatchStmtContext(StatementContext *ctx) { copyFrom(ctx); }

void TzdLangParser::TryCatchStmtContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterTryCatchStmt(this);
}
void TzdLangParser::TryCatchStmtContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitTryCatchStmt(this);
}

std::any TzdLangParser::TryCatchStmtContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitTryCatchStmt(this);
  else
    return visitor->visitChildren(this);
}
TzdLangParser::StatementContext* TzdLangParser::statement() {
  StatementContext *_localctx = _tracker.createInstance<StatementContext>(_ctx, getState());
  enterRule(_localctx, 4, TzdLangParser::RuleStatement);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    setState(196);
    _errHandler->sync(this);
    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 11, _ctx)) {
    case 1: {
      _localctx = _tracker.createInstance<TzdLangParser::BlockStmtContext>(_localctx);
      enterOuterAlt(_localctx, 1);
      setState(90);
      block();
      break;
    }

    case 2: {
      _localctx = _tracker.createInstance<TzdLangParser::ClassDeclStmtContext>(_localctx);
      enterOuterAlt(_localctx, 2);
      setState(91);
      classDeclaration();
      break;
    }

    case 3: {
      _localctx = _tracker.createInstance<TzdLangParser::ModuleDeclStmtContext>(_localctx);
      enterOuterAlt(_localctx, 3);
      setState(92);
      moduleDeclaration();
      break;
    }

    case 4: {
      _localctx = _tracker.createInstance<TzdLangParser::AnnotationDeclStmtContext>(_localctx);
      enterOuterAlt(_localctx, 4);
      setState(93);
      annotationDeclaration();
      break;
    }

    case 5: {
      _localctx = _tracker.createInstance<TzdLangParser::EnumDeclStmtContext>(_localctx);
      enterOuterAlt(_localctx, 5);
      setState(94);
      enumDeclaration();
      break;
    }

    case 6: {
      _localctx = _tracker.createInstance<TzdLangParser::FunDeclStmtContext>(_localctx);
      enterOuterAlt(_localctx, 6);
      setState(95);
      functionDeclaration();
      break;
    }

    case 7: {
      _localctx = _tracker.createInstance<TzdLangParser::NativeFunDeclStmtContext>(_localctx);
      enterOuterAlt(_localctx, 7);
      setState(96);
      nativeFunctionDeclaration();
      break;
    }

    case 8: {
      _localctx = _tracker.createInstance<TzdLangParser::TupleUnpackStmtContext>(_localctx);
      enterOuterAlt(_localctx, 8);
      setState(98);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if (_la == TzdLangParser::KW_VAR) {
        setState(97);
        match(TzdLangParser::KW_VAR);
      }
      setState(100);
      match(TzdLangParser::T__1);
      setState(101);
      match(TzdLangParser::IDENTIFIER);
      setState(104); 
      _errHandler->sync(this);
      _la = _input->LA(1);
      do {
        setState(102);
        match(TzdLangParser::T__2);
        setState(103);
        match(TzdLangParser::IDENTIFIER);
        setState(106); 
        _errHandler->sync(this);
        _la = _input->LA(1);
      } while (_la == TzdLangParser::T__2);
      setState(108);
      match(TzdLangParser::T__3);
      setState(109);
      match(TzdLangParser::ASSIGN);
      setState(110);
      expression(0);
      setState(111);
      match(TzdLangParser::T__4);
      break;
    }

    case 9: {
      _localctx = _tracker.createInstance<TzdLangParser::VarDeclStmtContext>(_localctx);
      enterOuterAlt(_localctx, 9);
      setState(113);
      variableDeclaration();
      setState(114);
      match(TzdLangParser::T__4);
      break;
    }

    case 10: {
      _localctx = _tracker.createInstance<TzdLangParser::ImportStmtContext>(_localctx);
      enterOuterAlt(_localctx, 10);
      setState(116);
      importStatement();
      break;
    }

    case 11: {
      _localctx = _tracker.createInstance<TzdLangParser::ReturnStmtContext>(_localctx);
      enterOuterAlt(_localctx, 11);
      setState(117);
      match(TzdLangParser::KW_RET);
      setState(119);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if ((((_la & ~ 0x3fULL) == 0) &&
        ((1ULL << _la) & 504469131148402820) != 0) || ((((_la - 81) & ~ 0x3fULL) == 0) &&
        ((1ULL << (_la - 81)) & 492641) != 0)) {
        setState(118);
        expression(0);
      }
      setState(121);
      match(TzdLangParser::T__4);
      break;
    }

    case 12: {
      _localctx = _tracker.createInstance<TzdLangParser::IfStmtContext>(_localctx);
      enterOuterAlt(_localctx, 12);
      setState(122);
      match(TzdLangParser::KW_IF);
      setState(123);
      match(TzdLangParser::T__1);
      setState(124);
      expression(0);
      setState(125);
      match(TzdLangParser::T__3);
      setState(126);
      statement();
      setState(129);
      _errHandler->sync(this);

      switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 5, _ctx)) {
      case 1: {
        setState(127);
        match(TzdLangParser::KW_ELSE);
        setState(128);
        statement();
        break;
      }

      default:
        break;
      }
      break;
    }

    case 13: {
      _localctx = _tracker.createInstance<TzdLangParser::WhileStmtContext>(_localctx);
      enterOuterAlt(_localctx, 13);
      setState(131);
      match(TzdLangParser::KW_WHILE);
      setState(132);
      match(TzdLangParser::T__1);
      setState(133);
      expression(0);
      setState(134);
      match(TzdLangParser::T__3);
      setState(135);
      statement();
      break;
    }

    case 14: {
      _localctx = _tracker.createInstance<TzdLangParser::ForStmtContext>(_localctx);
      enterOuterAlt(_localctx, 14);
      setState(137);
      match(TzdLangParser::KW_FOR);
      setState(138);
      match(TzdLangParser::T__1);
      setState(140);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if ((((_la & ~ 0x3fULL) == 0) &&
        ((1ULL << _la) & 575963775232942212) != 0) || ((((_la - 81) & ~ 0x3fULL) == 0) &&
        ((1ULL << (_la - 81)) & 492641) != 0)) {
        setState(139);
        forInit();
      }
      setState(142);
      match(TzdLangParser::T__4);
      setState(144);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if ((((_la & ~ 0x3fULL) == 0) &&
        ((1ULL << _la) & 504469131148402820) != 0) || ((((_la - 81) & ~ 0x3fULL) == 0) &&
        ((1ULL << (_la - 81)) & 492641) != 0)) {
        setState(143);
        antlrcpp::downCast<ForStmtContext *>(_localctx)->cond = expression(0);
      }
      setState(146);
      match(TzdLangParser::T__4);
      setState(148);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if ((((_la & ~ 0x3fULL) == 0) &&
        ((1ULL << _la) & 504469131148402820) != 0) || ((((_la - 81) & ~ 0x3fULL) == 0) &&
        ((1ULL << (_la - 81)) & 492641) != 0)) {
        setState(147);
        antlrcpp::downCast<ForStmtContext *>(_localctx)->step = expression(0);
      }
      setState(150);
      match(TzdLangParser::T__3);
      setState(151);
      statement();
      break;
    }

    case 15: {
      _localctx = _tracker.createInstance<TzdLangParser::ForEachStmtContext>(_localctx);
      enterOuterAlt(_localctx, 15);
      setState(152);
      match(TzdLangParser::KW_FOR);
      setState(153);
      match(TzdLangParser::T__1);
      setState(154);
      forEachInit();
      setState(155);
      match(TzdLangParser::T__5);
      setState(156);
      expression(0);
      setState(157);
      match(TzdLangParser::T__3);
      setState(158);
      statement();
      break;
    }

    case 16: {
      _localctx = _tracker.createInstance<TzdLangParser::BreakStmtContext>(_localctx);
      enterOuterAlt(_localctx, 16);
      setState(160);
      match(TzdLangParser::KW_BREAK);
      setState(161);
      match(TzdLangParser::T__4);
      break;
    }

    case 17: {
      _localctx = _tracker.createInstance<TzdLangParser::ContinueStmtContext>(_localctx);
      enterOuterAlt(_localctx, 17);
      setState(162);
      match(TzdLangParser::KW_CONTINUE);
      setState(163);
      match(TzdLangParser::T__4);
      break;
    }

    case 18: {
      _localctx = _tracker.createInstance<TzdLangParser::SwitchStmtContext>(_localctx);
      enterOuterAlt(_localctx, 18);
      setState(164);
      match(TzdLangParser::KW_SWITCH);
      setState(165);
      match(TzdLangParser::T__1);
      setState(166);
      expression(0);
      setState(167);
      match(TzdLangParser::T__3);
      setState(168);
      match(TzdLangParser::T__6);
      setState(172);
      _errHandler->sync(this);
      _la = _input->LA(1);
      while (_la == TzdLangParser::KW_CASE) {
        setState(169);
        switchCase();
        setState(174);
        _errHandler->sync(this);
        _la = _input->LA(1);
      }
      setState(176);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if (_la == TzdLangParser::KW_DEFAULT) {
        setState(175);
        switchDefault();
      }
      setState(178);
      match(TzdLangParser::T__7);
      break;
    }

    case 19: {
      _localctx = _tracker.createInstance<TzdLangParser::TryCatchStmtContext>(_localctx);
      enterOuterAlt(_localctx, 19);
      setState(180);
      match(TzdLangParser::KW_TRY);
      setState(181);
      block();
      setState(182);
      match(TzdLangParser::KW_CATCH);
      setState(183);
      match(TzdLangParser::T__1);
      setState(184);
      match(TzdLangParser::IDENTIFIER);
      setState(185);
      match(TzdLangParser::T__3);
      setState(186);
      block();
      break;
    }

    case 20: {
      _localctx = _tracker.createInstance<TzdLangParser::ThrowStmtContext>(_localctx);
      enterOuterAlt(_localctx, 20);
      setState(188);
      match(TzdLangParser::KW_THROW);
      setState(189);
      expression(0);
      setState(190);
      match(TzdLangParser::T__4);
      break;
    }

    case 21: {
      _localctx = _tracker.createInstance<TzdLangParser::ExprStmtContext>(_localctx);
      enterOuterAlt(_localctx, 21);
      setState(192);
      expression(0);
      setState(193);
      match(TzdLangParser::T__4);
      break;
    }

    case 22: {
      _localctx = _tracker.createInstance<TzdLangParser::EmptyStmtContext>(_localctx);
      enterOuterAlt(_localctx, 22);
      setState(195);
      match(TzdLangParser::T__4);
      break;
    }

    default:
      break;
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- SwitchCaseContext ------------------------------------------------------------------

TzdLangParser::SwitchCaseContext::SwitchCaseContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* TzdLangParser::SwitchCaseContext::KW_CASE() {
  return getToken(TzdLangParser::KW_CASE, 0);
}

TzdLangParser::ExpressionContext* TzdLangParser::SwitchCaseContext::expression() {
  return getRuleContext<TzdLangParser::ExpressionContext>(0);
}

std::vector<TzdLangParser::StatementContext *> TzdLangParser::SwitchCaseContext::statement() {
  return getRuleContexts<TzdLangParser::StatementContext>();
}

TzdLangParser::StatementContext* TzdLangParser::SwitchCaseContext::statement(size_t i) {
  return getRuleContext<TzdLangParser::StatementContext>(i);
}


size_t TzdLangParser::SwitchCaseContext::getRuleIndex() const {
  return TzdLangParser::RuleSwitchCase;
}

void TzdLangParser::SwitchCaseContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterSwitchCase(this);
}

void TzdLangParser::SwitchCaseContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitSwitchCase(this);
}


std::any TzdLangParser::SwitchCaseContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitSwitchCase(this);
  else
    return visitor->visitChildren(this);
}

TzdLangParser::SwitchCaseContext* TzdLangParser::switchCase() {
  SwitchCaseContext *_localctx = _tracker.createInstance<SwitchCaseContext>(_ctx, getState());
  enterRule(_localctx, 6, TzdLangParser::RuleSwitchCase);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    size_t alt;
    enterOuterAlt(_localctx, 1);
    setState(198);
    match(TzdLangParser::KW_CASE);
    setState(199);
    expression(0);
    setState(200);
    match(TzdLangParser::T__5);
    setState(204);
    _errHandler->sync(this);
    alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 12, _ctx);
    while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER) {
      if (alt == 1) {
        setState(201);
        statement(); 
      }
      setState(206);
      _errHandler->sync(this);
      alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 12, _ctx);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- SwitchDefaultContext ------------------------------------------------------------------

TzdLangParser::SwitchDefaultContext::SwitchDefaultContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* TzdLangParser::SwitchDefaultContext::KW_DEFAULT() {
  return getToken(TzdLangParser::KW_DEFAULT, 0);
}

std::vector<TzdLangParser::StatementContext *> TzdLangParser::SwitchDefaultContext::statement() {
  return getRuleContexts<TzdLangParser::StatementContext>();
}

TzdLangParser::StatementContext* TzdLangParser::SwitchDefaultContext::statement(size_t i) {
  return getRuleContext<TzdLangParser::StatementContext>(i);
}


size_t TzdLangParser::SwitchDefaultContext::getRuleIndex() const {
  return TzdLangParser::RuleSwitchDefault;
}

void TzdLangParser::SwitchDefaultContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterSwitchDefault(this);
}

void TzdLangParser::SwitchDefaultContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitSwitchDefault(this);
}


std::any TzdLangParser::SwitchDefaultContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitSwitchDefault(this);
  else
    return visitor->visitChildren(this);
}

TzdLangParser::SwitchDefaultContext* TzdLangParser::switchDefault() {
  SwitchDefaultContext *_localctx = _tracker.createInstance<SwitchDefaultContext>(_ctx, getState());
  enterRule(_localctx, 8, TzdLangParser::RuleSwitchDefault);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    size_t alt;
    enterOuterAlt(_localctx, 1);
    setState(207);
    match(TzdLangParser::KW_DEFAULT);
    setState(208);
    match(TzdLangParser::T__5);
    setState(212);
    _errHandler->sync(this);
    alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 13, _ctx);
    while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER) {
      if (alt == 1) {
        setState(209);
        statement(); 
      }
      setState(214);
      _errHandler->sync(this);
      alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 13, _ctx);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- AnnotationDeclarationContext ------------------------------------------------------------------

TzdLangParser::AnnotationDeclarationContext::AnnotationDeclarationContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* TzdLangParser::AnnotationDeclarationContext::KW_CLASS() {
  return getToken(TzdLangParser::KW_CLASS, 0);
}

tree::TerminalNode* TzdLangParser::AnnotationDeclarationContext::IDENTIFIER() {
  return getToken(TzdLangParser::IDENTIFIER, 0);
}

TzdLangParser::ParamListContext* TzdLangParser::AnnotationDeclarationContext::paramList() {
  return getRuleContext<TzdLangParser::ParamListContext>(0);
}


size_t TzdLangParser::AnnotationDeclarationContext::getRuleIndex() const {
  return TzdLangParser::RuleAnnotationDeclaration;
}

void TzdLangParser::AnnotationDeclarationContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterAnnotationDeclaration(this);
}

void TzdLangParser::AnnotationDeclarationContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitAnnotationDeclaration(this);
}


std::any TzdLangParser::AnnotationDeclarationContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitAnnotationDeclaration(this);
  else
    return visitor->visitChildren(this);
}

TzdLangParser::AnnotationDeclarationContext* TzdLangParser::annotationDeclaration() {
  AnnotationDeclarationContext *_localctx = _tracker.createInstance<AnnotationDeclarationContext>(_ctx, getState());
  enterRule(_localctx, 10, TzdLangParser::RuleAnnotationDeclaration);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(215);
    match(TzdLangParser::KW_CLASS);
    setState(216);
    match(TzdLangParser::T__8);
    setState(217);
    match(TzdLangParser::IDENTIFIER);
    setState(218);
    match(TzdLangParser::T__1);
    setState(220);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if ((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & 71494648379473920) != 0) || _la == TzdLangParser::ELLIPSIS

    || _la == TzdLangParser::IDENTIFIER) {
      setState(219);
      paramList();
    }
    setState(222);
    match(TzdLangParser::T__3);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- EnumDeclarationContext ------------------------------------------------------------------

TzdLangParser::EnumDeclarationContext::EnumDeclarationContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* TzdLangParser::EnumDeclarationContext::KW_ENUM() {
  return getToken(TzdLangParser::KW_ENUM, 0);
}

tree::TerminalNode* TzdLangParser::EnumDeclarationContext::IDENTIFIER() {
  return getToken(TzdLangParser::IDENTIFIER, 0);
}

TzdLangParser::EnumListContext* TzdLangParser::EnumDeclarationContext::enumList() {
  return getRuleContext<TzdLangParser::EnumListContext>(0);
}


size_t TzdLangParser::EnumDeclarationContext::getRuleIndex() const {
  return TzdLangParser::RuleEnumDeclaration;
}

void TzdLangParser::EnumDeclarationContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterEnumDeclaration(this);
}

void TzdLangParser::EnumDeclarationContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitEnumDeclaration(this);
}


std::any TzdLangParser::EnumDeclarationContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitEnumDeclaration(this);
  else
    return visitor->visitChildren(this);
}

TzdLangParser::EnumDeclarationContext* TzdLangParser::enumDeclaration() {
  EnumDeclarationContext *_localctx = _tracker.createInstance<EnumDeclarationContext>(_ctx, getState());
  enterRule(_localctx, 12, TzdLangParser::RuleEnumDeclaration);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(224);
    match(TzdLangParser::KW_ENUM);
    setState(225);
    match(TzdLangParser::IDENTIFIER);
    setState(226);
    match(TzdLangParser::T__6);
    setState(228);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == TzdLangParser::IDENTIFIER) {
      setState(227);
      enumList();
    }
    setState(230);
    match(TzdLangParser::T__7);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- EnumListContext ------------------------------------------------------------------

TzdLangParser::EnumListContext::EnumListContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<tree::TerminalNode *> TzdLangParser::EnumListContext::IDENTIFIER() {
  return getTokens(TzdLangParser::IDENTIFIER);
}

tree::TerminalNode* TzdLangParser::EnumListContext::IDENTIFIER(size_t i) {
  return getToken(TzdLangParser::IDENTIFIER, i);
}


size_t TzdLangParser::EnumListContext::getRuleIndex() const {
  return TzdLangParser::RuleEnumList;
}

void TzdLangParser::EnumListContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterEnumList(this);
}

void TzdLangParser::EnumListContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitEnumList(this);
}


std::any TzdLangParser::EnumListContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitEnumList(this);
  else
    return visitor->visitChildren(this);
}

TzdLangParser::EnumListContext* TzdLangParser::enumList() {
  EnumListContext *_localctx = _tracker.createInstance<EnumListContext>(_ctx, getState());
  enterRule(_localctx, 14, TzdLangParser::RuleEnumList);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(232);
    match(TzdLangParser::IDENTIFIER);
    setState(237);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == TzdLangParser::T__2) {
      setState(233);
      match(TzdLangParser::T__2);
      setState(234);
      match(TzdLangParser::IDENTIFIER);
      setState(239);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- ClassDeclarationContext ------------------------------------------------------------------

TzdLangParser::ClassDeclarationContext::ClassDeclarationContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* TzdLangParser::ClassDeclarationContext::KW_CLASS() {
  return getToken(TzdLangParser::KW_CLASS, 0);
}

std::vector<TzdLangParser::QualifiedNameContext *> TzdLangParser::ClassDeclarationContext::qualifiedName() {
  return getRuleContexts<TzdLangParser::QualifiedNameContext>();
}

TzdLangParser::QualifiedNameContext* TzdLangParser::ClassDeclarationContext::qualifiedName(size_t i) {
  return getRuleContext<TzdLangParser::QualifiedNameContext>(i);
}

TzdLangParser::ClassBodyContext* TzdLangParser::ClassDeclarationContext::classBody() {
  return getRuleContext<TzdLangParser::ClassBodyContext>(0);
}

TzdLangParser::AnnotationUsageContext* TzdLangParser::ClassDeclarationContext::annotationUsage() {
  return getRuleContext<TzdLangParser::AnnotationUsageContext>(0);
}

tree::TerminalNode* TzdLangParser::ClassDeclarationContext::KW_EXTENDS() {
  return getToken(TzdLangParser::KW_EXTENDS, 0);
}


size_t TzdLangParser::ClassDeclarationContext::getRuleIndex() const {
  return TzdLangParser::RuleClassDeclaration;
}

void TzdLangParser::ClassDeclarationContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterClassDeclaration(this);
}

void TzdLangParser::ClassDeclarationContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitClassDeclaration(this);
}


std::any TzdLangParser::ClassDeclarationContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitClassDeclaration(this);
  else
    return visitor->visitChildren(this);
}

TzdLangParser::ClassDeclarationContext* TzdLangParser::classDeclaration() {
  ClassDeclarationContext *_localctx = _tracker.createInstance<ClassDeclarationContext>(_ctx, getState());
  enterRule(_localctx, 16, TzdLangParser::RuleClassDeclaration);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    setState(266);
    _errHandler->sync(this);
    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 21, _ctx)) {
    case 1: {
      enterOuterAlt(_localctx, 1);
      setState(241);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if (_la == TzdLangParser::T__8) {
        setState(240);
        annotationUsage();
      }
      setState(243);
      match(TzdLangParser::KW_CLASS);
      setState(244);
      qualifiedName();
      setState(247);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if (_la == TzdLangParser::T__5) {
        setState(245);
        match(TzdLangParser::T__5);
        setState(246);
        qualifiedName();
      }
      setState(249);
      match(TzdLangParser::T__6);
      setState(250);
      classBody();
      setState(251);
      match(TzdLangParser::T__7);
      break;
    }

    case 2: {
      enterOuterAlt(_localctx, 2);
      setState(254);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if (_la == TzdLangParser::T__8) {
        setState(253);
        annotationUsage();
      }
      setState(256);
      match(TzdLangParser::KW_CLASS);
      setState(257);
      qualifiedName();
      setState(260);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if (_la == TzdLangParser::KW_EXTENDS) {
        setState(258);
        match(TzdLangParser::KW_EXTENDS);
        setState(259);
        qualifiedName();
      }
      setState(262);
      match(TzdLangParser::T__6);
      setState(263);
      classBody();
      setState(264);
      match(TzdLangParser::T__7);
      break;
    }

    default:
      break;
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- ClassBodyContext ------------------------------------------------------------------

TzdLangParser::ClassBodyContext::ClassBodyContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<TzdLangParser::ClassMemberContext *> TzdLangParser::ClassBodyContext::classMember() {
  return getRuleContexts<TzdLangParser::ClassMemberContext>();
}

TzdLangParser::ClassMemberContext* TzdLangParser::ClassBodyContext::classMember(size_t i) {
  return getRuleContext<TzdLangParser::ClassMemberContext>(i);
}


size_t TzdLangParser::ClassBodyContext::getRuleIndex() const {
  return TzdLangParser::RuleClassBody;
}

void TzdLangParser::ClassBodyContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterClassBody(this);
}

void TzdLangParser::ClassBodyContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitClassBody(this);
}


std::any TzdLangParser::ClassBodyContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitClassBody(this);
  else
    return visitor->visitChildren(this);
}

TzdLangParser::ClassBodyContext* TzdLangParser::classBody() {
  ClassBodyContext *_localctx = _tracker.createInstance<ClassBodyContext>(_ctx, getState());
  enterRule(_localctx, 18, TzdLangParser::RuleClassBody);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(271);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while ((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & 4035936768) != 0) || _la == TzdLangParser::IDENTIFIER) {
      setState(268);
      classMember();
      setState(273);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- ClassMemberContext ------------------------------------------------------------------

TzdLangParser::ClassMemberContext::ClassMemberContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

TzdLangParser::MemberDeclContext* TzdLangParser::ClassMemberContext::memberDecl() {
  return getRuleContext<TzdLangParser::MemberDeclContext>(0);
}

TzdLangParser::AnnotationUsageContext* TzdLangParser::ClassMemberContext::annotationUsage() {
  return getRuleContext<TzdLangParser::AnnotationUsageContext>(0);
}

TzdLangParser::AccessModifierContext* TzdLangParser::ClassMemberContext::accessModifier() {
  return getRuleContext<TzdLangParser::AccessModifierContext>(0);
}

TzdLangParser::NativeFunctionDeclarationContext* TzdLangParser::ClassMemberContext::nativeFunctionDeclaration() {
  return getRuleContext<TzdLangParser::NativeFunctionDeclarationContext>(0);
}


size_t TzdLangParser::ClassMemberContext::getRuleIndex() const {
  return TzdLangParser::RuleClassMember;
}

void TzdLangParser::ClassMemberContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterClassMember(this);
}

void TzdLangParser::ClassMemberContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitClassMember(this);
}


std::any TzdLangParser::ClassMemberContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitClassMember(this);
  else
    return visitor->visitChildren(this);
}

TzdLangParser::ClassMemberContext* TzdLangParser::classMember() {
  ClassMemberContext *_localctx = _tracker.createInstance<ClassMemberContext>(_ctx, getState());
  enterRule(_localctx, 20, TzdLangParser::RuleClassMember);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    setState(282);
    _errHandler->sync(this);
    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 25, _ctx)) {
    case 1: {
      enterOuterAlt(_localctx, 1);
      setState(275);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if (_la == TzdLangParser::T__8) {
        setState(274);
        annotationUsage();
      }
      setState(278);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if ((((_la & ~ 0x3fULL) == 0) &&
        ((1ULL << _la) & 1879048192) != 0)) {
        setState(277);
        accessModifier();
      }
      setState(280);
      memberDecl();
      break;
    }

    case 2: {
      enterOuterAlt(_localctx, 2);
      setState(281);
      nativeFunctionDeclaration();
      break;
    }

    default:
      break;
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- MemberDeclContext ------------------------------------------------------------------

TzdLangParser::MemberDeclContext::MemberDeclContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}


size_t TzdLangParser::MemberDeclContext::getRuleIndex() const {
  return TzdLangParser::RuleMemberDecl;
}

void TzdLangParser::MemberDeclContext::copyFrom(MemberDeclContext *ctx) {
  ParserRuleContext::copyFrom(ctx);
}

//----------------- ConstructorDeclContext ------------------------------------------------------------------

tree::TerminalNode* TzdLangParser::ConstructorDeclContext::IDENTIFIER() {
  return getToken(TzdLangParser::IDENTIFIER, 0);
}

TzdLangParser::BlockContext* TzdLangParser::ConstructorDeclContext::block() {
  return getRuleContext<TzdLangParser::BlockContext>(0);
}

TzdLangParser::ParamListContext* TzdLangParser::ConstructorDeclContext::paramList() {
  return getRuleContext<TzdLangParser::ParamListContext>(0);
}

TzdLangParser::ConstructorDeclContext::ConstructorDeclContext(MemberDeclContext *ctx) { copyFrom(ctx); }

void TzdLangParser::ConstructorDeclContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterConstructorDecl(this);
}
void TzdLangParser::ConstructorDeclContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitConstructorDecl(this);
}

std::any TzdLangParser::ConstructorDeclContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitConstructorDecl(this);
  else
    return visitor->visitChildren(this);
}
//----------------- FieldVarDeclContext ------------------------------------------------------------------

tree::TerminalNode* TzdLangParser::FieldVarDeclContext::KW_VAR() {
  return getToken(TzdLangParser::KW_VAR, 0);
}

TzdLangParser::TypeTypeContext* TzdLangParser::FieldVarDeclContext::typeType() {
  return getRuleContext<TzdLangParser::TypeTypeContext>(0);
}

tree::TerminalNode* TzdLangParser::FieldVarDeclContext::IDENTIFIER() {
  return getToken(TzdLangParser::IDENTIFIER, 0);
}

tree::TerminalNode* TzdLangParser::FieldVarDeclContext::ASSIGN() {
  return getToken(TzdLangParser::ASSIGN, 0);
}

TzdLangParser::ExpressionContext* TzdLangParser::FieldVarDeclContext::expression() {
  return getRuleContext<TzdLangParser::ExpressionContext>(0);
}

TzdLangParser::FieldVarDeclContext::FieldVarDeclContext(MemberDeclContext *ctx) { copyFrom(ctx); }

void TzdLangParser::FieldVarDeclContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterFieldVarDecl(this);
}
void TzdLangParser::FieldVarDeclContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitFieldVarDecl(this);
}

std::any TzdLangParser::FieldVarDeclContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitFieldVarDecl(this);
  else
    return visitor->visitChildren(this);
}
//----------------- MethodStaticDeclContext ------------------------------------------------------------------

tree::TerminalNode* TzdLangParser::MethodStaticDeclContext::KW_STATIC() {
  return getToken(TzdLangParser::KW_STATIC, 0);
}

tree::TerminalNode* TzdLangParser::MethodStaticDeclContext::KW_FUN() {
  return getToken(TzdLangParser::KW_FUN, 0);
}

tree::TerminalNode* TzdLangParser::MethodStaticDeclContext::IDENTIFIER() {
  return getToken(TzdLangParser::IDENTIFIER, 0);
}

TzdLangParser::BlockContext* TzdLangParser::MethodStaticDeclContext::block() {
  return getRuleContext<TzdLangParser::BlockContext>(0);
}

TzdLangParser::ParamListContext* TzdLangParser::MethodStaticDeclContext::paramList() {
  return getRuleContext<TzdLangParser::ParamListContext>(0);
}

tree::TerminalNode* TzdLangParser::MethodStaticDeclContext::ARROW() {
  return getToken(TzdLangParser::ARROW, 0);
}

TzdLangParser::TypeTypeContext* TzdLangParser::MethodStaticDeclContext::typeType() {
  return getRuleContext<TzdLangParser::TypeTypeContext>(0);
}

TzdLangParser::MethodStaticDeclContext::MethodStaticDeclContext(MemberDeclContext *ctx) { copyFrom(ctx); }

void TzdLangParser::MethodStaticDeclContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterMethodStaticDecl(this);
}
void TzdLangParser::MethodStaticDeclContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitMethodStaticDecl(this);
}

std::any TzdLangParser::MethodStaticDeclContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitMethodStaticDecl(this);
  else
    return visitor->visitChildren(this);
}
//----------------- MethodDeclContext ------------------------------------------------------------------

tree::TerminalNode* TzdLangParser::MethodDeclContext::KW_FUN() {
  return getToken(TzdLangParser::KW_FUN, 0);
}

tree::TerminalNode* TzdLangParser::MethodDeclContext::IDENTIFIER() {
  return getToken(TzdLangParser::IDENTIFIER, 0);
}

TzdLangParser::BlockContext* TzdLangParser::MethodDeclContext::block() {
  return getRuleContext<TzdLangParser::BlockContext>(0);
}

TzdLangParser::ParamListContext* TzdLangParser::MethodDeclContext::paramList() {
  return getRuleContext<TzdLangParser::ParamListContext>(0);
}

tree::TerminalNode* TzdLangParser::MethodDeclContext::ARROW() {
  return getToken(TzdLangParser::ARROW, 0);
}

TzdLangParser::TypeTypeContext* TzdLangParser::MethodDeclContext::typeType() {
  return getRuleContext<TzdLangParser::TypeTypeContext>(0);
}

TzdLangParser::MethodDeclContext::MethodDeclContext(MemberDeclContext *ctx) { copyFrom(ctx); }

void TzdLangParser::MethodDeclContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterMethodDecl(this);
}
void TzdLangParser::MethodDeclContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitMethodDecl(this);
}

std::any TzdLangParser::MethodDeclContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitMethodDecl(this);
  else
    return visitor->visitChildren(this);
}
//----------------- MethodAbstractDeclContext ------------------------------------------------------------------

tree::TerminalNode* TzdLangParser::MethodAbstractDeclContext::KW_ABSTRACT() {
  return getToken(TzdLangParser::KW_ABSTRACT, 0);
}

tree::TerminalNode* TzdLangParser::MethodAbstractDeclContext::KW_FUN() {
  return getToken(TzdLangParser::KW_FUN, 0);
}

tree::TerminalNode* TzdLangParser::MethodAbstractDeclContext::IDENTIFIER() {
  return getToken(TzdLangParser::IDENTIFIER, 0);
}

TzdLangParser::ParamListContext* TzdLangParser::MethodAbstractDeclContext::paramList() {
  return getRuleContext<TzdLangParser::ParamListContext>(0);
}

tree::TerminalNode* TzdLangParser::MethodAbstractDeclContext::ARROW() {
  return getToken(TzdLangParser::ARROW, 0);
}

TzdLangParser::TypeTypeContext* TzdLangParser::MethodAbstractDeclContext::typeType() {
  return getRuleContext<TzdLangParser::TypeTypeContext>(0);
}

TzdLangParser::MethodAbstractDeclContext::MethodAbstractDeclContext(MemberDeclContext *ctx) { copyFrom(ctx); }

void TzdLangParser::MethodAbstractDeclContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterMethodAbstractDecl(this);
}
void TzdLangParser::MethodAbstractDeclContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitMethodAbstractDecl(this);
}

std::any TzdLangParser::MethodAbstractDeclContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitMethodAbstractDecl(this);
  else
    return visitor->visitChildren(this);
}
//----------------- FieldConstDeclContext ------------------------------------------------------------------

tree::TerminalNode* TzdLangParser::FieldConstDeclContext::KW_CONST() {
  return getToken(TzdLangParser::KW_CONST, 0);
}

tree::TerminalNode* TzdLangParser::FieldConstDeclContext::IDENTIFIER() {
  return getToken(TzdLangParser::IDENTIFIER, 0);
}

tree::TerminalNode* TzdLangParser::FieldConstDeclContext::ASSIGN() {
  return getToken(TzdLangParser::ASSIGN, 0);
}

TzdLangParser::ExpressionContext* TzdLangParser::FieldConstDeclContext::expression() {
  return getRuleContext<TzdLangParser::ExpressionContext>(0);
}

TzdLangParser::TypeTypeContext* TzdLangParser::FieldConstDeclContext::typeType() {
  return getRuleContext<TzdLangParser::TypeTypeContext>(0);
}

TzdLangParser::FieldConstDeclContext::FieldConstDeclContext(MemberDeclContext *ctx) { copyFrom(ctx); }

void TzdLangParser::FieldConstDeclContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterFieldConstDecl(this);
}
void TzdLangParser::FieldConstDeclContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitFieldConstDecl(this);
}

std::any TzdLangParser::FieldConstDeclContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitFieldConstDecl(this);
  else
    return visitor->visitChildren(this);
}
//----------------- FieldLetDeclContext ------------------------------------------------------------------

tree::TerminalNode* TzdLangParser::FieldLetDeclContext::KW_LET() {
  return getToken(TzdLangParser::KW_LET, 0);
}

TzdLangParser::TypeTypeContext* TzdLangParser::FieldLetDeclContext::typeType() {
  return getRuleContext<TzdLangParser::TypeTypeContext>(0);
}

tree::TerminalNode* TzdLangParser::FieldLetDeclContext::IDENTIFIER() {
  return getToken(TzdLangParser::IDENTIFIER, 0);
}

tree::TerminalNode* TzdLangParser::FieldLetDeclContext::ASSIGN() {
  return getToken(TzdLangParser::ASSIGN, 0);
}

TzdLangParser::ExpressionContext* TzdLangParser::FieldLetDeclContext::expression() {
  return getRuleContext<TzdLangParser::ExpressionContext>(0);
}

TzdLangParser::FieldLetDeclContext::FieldLetDeclContext(MemberDeclContext *ctx) { copyFrom(ctx); }

void TzdLangParser::FieldLetDeclContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterFieldLetDecl(this);
}
void TzdLangParser::FieldLetDeclContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitFieldLetDecl(this);
}

std::any TzdLangParser::FieldLetDeclContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitFieldLetDecl(this);
  else
    return visitor->visitChildren(this);
}
TzdLangParser::MemberDeclContext* TzdLangParser::memberDecl() {
  MemberDeclContext *_localctx = _tracker.createInstance<MemberDeclContext>(_ctx, getState());
  enterRule(_localctx, 22, TzdLangParser::RuleMemberDecl);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    setState(357);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case TzdLangParser::KW_VAR: {
        _localctx = _tracker.createInstance<TzdLangParser::FieldVarDeclContext>(_localctx);
        enterOuterAlt(_localctx, 1);
        setState(284);
        match(TzdLangParser::KW_VAR);
        setState(285);
        typeType(0);
        setState(286);
        match(TzdLangParser::IDENTIFIER);
        setState(289);
        _errHandler->sync(this);

        _la = _input->LA(1);
        if (_la == TzdLangParser::ASSIGN) {
          setState(287);
          match(TzdLangParser::ASSIGN);
          setState(288);
          expression(0);
        }
        setState(291);
        match(TzdLangParser::T__4);
        break;
      }

      case TzdLangParser::KW_LET: {
        _localctx = _tracker.createInstance<TzdLangParser::FieldLetDeclContext>(_localctx);
        enterOuterAlt(_localctx, 2);
        setState(293);
        match(TzdLangParser::KW_LET);
        setState(294);
        typeType(0);
        setState(295);
        match(TzdLangParser::IDENTIFIER);
        setState(298);
        _errHandler->sync(this);

        _la = _input->LA(1);
        if (_la == TzdLangParser::ASSIGN) {
          setState(296);
          match(TzdLangParser::ASSIGN);
          setState(297);
          expression(0);
        }
        setState(300);
        match(TzdLangParser::T__4);
        break;
      }

      case TzdLangParser::KW_CONST: {
        _localctx = _tracker.createInstance<TzdLangParser::FieldConstDeclContext>(_localctx);
        enterOuterAlt(_localctx, 3);
        setState(302);
        match(TzdLangParser::KW_CONST);
        setState(303);
        match(TzdLangParser::IDENTIFIER);
        setState(306);
        _errHandler->sync(this);

        _la = _input->LA(1);
        if (_la == TzdLangParser::T__5) {
          setState(304);
          match(TzdLangParser::T__5);
          setState(305);
          typeType(0);
        }
        setState(308);
        match(TzdLangParser::ASSIGN);
        setState(309);
        expression(0);
        setState(310);
        match(TzdLangParser::T__4);
        break;
      }

      case TzdLangParser::KW_STATIC: {
        _localctx = _tracker.createInstance<TzdLangParser::MethodStaticDeclContext>(_localctx);
        enterOuterAlt(_localctx, 4);
        setState(312);
        match(TzdLangParser::KW_STATIC);
        setState(313);
        match(TzdLangParser::KW_FUN);
        setState(314);
        match(TzdLangParser::IDENTIFIER);
        setState(315);
        match(TzdLangParser::T__1);
        setState(317);
        _errHandler->sync(this);

        _la = _input->LA(1);
        if ((((_la & ~ 0x3fULL) == 0) &&
          ((1ULL << _la) & 71494648379473920) != 0) || _la == TzdLangParser::ELLIPSIS

        || _la == TzdLangParser::IDENTIFIER) {
          setState(316);
          paramList();
        }
        setState(319);
        match(TzdLangParser::T__3);
        setState(322);
        _errHandler->sync(this);

        _la = _input->LA(1);
        if (_la == TzdLangParser::ARROW) {
          setState(320);
          match(TzdLangParser::ARROW);
          setState(321);
          typeType(0);
        }
        setState(324);
        block();
        break;
      }

      case TzdLangParser::KW_ABSTRACT: {
        _localctx = _tracker.createInstance<TzdLangParser::MethodAbstractDeclContext>(_localctx);
        enterOuterAlt(_localctx, 5);
        setState(325);
        match(TzdLangParser::KW_ABSTRACT);
        setState(326);
        match(TzdLangParser::KW_FUN);
        setState(327);
        match(TzdLangParser::IDENTIFIER);
        setState(328);
        match(TzdLangParser::T__1);
        setState(330);
        _errHandler->sync(this);

        _la = _input->LA(1);
        if ((((_la & ~ 0x3fULL) == 0) &&
          ((1ULL << _la) & 71494648379473920) != 0) || _la == TzdLangParser::ELLIPSIS

        || _la == TzdLangParser::IDENTIFIER) {
          setState(329);
          paramList();
        }
        setState(332);
        match(TzdLangParser::T__3);
        setState(335);
        _errHandler->sync(this);

        _la = _input->LA(1);
        if (_la == TzdLangParser::ARROW) {
          setState(333);
          match(TzdLangParser::ARROW);
          setState(334);
          typeType(0);
        }
        setState(337);
        match(TzdLangParser::T__4);
        break;
      }

      case TzdLangParser::KW_FUN: {
        _localctx = _tracker.createInstance<TzdLangParser::MethodDeclContext>(_localctx);
        enterOuterAlt(_localctx, 6);
        setState(338);
        match(TzdLangParser::KW_FUN);
        setState(339);
        match(TzdLangParser::IDENTIFIER);
        setState(340);
        match(TzdLangParser::T__1);
        setState(342);
        _errHandler->sync(this);

        _la = _input->LA(1);
        if ((((_la & ~ 0x3fULL) == 0) &&
          ((1ULL << _la) & 71494648379473920) != 0) || _la == TzdLangParser::ELLIPSIS

        || _la == TzdLangParser::IDENTIFIER) {
          setState(341);
          paramList();
        }
        setState(344);
        match(TzdLangParser::T__3);
        setState(347);
        _errHandler->sync(this);

        _la = _input->LA(1);
        if (_la == TzdLangParser::ARROW) {
          setState(345);
          match(TzdLangParser::ARROW);
          setState(346);
          typeType(0);
        }
        setState(349);
        block();
        break;
      }

      case TzdLangParser::IDENTIFIER: {
        _localctx = _tracker.createInstance<TzdLangParser::ConstructorDeclContext>(_localctx);
        enterOuterAlt(_localctx, 7);
        setState(350);
        match(TzdLangParser::IDENTIFIER);
        setState(351);
        match(TzdLangParser::T__1);
        setState(353);
        _errHandler->sync(this);

        _la = _input->LA(1);
        if ((((_la & ~ 0x3fULL) == 0) &&
          ((1ULL << _la) & 71494648379473920) != 0) || _la == TzdLangParser::ELLIPSIS

        || _la == TzdLangParser::IDENTIFIER) {
          setState(352);
          paramList();
        }
        setState(355);
        match(TzdLangParser::T__3);
        setState(356);
        block();
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- AnnotationUsageContext ------------------------------------------------------------------

TzdLangParser::AnnotationUsageContext::AnnotationUsageContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* TzdLangParser::AnnotationUsageContext::IDENTIFIER() {
  return getToken(TzdLangParser::IDENTIFIER, 0);
}

TzdLangParser::ExprListContext* TzdLangParser::AnnotationUsageContext::exprList() {
  return getRuleContext<TzdLangParser::ExprListContext>(0);
}


size_t TzdLangParser::AnnotationUsageContext::getRuleIndex() const {
  return TzdLangParser::RuleAnnotationUsage;
}

void TzdLangParser::AnnotationUsageContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterAnnotationUsage(this);
}

void TzdLangParser::AnnotationUsageContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitAnnotationUsage(this);
}


std::any TzdLangParser::AnnotationUsageContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitAnnotationUsage(this);
  else
    return visitor->visitChildren(this);
}

TzdLangParser::AnnotationUsageContext* TzdLangParser::annotationUsage() {
  AnnotationUsageContext *_localctx = _tracker.createInstance<AnnotationUsageContext>(_ctx, getState());
  enterRule(_localctx, 24, TzdLangParser::RuleAnnotationUsage);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(359);
    match(TzdLangParser::T__8);
    setState(360);
    match(TzdLangParser::IDENTIFIER);
    setState(366);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == TzdLangParser::T__1) {
      setState(361);
      match(TzdLangParser::T__1);
      setState(363);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if ((((_la & ~ 0x3fULL) == 0) &&
        ((1ULL << _la) & 504469131148402820) != 0) || ((((_la - 81) & ~ 0x3fULL) == 0) &&
        ((1ULL << (_la - 81)) & 492641) != 0)) {
        setState(362);
        exprList();
      }
      setState(365);
      match(TzdLangParser::T__3);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- AccessModifierContext ------------------------------------------------------------------

TzdLangParser::AccessModifierContext::AccessModifierContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* TzdLangParser::AccessModifierContext::KW_PUBLIC() {
  return getToken(TzdLangParser::KW_PUBLIC, 0);
}

tree::TerminalNode* TzdLangParser::AccessModifierContext::KW_PRIVATE() {
  return getToken(TzdLangParser::KW_PRIVATE, 0);
}

tree::TerminalNode* TzdLangParser::AccessModifierContext::KW_PROTECTED() {
  return getToken(TzdLangParser::KW_PROTECTED, 0);
}


size_t TzdLangParser::AccessModifierContext::getRuleIndex() const {
  return TzdLangParser::RuleAccessModifier;
}

void TzdLangParser::AccessModifierContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterAccessModifier(this);
}

void TzdLangParser::AccessModifierContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitAccessModifier(this);
}


std::any TzdLangParser::AccessModifierContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitAccessModifier(this);
  else
    return visitor->visitChildren(this);
}

TzdLangParser::AccessModifierContext* TzdLangParser::accessModifier() {
  AccessModifierContext *_localctx = _tracker.createInstance<AccessModifierContext>(_ctx, getState());
  enterRule(_localctx, 26, TzdLangParser::RuleAccessModifier);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(368);
    _la = _input->LA(1);
    if (!((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & 1879048192) != 0))) {
    _errHandler->recoverInline(this);
    }
    else {
      _errHandler->reportMatch(this);
      consume();
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- FunctionDeclarationContext ------------------------------------------------------------------

TzdLangParser::FunctionDeclarationContext::FunctionDeclarationContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* TzdLangParser::FunctionDeclarationContext::KW_FUN() {
  return getToken(TzdLangParser::KW_FUN, 0);
}

tree::TerminalNode* TzdLangParser::FunctionDeclarationContext::IDENTIFIER() {
  return getToken(TzdLangParser::IDENTIFIER, 0);
}

TzdLangParser::BlockContext* TzdLangParser::FunctionDeclarationContext::block() {
  return getRuleContext<TzdLangParser::BlockContext>(0);
}

TzdLangParser::AnnotationUsageContext* TzdLangParser::FunctionDeclarationContext::annotationUsage() {
  return getRuleContext<TzdLangParser::AnnotationUsageContext>(0);
}

TzdLangParser::ParamListContext* TzdLangParser::FunctionDeclarationContext::paramList() {
  return getRuleContext<TzdLangParser::ParamListContext>(0);
}

tree::TerminalNode* TzdLangParser::FunctionDeclarationContext::ARROW() {
  return getToken(TzdLangParser::ARROW, 0);
}

TzdLangParser::TypeTypeContext* TzdLangParser::FunctionDeclarationContext::typeType() {
  return getRuleContext<TzdLangParser::TypeTypeContext>(0);
}


size_t TzdLangParser::FunctionDeclarationContext::getRuleIndex() const {
  return TzdLangParser::RuleFunctionDeclaration;
}

void TzdLangParser::FunctionDeclarationContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterFunctionDeclaration(this);
}

void TzdLangParser::FunctionDeclarationContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitFunctionDeclaration(this);
}


std::any TzdLangParser::FunctionDeclarationContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitFunctionDeclaration(this);
  else
    return visitor->visitChildren(this);
}

TzdLangParser::FunctionDeclarationContext* TzdLangParser::functionDeclaration() {
  FunctionDeclarationContext *_localctx = _tracker.createInstance<FunctionDeclarationContext>(_ctx, getState());
  enterRule(_localctx, 28, TzdLangParser::RuleFunctionDeclaration);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(371);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == TzdLangParser::T__8) {
      setState(370);
      annotationUsage();
    }
    setState(373);
    match(TzdLangParser::KW_FUN);
    setState(374);
    match(TzdLangParser::IDENTIFIER);
    setState(375);
    match(TzdLangParser::T__1);
    setState(377);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if ((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & 71494648379473920) != 0) || _la == TzdLangParser::ELLIPSIS

    || _la == TzdLangParser::IDENTIFIER) {
      setState(376);
      paramList();
    }
    setState(379);
    match(TzdLangParser::T__3);
    setState(382);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == TzdLangParser::ARROW) {
      setState(380);
      match(TzdLangParser::ARROW);
      setState(381);
      typeType(0);
    }
    setState(384);
    block();
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- NativeFunctionDeclarationContext ------------------------------------------------------------------

TzdLangParser::NativeFunctionDeclarationContext::NativeFunctionDeclarationContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* TzdLangParser::NativeFunctionDeclarationContext::KW_NATIVE() {
  return getToken(TzdLangParser::KW_NATIVE, 0);
}

tree::TerminalNode* TzdLangParser::NativeFunctionDeclarationContext::KW_FUN() {
  return getToken(TzdLangParser::KW_FUN, 0);
}

tree::TerminalNode* TzdLangParser::NativeFunctionDeclarationContext::IDENTIFIER() {
  return getToken(TzdLangParser::IDENTIFIER, 0);
}

TzdLangParser::AnnotationUsageContext* TzdLangParser::NativeFunctionDeclarationContext::annotationUsage() {
  return getRuleContext<TzdLangParser::AnnotationUsageContext>(0);
}

TzdLangParser::ParamListContext* TzdLangParser::NativeFunctionDeclarationContext::paramList() {
  return getRuleContext<TzdLangParser::ParamListContext>(0);
}

tree::TerminalNode* TzdLangParser::NativeFunctionDeclarationContext::ARROW() {
  return getToken(TzdLangParser::ARROW, 0);
}

TzdLangParser::TypeTypeContext* TzdLangParser::NativeFunctionDeclarationContext::typeType() {
  return getRuleContext<TzdLangParser::TypeTypeContext>(0);
}

TzdLangParser::NativeAttrListContext* TzdLangParser::NativeFunctionDeclarationContext::nativeAttrList() {
  return getRuleContext<TzdLangParser::NativeAttrListContext>(0);
}


size_t TzdLangParser::NativeFunctionDeclarationContext::getRuleIndex() const {
  return TzdLangParser::RuleNativeFunctionDeclaration;
}

void TzdLangParser::NativeFunctionDeclarationContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterNativeFunctionDeclaration(this);
}

void TzdLangParser::NativeFunctionDeclarationContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitNativeFunctionDeclaration(this);
}


std::any TzdLangParser::NativeFunctionDeclarationContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitNativeFunctionDeclaration(this);
  else
    return visitor->visitChildren(this);
}

TzdLangParser::NativeFunctionDeclarationContext* TzdLangParser::nativeFunctionDeclaration() {
  NativeFunctionDeclarationContext *_localctx = _tracker.createInstance<NativeFunctionDeclarationContext>(_ctx, getState());
  enterRule(_localctx, 30, TzdLangParser::RuleNativeFunctionDeclaration);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(387);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == TzdLangParser::T__8) {
      setState(386);
      annotationUsage();
    }
    setState(389);
    match(TzdLangParser::KW_NATIVE);
    setState(390);
    match(TzdLangParser::KW_FUN);
    setState(391);
    match(TzdLangParser::IDENTIFIER);
    setState(392);
    match(TzdLangParser::T__1);
    setState(394);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if ((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & 71494648379473920) != 0) || _la == TzdLangParser::ELLIPSIS

    || _la == TzdLangParser::IDENTIFIER) {
      setState(393);
      paramList();
    }
    setState(396);
    match(TzdLangParser::T__3);
    setState(399);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == TzdLangParser::ARROW) {
      setState(397);
      match(TzdLangParser::ARROW);
      setState(398);
      typeType(0);
    }
    setState(401);
    match(TzdLangParser::T__1);
    setState(403);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if ((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & 71494650526964736) != 0) || _la == TzdLangParser::IDENTIFIER) {
      setState(402);
      nativeAttrList();
    }
    setState(405);
    match(TzdLangParser::T__3);
    setState(406);
    match(TzdLangParser::T__4);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- NativeAttrListContext ------------------------------------------------------------------

TzdLangParser::NativeAttrListContext::NativeAttrListContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<TzdLangParser::NativeAttrContext *> TzdLangParser::NativeAttrListContext::nativeAttr() {
  return getRuleContexts<TzdLangParser::NativeAttrContext>();
}

TzdLangParser::NativeAttrContext* TzdLangParser::NativeAttrListContext::nativeAttr(size_t i) {
  return getRuleContext<TzdLangParser::NativeAttrContext>(i);
}


size_t TzdLangParser::NativeAttrListContext::getRuleIndex() const {
  return TzdLangParser::RuleNativeAttrList;
}

void TzdLangParser::NativeAttrListContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterNativeAttrList(this);
}

void TzdLangParser::NativeAttrListContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitNativeAttrList(this);
}


std::any TzdLangParser::NativeAttrListContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitNativeAttrList(this);
  else
    return visitor->visitChildren(this);
}

TzdLangParser::NativeAttrListContext* TzdLangParser::nativeAttrList() {
  NativeAttrListContext *_localctx = _tracker.createInstance<NativeAttrListContext>(_ctx, getState());
  enterRule(_localctx, 32, TzdLangParser::RuleNativeAttrList);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(408);
    nativeAttr();
    setState(413);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == TzdLangParser::T__2) {
      setState(409);
      match(TzdLangParser::T__2);
      setState(410);
      nativeAttr();
      setState(415);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- NativeAttrContext ------------------------------------------------------------------

TzdLangParser::NativeAttrContext::NativeAttrContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* TzdLangParser::NativeAttrContext::ASSIGN() {
  return getToken(TzdLangParser::ASSIGN, 0);
}

tree::TerminalNode* TzdLangParser::NativeAttrContext::STRING() {
  return getToken(TzdLangParser::STRING, 0);
}

tree::TerminalNode* TzdLangParser::NativeAttrContext::INTEGER() {
  return getToken(TzdLangParser::INTEGER, 0);
}

tree::TerminalNode* TzdLangParser::NativeAttrContext::IDENTIFIER() {
  return getToken(TzdLangParser::IDENTIFIER, 0);
}

TzdLangParser::NativePropKeyContext* TzdLangParser::NativeAttrContext::nativePropKey() {
  return getRuleContext<TzdLangParser::NativePropKeyContext>(0);
}


size_t TzdLangParser::NativeAttrContext::getRuleIndex() const {
  return TzdLangParser::RuleNativeAttr;
}

void TzdLangParser::NativeAttrContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterNativeAttr(this);
}

void TzdLangParser::NativeAttrContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitNativeAttr(this);
}


std::any TzdLangParser::NativeAttrContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitNativeAttr(this);
  else
    return visitor->visitChildren(this);
}

TzdLangParser::NativeAttrContext* TzdLangParser::nativeAttr() {
  NativeAttrContext *_localctx = _tracker.createInstance<NativeAttrContext>(_ctx, getState());
  enterRule(_localctx, 34, TzdLangParser::RuleNativeAttr);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(418);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case TzdLangParser::IDENTIFIER: {
        setState(416);
        match(TzdLangParser::IDENTIFIER);
        break;
      }

      case TzdLangParser::T__9:
      case TzdLangParser::T__10:
      case TzdLangParser::T__11:
      case TzdLangParser::KW_FUN:
      case TzdLangParser::KW_RET:
      case TzdLangParser::T_INT:
      case TzdLangParser::T_FLOAT:
      case TzdLangParser::T_STRING:
      case TzdLangParser::T_BOOL:
      case TzdLangParser::T_VOID:
      case TzdLangParser::T_PTR:
      case TzdLangParser::T_FUNCTION: {
        setState(417);
        nativePropKey();
        break;
      }

    default:
      throw NoViableAltException(this);
    }
    setState(420);
    match(TzdLangParser::ASSIGN);
    setState(421);
    _la = _input->LA(1);
    if (!(_la == TzdLangParser::INTEGER

    || _la == TzdLangParser::STRING)) {
    _errHandler->recoverInline(this);
    }
    else {
      _errHandler->reportMatch(this);
      consume();
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- NativePropKeyContext ------------------------------------------------------------------

TzdLangParser::NativePropKeyContext::NativePropKeyContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* TzdLangParser::NativePropKeyContext::T_INT() {
  return getToken(TzdLangParser::T_INT, 0);
}

tree::TerminalNode* TzdLangParser::NativePropKeyContext::T_STRING() {
  return getToken(TzdLangParser::T_STRING, 0);
}

tree::TerminalNode* TzdLangParser::NativePropKeyContext::T_FLOAT() {
  return getToken(TzdLangParser::T_FLOAT, 0);
}

tree::TerminalNode* TzdLangParser::NativePropKeyContext::T_BOOL() {
  return getToken(TzdLangParser::T_BOOL, 0);
}

tree::TerminalNode* TzdLangParser::NativePropKeyContext::T_VOID() {
  return getToken(TzdLangParser::T_VOID, 0);
}

tree::TerminalNode* TzdLangParser::NativePropKeyContext::T_PTR() {
  return getToken(TzdLangParser::T_PTR, 0);
}

tree::TerminalNode* TzdLangParser::NativePropKeyContext::T_FUNCTION() {
  return getToken(TzdLangParser::T_FUNCTION, 0);
}

tree::TerminalNode* TzdLangParser::NativePropKeyContext::KW_RET() {
  return getToken(TzdLangParser::KW_RET, 0);
}

tree::TerminalNode* TzdLangParser::NativePropKeyContext::KW_FUN() {
  return getToken(TzdLangParser::KW_FUN, 0);
}


size_t TzdLangParser::NativePropKeyContext::getRuleIndex() const {
  return TzdLangParser::RuleNativePropKey;
}

void TzdLangParser::NativePropKeyContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterNativePropKey(this);
}

void TzdLangParser::NativePropKeyContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitNativePropKey(this);
}


std::any TzdLangParser::NativePropKeyContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitNativePropKey(this);
  else
    return visitor->visitChildren(this);
}

TzdLangParser::NativePropKeyContext* TzdLangParser::nativePropKey() {
  NativePropKeyContext *_localctx = _tracker.createInstance<NativePropKeyContext>(_ctx, getState());
  enterRule(_localctx, 36, TzdLangParser::RuleNativePropKey);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(423);
    _la = _input->LA(1);
    if (!((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & 71494650526964736) != 0))) {
    _errHandler->recoverInline(this);
    }
    else {
      _errHandler->reportMatch(this);
      consume();
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- VariableDeclarationContext ------------------------------------------------------------------

TzdLangParser::VariableDeclarationContext::VariableDeclarationContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

TzdLangParser::TypeTypeContext* TzdLangParser::VariableDeclarationContext::typeType() {
  return getRuleContext<TzdLangParser::TypeTypeContext>(0);
}

tree::TerminalNode* TzdLangParser::VariableDeclarationContext::IDENTIFIER() {
  return getToken(TzdLangParser::IDENTIFIER, 0);
}

tree::TerminalNode* TzdLangParser::VariableDeclarationContext::ASSIGN() {
  return getToken(TzdLangParser::ASSIGN, 0);
}

TzdLangParser::ExpressionContext* TzdLangParser::VariableDeclarationContext::expression() {
  return getRuleContext<TzdLangParser::ExpressionContext>(0);
}

tree::TerminalNode* TzdLangParser::VariableDeclarationContext::KW_VAR() {
  return getToken(TzdLangParser::KW_VAR, 0);
}


size_t TzdLangParser::VariableDeclarationContext::getRuleIndex() const {
  return TzdLangParser::RuleVariableDeclaration;
}

void TzdLangParser::VariableDeclarationContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterVariableDeclaration(this);
}

void TzdLangParser::VariableDeclarationContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitVariableDeclaration(this);
}


std::any TzdLangParser::VariableDeclarationContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitVariableDeclaration(this);
  else
    return visitor->visitChildren(this);
}

TzdLangParser::VariableDeclarationContext* TzdLangParser::variableDeclaration() {
  VariableDeclarationContext *_localctx = _tracker.createInstance<VariableDeclarationContext>(_ctx, getState());
  enterRule(_localctx, 38, TzdLangParser::RuleVariableDeclaration);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    setState(444);
    _errHandler->sync(this);
    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 51, _ctx)) {
    case 1: {
      enterOuterAlt(_localctx, 1);
      setState(425);
      typeType(0);
      setState(426);
      match(TzdLangParser::IDENTIFIER);
      setState(429);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if (_la == TzdLangParser::ASSIGN) {
        setState(427);
        match(TzdLangParser::ASSIGN);
        setState(428);
        expression(0);
      }
      break;
    }

    case 2: {
      enterOuterAlt(_localctx, 2);
      setState(431);
      match(TzdLangParser::KW_VAR);
      setState(432);
      match(TzdLangParser::IDENTIFIER);
      setState(435);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if (_la == TzdLangParser::ASSIGN) {
        setState(433);
        match(TzdLangParser::ASSIGN);
        setState(434);
        expression(0);
      }
      break;
    }

    case 3: {
      enterOuterAlt(_localctx, 3);
      setState(437);
      match(TzdLangParser::IDENTIFIER);
      setState(438);
      match(TzdLangParser::T__5);
      setState(439);
      typeType(0);
      setState(442);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if (_la == TzdLangParser::ASSIGN) {
        setState(440);
        match(TzdLangParser::ASSIGN);
        setState(441);
        expression(0);
      }
      break;
    }

    default:
      break;
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- ForInitContext ------------------------------------------------------------------

TzdLangParser::ForInitContext::ForInitContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

TzdLangParser::VariableDeclarationContext* TzdLangParser::ForInitContext::variableDeclaration() {
  return getRuleContext<TzdLangParser::VariableDeclarationContext>(0);
}

TzdLangParser::ExpressionContext* TzdLangParser::ForInitContext::expression() {
  return getRuleContext<TzdLangParser::ExpressionContext>(0);
}


size_t TzdLangParser::ForInitContext::getRuleIndex() const {
  return TzdLangParser::RuleForInit;
}

void TzdLangParser::ForInitContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterForInit(this);
}

void TzdLangParser::ForInitContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitForInit(this);
}


std::any TzdLangParser::ForInitContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitForInit(this);
  else
    return visitor->visitChildren(this);
}

TzdLangParser::ForInitContext* TzdLangParser::forInit() {
  ForInitContext *_localctx = _tracker.createInstance<ForInitContext>(_ctx, getState());
  enterRule(_localctx, 40, TzdLangParser::RuleForInit);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    setState(448);
    _errHandler->sync(this);
    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 52, _ctx)) {
    case 1: {
      enterOuterAlt(_localctx, 1);
      setState(446);
      variableDeclaration();
      break;
    }

    case 2: {
      enterOuterAlt(_localctx, 2);
      setState(447);
      expression(0);
      break;
    }

    default:
      break;
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- ForEachInitContext ------------------------------------------------------------------

TzdLangParser::ForEachInitContext::ForEachInitContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* TzdLangParser::ForEachInitContext::IDENTIFIER() {
  return getToken(TzdLangParser::IDENTIFIER, 0);
}

TzdLangParser::TypeTypeContext* TzdLangParser::ForEachInitContext::typeType() {
  return getRuleContext<TzdLangParser::TypeTypeContext>(0);
}

tree::TerminalNode* TzdLangParser::ForEachInitContext::KW_VAR() {
  return getToken(TzdLangParser::KW_VAR, 0);
}


size_t TzdLangParser::ForEachInitContext::getRuleIndex() const {
  return TzdLangParser::RuleForEachInit;
}

void TzdLangParser::ForEachInitContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterForEachInit(this);
}

void TzdLangParser::ForEachInitContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitForEachInit(this);
}


std::any TzdLangParser::ForEachInitContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitForEachInit(this);
  else
    return visitor->visitChildren(this);
}

TzdLangParser::ForEachInitContext* TzdLangParser::forEachInit() {
  ForEachInitContext *_localctx = _tracker.createInstance<ForEachInitContext>(_ctx, getState());
  enterRule(_localctx, 42, TzdLangParser::RuleForEachInit);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(452);
    _errHandler->sync(this);

    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 53, _ctx)) {
    case 1: {
      setState(450);
      typeType(0);
      break;
    }

    case 2: {
      setState(451);
      match(TzdLangParser::KW_VAR);
      break;
    }

    default:
      break;
    }
    setState(454);
    match(TzdLangParser::IDENTIFIER);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- ModuleDeclarationContext ------------------------------------------------------------------

TzdLangParser::ModuleDeclarationContext::ModuleDeclarationContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* TzdLangParser::ModuleDeclarationContext::IDENTIFIER() {
  return getToken(TzdLangParser::IDENTIFIER, 0);
}

TzdLangParser::QualifiedNameContext* TzdLangParser::ModuleDeclarationContext::qualifiedName() {
  return getRuleContext<TzdLangParser::QualifiedNameContext>(0);
}

TzdLangParser::BlockContext* TzdLangParser::ModuleDeclarationContext::block() {
  return getRuleContext<TzdLangParser::BlockContext>(0);
}


size_t TzdLangParser::ModuleDeclarationContext::getRuleIndex() const {
  return TzdLangParser::RuleModuleDeclaration;
}

void TzdLangParser::ModuleDeclarationContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterModuleDeclaration(this);
}

void TzdLangParser::ModuleDeclarationContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitModuleDeclaration(this);
}


std::any TzdLangParser::ModuleDeclarationContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitModuleDeclaration(this);
  else
    return visitor->visitChildren(this);
}

TzdLangParser::ModuleDeclarationContext* TzdLangParser::moduleDeclaration() {
  ModuleDeclarationContext *_localctx = _tracker.createInstance<ModuleDeclarationContext>(_ctx, getState());
  enterRule(_localctx, 44, TzdLangParser::RuleModuleDeclaration);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(456);

    if (!(_input->LT(1)->getText() == "module")) throw FailedPredicateException(this, "_input->LT(1)->getText() == \"module\"");
    setState(457);
    match(TzdLangParser::IDENTIFIER);
    setState(458);
    qualifiedName();
    setState(459);
    block();
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- ImportStatementContext ------------------------------------------------------------------

TzdLangParser::ImportStatementContext::ImportStatementContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* TzdLangParser::ImportStatementContext::KW_IMPORT() {
  return getToken(TzdLangParser::KW_IMPORT, 0);
}

tree::TerminalNode* TzdLangParser::ImportStatementContext::STRING() {
  return getToken(TzdLangParser::STRING, 0);
}

std::vector<tree::TerminalNode *> TzdLangParser::ImportStatementContext::IDENTIFIER() {
  return getTokens(TzdLangParser::IDENTIFIER);
}

tree::TerminalNode* TzdLangParser::ImportStatementContext::IDENTIFIER(size_t i) {
  return getToken(TzdLangParser::IDENTIFIER, i);
}

TzdLangParser::QualifiedNameContext* TzdLangParser::ImportStatementContext::qualifiedName() {
  return getRuleContext<TzdLangParser::QualifiedNameContext>(0);
}


size_t TzdLangParser::ImportStatementContext::getRuleIndex() const {
  return TzdLangParser::RuleImportStatement;
}

void TzdLangParser::ImportStatementContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterImportStatement(this);
}

void TzdLangParser::ImportStatementContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitImportStatement(this);
}


std::any TzdLangParser::ImportStatementContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitImportStatement(this);
  else
    return visitor->visitChildren(this);
}

TzdLangParser::ImportStatementContext* TzdLangParser::importStatement() {
  ImportStatementContext *_localctx = _tracker.createInstance<ImportStatementContext>(_ctx, getState());
  enterRule(_localctx, 46, TzdLangParser::RuleImportStatement);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(461);
    match(TzdLangParser::KW_IMPORT);
    setState(462);
    match(TzdLangParser::STRING);
    setState(465);
    _errHandler->sync(this);

    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 54, _ctx)) {
    case 1: {
      setState(463);
      match(TzdLangParser::IDENTIFIER);
      setState(464);
      qualifiedName();
      break;
    }

    default:
      break;
    }
    setState(469);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == TzdLangParser::IDENTIFIER) {
      setState(467);
      match(TzdLangParser::IDENTIFIER);
      setState(468);
      match(TzdLangParser::IDENTIFIER);
    }
    setState(471);
    match(TzdLangParser::T__4);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- ParamListContext ------------------------------------------------------------------

TzdLangParser::ParamListContext::ParamListContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<TzdLangParser::ParamContext *> TzdLangParser::ParamListContext::param() {
  return getRuleContexts<TzdLangParser::ParamContext>();
}

TzdLangParser::ParamContext* TzdLangParser::ParamListContext::param(size_t i) {
  return getRuleContext<TzdLangParser::ParamContext>(i);
}


size_t TzdLangParser::ParamListContext::getRuleIndex() const {
  return TzdLangParser::RuleParamList;
}

void TzdLangParser::ParamListContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterParamList(this);
}

void TzdLangParser::ParamListContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitParamList(this);
}


std::any TzdLangParser::ParamListContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitParamList(this);
  else
    return visitor->visitChildren(this);
}

TzdLangParser::ParamListContext* TzdLangParser::paramList() {
  ParamListContext *_localctx = _tracker.createInstance<ParamListContext>(_ctx, getState());
  enterRule(_localctx, 48, TzdLangParser::RuleParamList);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(473);
    param();
    setState(478);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == TzdLangParser::T__2) {
      setState(474);
      match(TzdLangParser::T__2);
      setState(475);
      param();
      setState(480);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- ParamContext ------------------------------------------------------------------

TzdLangParser::ParamContext::ParamContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

TzdLangParser::TypeTypeContext* TzdLangParser::ParamContext::typeType() {
  return getRuleContext<TzdLangParser::TypeTypeContext>(0);
}

tree::TerminalNode* TzdLangParser::ParamContext::ELLIPSIS() {
  return getToken(TzdLangParser::ELLIPSIS, 0);
}

tree::TerminalNode* TzdLangParser::ParamContext::IDENTIFIER() {
  return getToken(TzdLangParser::IDENTIFIER, 0);
}

tree::TerminalNode* TzdLangParser::ParamContext::T_INT() {
  return getToken(TzdLangParser::T_INT, 0);
}

tree::TerminalNode* TzdLangParser::ParamContext::T_STRING() {
  return getToken(TzdLangParser::T_STRING, 0);
}

tree::TerminalNode* TzdLangParser::ParamContext::T_FLOAT() {
  return getToken(TzdLangParser::T_FLOAT, 0);
}

tree::TerminalNode* TzdLangParser::ParamContext::T_BOOL() {
  return getToken(TzdLangParser::T_BOOL, 0);
}

tree::TerminalNode* TzdLangParser::ParamContext::T_VOID() {
  return getToken(TzdLangParser::T_VOID, 0);
}

tree::TerminalNode* TzdLangParser::ParamContext::T_PTR() {
  return getToken(TzdLangParser::T_PTR, 0);
}

tree::TerminalNode* TzdLangParser::ParamContext::T_FUNCTION() {
  return getToken(TzdLangParser::T_FUNCTION, 0);
}

tree::TerminalNode* TzdLangParser::ParamContext::KW_RET() {
  return getToken(TzdLangParser::KW_RET, 0);
}


size_t TzdLangParser::ParamContext::getRuleIndex() const {
  return TzdLangParser::RuleParam;
}

void TzdLangParser::ParamContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterParam(this);
}

void TzdLangParser::ParamContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitParam(this);
}


std::any TzdLangParser::ParamContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitParam(this);
  else
    return visitor->visitChildren(this);
}

TzdLangParser::ParamContext* TzdLangParser::param() {
  ParamContext *_localctx = _tracker.createInstance<ParamContext>(_ctx, getState());
  enterRule(_localctx, 50, TzdLangParser::RuleParam);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    setState(495);
    _errHandler->sync(this);
    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 58, _ctx)) {
    case 1: {
      enterOuterAlt(_localctx, 1);
      setState(481);
      typeType(0);
      setState(482);
      match(TzdLangParser::ELLIPSIS);
      setState(483);
      match(TzdLangParser::IDENTIFIER);
      break;
    }

    case 2: {
      enterOuterAlt(_localctx, 2);
      setState(485);
      match(TzdLangParser::ELLIPSIS);
      setState(486);
      match(TzdLangParser::IDENTIFIER);
      break;
    }

    case 3: {
      enterOuterAlt(_localctx, 3);
      setState(487);
      typeType(0);
      setState(488);
      match(TzdLangParser::IDENTIFIER);
      break;
    }

    case 4: {
      enterOuterAlt(_localctx, 4);
      setState(490);
      _la = _input->LA(1);
      if (!((((_la & ~ 0x3fULL) == 0) &&
        ((1ULL << _la) & 71494648379473920) != 0) || _la == TzdLangParser::IDENTIFIER)) {
      _errHandler->recoverInline(this);
      }
      else {
        _errHandler->reportMatch(this);
        consume();
      }
      setState(493);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if (_la == TzdLangParser::T__5) {
        setState(491);
        match(TzdLangParser::T__5);
        setState(492);
        typeType(0);
      }
      break;
    }

    default:
      break;
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- BlockContext ------------------------------------------------------------------

TzdLangParser::BlockContext::BlockContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<TzdLangParser::StatementContext *> TzdLangParser::BlockContext::statement() {
  return getRuleContexts<TzdLangParser::StatementContext>();
}

TzdLangParser::StatementContext* TzdLangParser::BlockContext::statement(size_t i) {
  return getRuleContext<TzdLangParser::StatementContext>(i);
}


size_t TzdLangParser::BlockContext::getRuleIndex() const {
  return TzdLangParser::RuleBlock;
}

void TzdLangParser::BlockContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterBlock(this);
}

void TzdLangParser::BlockContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitBlock(this);
}


std::any TzdLangParser::BlockContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitBlock(this);
  else
    return visitor->visitChildren(this);
}

TzdLangParser::BlockContext* TzdLangParser::block() {
  BlockContext *_localctx = _tracker.createInstance<BlockContext>(_ctx, getState());
  enterRule(_localctx, 52, TzdLangParser::RuleBlock);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    size_t alt;
    enterOuterAlt(_localctx, 1);
    setState(497);
    match(TzdLangParser::T__6);
    setState(501);
    _errHandler->sync(this);
    alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 59, _ctx);
    while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER) {
      if (alt == 1) {
        setState(498);
        statement(); 
      }
      setState(503);
      _errHandler->sync(this);
      alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 59, _ctx);
    }
    setState(504);
    match(TzdLangParser::T__7);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- ExpressionContext ------------------------------------------------------------------

TzdLangParser::ExpressionContext::ExpressionContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}


size_t TzdLangParser::ExpressionContext::getRuleIndex() const {
  return TzdLangParser::RuleExpression;
}

void TzdLangParser::ExpressionContext::copyFrom(ExpressionContext *ctx) {
  ParserRuleContext::copyFrom(ctx);
}

//----------------- TypeCheckExprContext ------------------------------------------------------------------

TzdLangParser::ExpressionContext* TzdLangParser::TypeCheckExprContext::expression() {
  return getRuleContext<TzdLangParser::ExpressionContext>(0);
}

tree::TerminalNode* TzdLangParser::TypeCheckExprContext::KW_IN() {
  return getToken(TzdLangParser::KW_IN, 0);
}

TzdLangParser::QualifiedNameContext* TzdLangParser::TypeCheckExprContext::qualifiedName() {
  return getRuleContext<TzdLangParser::QualifiedNameContext>(0);
}

TzdLangParser::TypeTypeContext* TzdLangParser::TypeCheckExprContext::typeType() {
  return getRuleContext<TzdLangParser::TypeTypeContext>(0);
}

TzdLangParser::TypeCheckExprContext::TypeCheckExprContext(ExpressionContext *ctx) { copyFrom(ctx); }

void TzdLangParser::TypeCheckExprContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterTypeCheckExpr(this);
}
void TzdLangParser::TypeCheckExprContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitTypeCheckExpr(this);
}

std::any TzdLangParser::TypeCheckExprContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitTypeCheckExpr(this);
  else
    return visitor->visitChildren(this);
}
//----------------- BitAndExprContext ------------------------------------------------------------------

std::vector<TzdLangParser::ExpressionContext *> TzdLangParser::BitAndExprContext::expression() {
  return getRuleContexts<TzdLangParser::ExpressionContext>();
}

TzdLangParser::ExpressionContext* TzdLangParser::BitAndExprContext::expression(size_t i) {
  return getRuleContext<TzdLangParser::ExpressionContext>(i);
}

tree::TerminalNode* TzdLangParser::BitAndExprContext::BIT_AND() {
  return getToken(TzdLangParser::BIT_AND, 0);
}

TzdLangParser::BitAndExprContext::BitAndExprContext(ExpressionContext *ctx) { copyFrom(ctx); }

void TzdLangParser::BitAndExprContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterBitAndExpr(this);
}
void TzdLangParser::BitAndExprContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitBitAndExpr(this);
}

std::any TzdLangParser::BitAndExprContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitBitAndExpr(this);
  else
    return visitor->visitChildren(this);
}
//----------------- RelationalExprContext ------------------------------------------------------------------

std::vector<TzdLangParser::ExpressionContext *> TzdLangParser::RelationalExprContext::expression() {
  return getRuleContexts<TzdLangParser::ExpressionContext>();
}

TzdLangParser::ExpressionContext* TzdLangParser::RelationalExprContext::expression(size_t i) {
  return getRuleContext<TzdLangParser::ExpressionContext>(i);
}

tree::TerminalNode* TzdLangParser::RelationalExprContext::GT() {
  return getToken(TzdLangParser::GT, 0);
}

tree::TerminalNode* TzdLangParser::RelationalExprContext::LT() {
  return getToken(TzdLangParser::LT, 0);
}

tree::TerminalNode* TzdLangParser::RelationalExprContext::GE() {
  return getToken(TzdLangParser::GE, 0);
}

tree::TerminalNode* TzdLangParser::RelationalExprContext::LE() {
  return getToken(TzdLangParser::LE, 0);
}

TzdLangParser::RelationalExprContext::RelationalExprContext(ExpressionContext *ctx) { copyFrom(ctx); }

void TzdLangParser::RelationalExprContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterRelationalExpr(this);
}
void TzdLangParser::RelationalExprContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitRelationalExpr(this);
}

std::any TzdLangParser::RelationalExprContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitRelationalExpr(this);
  else
    return visitor->visitChildren(this);
}
//----------------- AssignmentExprContext ------------------------------------------------------------------

std::vector<TzdLangParser::ExpressionContext *> TzdLangParser::AssignmentExprContext::expression() {
  return getRuleContexts<TzdLangParser::ExpressionContext>();
}

TzdLangParser::ExpressionContext* TzdLangParser::AssignmentExprContext::expression(size_t i) {
  return getRuleContext<TzdLangParser::ExpressionContext>(i);
}

tree::TerminalNode* TzdLangParser::AssignmentExprContext::ASSIGN() {
  return getToken(TzdLangParser::ASSIGN, 0);
}

tree::TerminalNode* TzdLangParser::AssignmentExprContext::PLUS_ASSIGN() {
  return getToken(TzdLangParser::PLUS_ASSIGN, 0);
}

tree::TerminalNode* TzdLangParser::AssignmentExprContext::MIN_ASSIGN() {
  return getToken(TzdLangParser::MIN_ASSIGN, 0);
}

tree::TerminalNode* TzdLangParser::AssignmentExprContext::MUL_ASSIGN() {
  return getToken(TzdLangParser::MUL_ASSIGN, 0);
}

tree::TerminalNode* TzdLangParser::AssignmentExprContext::DIV_ASSIGN() {
  return getToken(TzdLangParser::DIV_ASSIGN, 0);
}

tree::TerminalNode* TzdLangParser::AssignmentExprContext::MOD_ASSIGN() {
  return getToken(TzdLangParser::MOD_ASSIGN, 0);
}

tree::TerminalNode* TzdLangParser::AssignmentExprContext::AND_ASSIGN() {
  return getToken(TzdLangParser::AND_ASSIGN, 0);
}

tree::TerminalNode* TzdLangParser::AssignmentExprContext::OR_ASSIGN() {
  return getToken(TzdLangParser::OR_ASSIGN, 0);
}

tree::TerminalNode* TzdLangParser::AssignmentExprContext::XOR_ASSIGN() {
  return getToken(TzdLangParser::XOR_ASSIGN, 0);
}

tree::TerminalNode* TzdLangParser::AssignmentExprContext::SHL_ASSIGN() {
  return getToken(TzdLangParser::SHL_ASSIGN, 0);
}

tree::TerminalNode* TzdLangParser::AssignmentExprContext::SHR_ASSIGN() {
  return getToken(TzdLangParser::SHR_ASSIGN, 0);
}

tree::TerminalNode* TzdLangParser::AssignmentExprContext::USHR_ASSIGN() {
  return getToken(TzdLangParser::USHR_ASSIGN, 0);
}

TzdLangParser::AssignmentExprContext::AssignmentExprContext(ExpressionContext *ctx) { copyFrom(ctx); }

void TzdLangParser::AssignmentExprContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterAssignmentExpr(this);
}
void TzdLangParser::AssignmentExprContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitAssignmentExpr(this);
}

std::any TzdLangParser::AssignmentExprContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitAssignmentExpr(this);
  else
    return visitor->visitChildren(this);
}
//----------------- AtomExprContext ------------------------------------------------------------------

TzdLangParser::AtomContext* TzdLangParser::AtomExprContext::atom() {
  return getRuleContext<TzdLangParser::AtomContext>(0);
}

TzdLangParser::AtomExprContext::AtomExprContext(ExpressionContext *ctx) { copyFrom(ctx); }

void TzdLangParser::AtomExprContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterAtomExpr(this);
}
void TzdLangParser::AtomExprContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitAtomExpr(this);
}

std::any TzdLangParser::AtomExprContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitAtomExpr(this);
  else
    return visitor->visitChildren(this);
}
//----------------- BitOrExprContext ------------------------------------------------------------------

std::vector<TzdLangParser::ExpressionContext *> TzdLangParser::BitOrExprContext::expression() {
  return getRuleContexts<TzdLangParser::ExpressionContext>();
}

TzdLangParser::ExpressionContext* TzdLangParser::BitOrExprContext::expression(size_t i) {
  return getRuleContext<TzdLangParser::ExpressionContext>(i);
}

tree::TerminalNode* TzdLangParser::BitOrExprContext::BIT_OR() {
  return getToken(TzdLangParser::BIT_OR, 0);
}

TzdLangParser::BitOrExprContext::BitOrExprContext(ExpressionContext *ctx) { copyFrom(ctx); }

void TzdLangParser::BitOrExprContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterBitOrExpr(this);
}
void TzdLangParser::BitOrExprContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitBitOrExpr(this);
}

std::any TzdLangParser::BitOrExprContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitBitOrExpr(this);
  else
    return visitor->visitChildren(this);
}
//----------------- UnaryExprContext ------------------------------------------------------------------

TzdLangParser::ExpressionContext* TzdLangParser::UnaryExprContext::expression() {
  return getRuleContext<TzdLangParser::ExpressionContext>(0);
}

tree::TerminalNode* TzdLangParser::UnaryExprContext::PLUS() {
  return getToken(TzdLangParser::PLUS, 0);
}

tree::TerminalNode* TzdLangParser::UnaryExprContext::MINUS() {
  return getToken(TzdLangParser::MINUS, 0);
}

tree::TerminalNode* TzdLangParser::UnaryExprContext::NOT() {
  return getToken(TzdLangParser::NOT, 0);
}

tree::TerminalNode* TzdLangParser::UnaryExprContext::BIT_NOT() {
  return getToken(TzdLangParser::BIT_NOT, 0);
}

tree::TerminalNode* TzdLangParser::UnaryExprContext::GXXX() {
  return getToken(TzdLangParser::GXXX, 0);
}

TzdLangParser::UnaryExprContext::UnaryExprContext(ExpressionContext *ctx) { copyFrom(ctx); }

void TzdLangParser::UnaryExprContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterUnaryExpr(this);
}
void TzdLangParser::UnaryExprContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitUnaryExpr(this);
}

std::any TzdLangParser::UnaryExprContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitUnaryExpr(this);
  else
    return visitor->visitChildren(this);
}
//----------------- LogicalAndExprContext ------------------------------------------------------------------

std::vector<TzdLangParser::ExpressionContext *> TzdLangParser::LogicalAndExprContext::expression() {
  return getRuleContexts<TzdLangParser::ExpressionContext>();
}

TzdLangParser::ExpressionContext* TzdLangParser::LogicalAndExprContext::expression(size_t i) {
  return getRuleContext<TzdLangParser::ExpressionContext>(i);
}

tree::TerminalNode* TzdLangParser::LogicalAndExprContext::AND() {
  return getToken(TzdLangParser::AND, 0);
}

TzdLangParser::LogicalAndExprContext::LogicalAndExprContext(ExpressionContext *ctx) { copyFrom(ctx); }

void TzdLangParser::LogicalAndExprContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterLogicalAndExpr(this);
}
void TzdLangParser::LogicalAndExprContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitLogicalAndExpr(this);
}

std::any TzdLangParser::LogicalAndExprContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitLogicalAndExpr(this);
  else
    return visitor->visitChildren(this);
}
//----------------- IndexExprContext ------------------------------------------------------------------

std::vector<TzdLangParser::ExpressionContext *> TzdLangParser::IndexExprContext::expression() {
  return getRuleContexts<TzdLangParser::ExpressionContext>();
}

TzdLangParser::ExpressionContext* TzdLangParser::IndexExprContext::expression(size_t i) {
  return getRuleContext<TzdLangParser::ExpressionContext>(i);
}

TzdLangParser::IndexExprContext::IndexExprContext(ExpressionContext *ctx) { copyFrom(ctx); }

void TzdLangParser::IndexExprContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterIndexExpr(this);
}
void TzdLangParser::IndexExprContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitIndexExpr(this);
}

std::any TzdLangParser::IndexExprContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitIndexExpr(this);
  else
    return visitor->visitChildren(this);
}
//----------------- PrefixExprContext ------------------------------------------------------------------

TzdLangParser::ExpressionContext* TzdLangParser::PrefixExprContext::expression() {
  return getRuleContext<TzdLangParser::ExpressionContext>(0);
}

tree::TerminalNode* TzdLangParser::PrefixExprContext::INC() {
  return getToken(TzdLangParser::INC, 0);
}

tree::TerminalNode* TzdLangParser::PrefixExprContext::DEC() {
  return getToken(TzdLangParser::DEC, 0);
}

TzdLangParser::PrefixExprContext::PrefixExprContext(ExpressionContext *ctx) { copyFrom(ctx); }

void TzdLangParser::PrefixExprContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterPrefixExpr(this);
}
void TzdLangParser::PrefixExprContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitPrefixExpr(this);
}

std::any TzdLangParser::PrefixExprContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitPrefixExpr(this);
  else
    return visitor->visitChildren(this);
}
//----------------- PostfixExprContext ------------------------------------------------------------------

TzdLangParser::ExpressionContext* TzdLangParser::PostfixExprContext::expression() {
  return getRuleContext<TzdLangParser::ExpressionContext>(0);
}

tree::TerminalNode* TzdLangParser::PostfixExprContext::INC() {
  return getToken(TzdLangParser::INC, 0);
}

tree::TerminalNode* TzdLangParser::PostfixExprContext::DEC() {
  return getToken(TzdLangParser::DEC, 0);
}

TzdLangParser::PostfixExprContext::PostfixExprContext(ExpressionContext *ctx) { copyFrom(ctx); }

void TzdLangParser::PostfixExprContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterPostfixExpr(this);
}
void TzdLangParser::PostfixExprContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitPostfixExpr(this);
}

std::any TzdLangParser::PostfixExprContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitPostfixExpr(this);
  else
    return visitor->visitChildren(this);
}
//----------------- PowerExprContext ------------------------------------------------------------------

std::vector<TzdLangParser::ExpressionContext *> TzdLangParser::PowerExprContext::expression() {
  return getRuleContexts<TzdLangParser::ExpressionContext>();
}

TzdLangParser::ExpressionContext* TzdLangParser::PowerExprContext::expression(size_t i) {
  return getRuleContext<TzdLangParser::ExpressionContext>(i);
}

tree::TerminalNode* TzdLangParser::PowerExprContext::POW() {
  return getToken(TzdLangParser::POW, 0);
}

TzdLangParser::PowerExprContext::PowerExprContext(ExpressionContext *ctx) { copyFrom(ctx); }

void TzdLangParser::PowerExprContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterPowerExpr(this);
}
void TzdLangParser::PowerExprContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitPowerExpr(this);
}

std::any TzdLangParser::PowerExprContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitPowerExpr(this);
  else
    return visitor->visitChildren(this);
}
//----------------- MultiplicativeExprContext ------------------------------------------------------------------

std::vector<TzdLangParser::ExpressionContext *> TzdLangParser::MultiplicativeExprContext::expression() {
  return getRuleContexts<TzdLangParser::ExpressionContext>();
}

TzdLangParser::ExpressionContext* TzdLangParser::MultiplicativeExprContext::expression(size_t i) {
  return getRuleContext<TzdLangParser::ExpressionContext>(i);
}

tree::TerminalNode* TzdLangParser::MultiplicativeExprContext::MUL() {
  return getToken(TzdLangParser::MUL, 0);
}

tree::TerminalNode* TzdLangParser::MultiplicativeExprContext::DIV() {
  return getToken(TzdLangParser::DIV, 0);
}

tree::TerminalNode* TzdLangParser::MultiplicativeExprContext::MOD() {
  return getToken(TzdLangParser::MOD, 0);
}

TzdLangParser::MultiplicativeExprContext::MultiplicativeExprContext(ExpressionContext *ctx) { copyFrom(ctx); }

void TzdLangParser::MultiplicativeExprContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterMultiplicativeExpr(this);
}
void TzdLangParser::MultiplicativeExprContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitMultiplicativeExpr(this);
}

std::any TzdLangParser::MultiplicativeExprContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitMultiplicativeExpr(this);
  else
    return visitor->visitChildren(this);
}
//----------------- LogicalOrExprContext ------------------------------------------------------------------

std::vector<TzdLangParser::ExpressionContext *> TzdLangParser::LogicalOrExprContext::expression() {
  return getRuleContexts<TzdLangParser::ExpressionContext>();
}

TzdLangParser::ExpressionContext* TzdLangParser::LogicalOrExprContext::expression(size_t i) {
  return getRuleContext<TzdLangParser::ExpressionContext>(i);
}

tree::TerminalNode* TzdLangParser::LogicalOrExprContext::OR() {
  return getToken(TzdLangParser::OR, 0);
}

TzdLangParser::LogicalOrExprContext::LogicalOrExprContext(ExpressionContext *ctx) { copyFrom(ctx); }

void TzdLangParser::LogicalOrExprContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterLogicalOrExpr(this);
}
void TzdLangParser::LogicalOrExprContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitLogicalOrExpr(this);
}

std::any TzdLangParser::LogicalOrExprContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitLogicalOrExpr(this);
  else
    return visitor->visitChildren(this);
}
//----------------- EqualityExprContext ------------------------------------------------------------------

std::vector<TzdLangParser::ExpressionContext *> TzdLangParser::EqualityExprContext::expression() {
  return getRuleContexts<TzdLangParser::ExpressionContext>();
}

TzdLangParser::ExpressionContext* TzdLangParser::EqualityExprContext::expression(size_t i) {
  return getRuleContext<TzdLangParser::ExpressionContext>(i);
}

tree::TerminalNode* TzdLangParser::EqualityExprContext::EEQ() {
  return getToken(TzdLangParser::EEQ, 0);
}

tree::TerminalNode* TzdLangParser::EqualityExprContext::NEQ() {
  return getToken(TzdLangParser::NEQ, 0);
}

TzdLangParser::EqualityExprContext::EqualityExprContext(ExpressionContext *ctx) { copyFrom(ctx); }

void TzdLangParser::EqualityExprContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterEqualityExpr(this);
}
void TzdLangParser::EqualityExprContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitEqualityExpr(this);
}

std::any TzdLangParser::EqualityExprContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitEqualityExpr(this);
  else
    return visitor->visitChildren(this);
}
//----------------- AdditiveExprContext ------------------------------------------------------------------

std::vector<TzdLangParser::ExpressionContext *> TzdLangParser::AdditiveExprContext::expression() {
  return getRuleContexts<TzdLangParser::ExpressionContext>();
}

TzdLangParser::ExpressionContext* TzdLangParser::AdditiveExprContext::expression(size_t i) {
  return getRuleContext<TzdLangParser::ExpressionContext>(i);
}

tree::TerminalNode* TzdLangParser::AdditiveExprContext::PLUS() {
  return getToken(TzdLangParser::PLUS, 0);
}

tree::TerminalNode* TzdLangParser::AdditiveExprContext::MINUS() {
  return getToken(TzdLangParser::MINUS, 0);
}

TzdLangParser::AdditiveExprContext::AdditiveExprContext(ExpressionContext *ctx) { copyFrom(ctx); }

void TzdLangParser::AdditiveExprContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterAdditiveExpr(this);
}
void TzdLangParser::AdditiveExprContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitAdditiveExpr(this);
}

std::any TzdLangParser::AdditiveExprContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitAdditiveExpr(this);
  else
    return visitor->visitChildren(this);
}
//----------------- CastExprContext ------------------------------------------------------------------

TzdLangParser::TypeTypeContext* TzdLangParser::CastExprContext::typeType() {
  return getRuleContext<TzdLangParser::TypeTypeContext>(0);
}

TzdLangParser::ExpressionContext* TzdLangParser::CastExprContext::expression() {
  return getRuleContext<TzdLangParser::ExpressionContext>(0);
}

TzdLangParser::CastExprContext::CastExprContext(ExpressionContext *ctx) { copyFrom(ctx); }

void TzdLangParser::CastExprContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterCastExpr(this);
}
void TzdLangParser::CastExprContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitCastExpr(this);
}

std::any TzdLangParser::CastExprContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitCastExpr(this);
  else
    return visitor->visitChildren(this);
}
//----------------- ShiftExprContext ------------------------------------------------------------------

std::vector<TzdLangParser::ExpressionContext *> TzdLangParser::ShiftExprContext::expression() {
  return getRuleContexts<TzdLangParser::ExpressionContext>();
}

TzdLangParser::ExpressionContext* TzdLangParser::ShiftExprContext::expression(size_t i) {
  return getRuleContext<TzdLangParser::ExpressionContext>(i);
}

tree::TerminalNode* TzdLangParser::ShiftExprContext::SHL() {
  return getToken(TzdLangParser::SHL, 0);
}

tree::TerminalNode* TzdLangParser::ShiftExprContext::SHR() {
  return getToken(TzdLangParser::SHR, 0);
}

tree::TerminalNode* TzdLangParser::ShiftExprContext::USHR() {
  return getToken(TzdLangParser::USHR, 0);
}

TzdLangParser::ShiftExprContext::ShiftExprContext(ExpressionContext *ctx) { copyFrom(ctx); }

void TzdLangParser::ShiftExprContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterShiftExpr(this);
}
void TzdLangParser::ShiftExprContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitShiftExpr(this);
}

std::any TzdLangParser::ShiftExprContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitShiftExpr(this);
  else
    return visitor->visitChildren(this);
}
//----------------- BitXorExprContext ------------------------------------------------------------------

std::vector<TzdLangParser::ExpressionContext *> TzdLangParser::BitXorExprContext::expression() {
  return getRuleContexts<TzdLangParser::ExpressionContext>();
}

TzdLangParser::ExpressionContext* TzdLangParser::BitXorExprContext::expression(size_t i) {
  return getRuleContext<TzdLangParser::ExpressionContext>(i);
}

tree::TerminalNode* TzdLangParser::BitXorExprContext::BIT_XOR() {
  return getToken(TzdLangParser::BIT_XOR, 0);
}

TzdLangParser::BitXorExprContext::BitXorExprContext(ExpressionContext *ctx) { copyFrom(ctx); }

void TzdLangParser::BitXorExprContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterBitXorExpr(this);
}
void TzdLangParser::BitXorExprContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitBitXorExpr(this);
}

std::any TzdLangParser::BitXorExprContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitBitXorExpr(this);
  else
    return visitor->visitChildren(this);
}

TzdLangParser::ExpressionContext* TzdLangParser::expression() {
   return expression(0);
}

TzdLangParser::ExpressionContext* TzdLangParser::expression(int precedence) {
  ParserRuleContext *parentContext = _ctx;
  size_t parentState = getState();
  TzdLangParser::ExpressionContext *_localctx = _tracker.createInstance<ExpressionContext>(_ctx, parentState);
  TzdLangParser::ExpressionContext *previousContext = _localctx;
  (void)previousContext; // Silence compiler, in case the context is not used by generated code.
  size_t startState = 54;
  enterRecursionRule(_localctx, 54, TzdLangParser::RuleExpression, precedence);

    size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    unrollRecursionContexts(parentContext);
  });
  try {
    size_t alt;
    enterOuterAlt(_localctx, 1);
    setState(517);
    _errHandler->sync(this);
    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 60, _ctx)) {
    case 1: {
      _localctx = _tracker.createInstance<CastExprContext>(_localctx);
      _ctx = _localctx;
      previousContext = _localctx;

      setState(507);
      match(TzdLangParser::T__1);
      setState(508);
      typeType(0);
      setState(509);
      match(TzdLangParser::T__3);
      setState(510);
      expression(19);
      break;
    }

    case 2: {
      _localctx = _tracker.createInstance<PrefixExprContext>(_localctx);
      _ctx = _localctx;
      previousContext = _localctx;
      setState(512);
      _la = _input->LA(1);
      if (!(_la == TzdLangParser::INC

      || _la == TzdLangParser::DEC)) {
      _errHandler->recoverInline(this);
      }
      else {
        _errHandler->reportMatch(this);
        consume();
      }
      setState(513);
      expression(15);
      break;
    }

    case 3: {
      _localctx = _tracker.createInstance<UnaryExprContext>(_localctx);
      _ctx = _localctx;
      previousContext = _localctx;
      setState(514);
      _la = _input->LA(1);
      if (!(((((_la - 58) & ~ 0x3fULL) == 0) &&
        ((1ULL << (_la - 58)) & 9403629569) != 0))) {
      _errHandler->recoverInline(this);
      }
      else {
        _errHandler->reportMatch(this);
        consume();
      }
      setState(515);
      expression(14);
      break;
    }

    case 4: {
      _localctx = _tracker.createInstance<AtomExprContext>(_localctx);
      _ctx = _localctx;
      previousContext = _localctx;
      setState(516);
      atom(0);
      break;
    }

    default:
      break;
    }
    _ctx->stop = _input->LT(-1);
    setState(570);
    _errHandler->sync(this);
    alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 63, _ctx);
    while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER) {
      if (alt == 1) {
        if (!_parseListeners.empty())
          triggerExitRuleEvent();
        previousContext = _localctx;
        setState(568);
        _errHandler->sync(this);
        switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 62, _ctx)) {
        case 1: {
          auto newContext = _tracker.createInstance<PowerExprContext>(_tracker.createInstance<ExpressionContext>(parentContext, parentState));
          _localctx = newContext;
          pushNewRecursionContext(newContext, startState, RuleExpression);
          setState(519);

          if (!(precpred(_ctx, 16))) throw FailedPredicateException(this, "precpred(_ctx, 16)");
          setState(520);
          match(TzdLangParser::POW);
          setState(521);
          expression(16);
          break;
        }

        case 2: {
          auto newContext = _tracker.createInstance<MultiplicativeExprContext>(_tracker.createInstance<ExpressionContext>(parentContext, parentState));
          _localctx = newContext;
          pushNewRecursionContext(newContext, startState, RuleExpression);
          setState(522);

          if (!(precpred(_ctx, 12))) throw FailedPredicateException(this, "precpred(_ctx, 12)");
          setState(523);
          _la = _input->LA(1);
          if (!(((((_la - 88) & ~ 0x3fULL) == 0) &&
            ((1ULL << (_la - 88)) & 7) != 0))) {
          _errHandler->recoverInline(this);
          }
          else {
            _errHandler->reportMatch(this);
            consume();
          }
          setState(524);
          expression(13);
          break;
        }

        case 3: {
          auto newContext = _tracker.createInstance<AdditiveExprContext>(_tracker.createInstance<ExpressionContext>(parentContext, parentState));
          _localctx = newContext;
          pushNewRecursionContext(newContext, startState, RuleExpression);
          setState(525);

          if (!(precpred(_ctx, 11))) throw FailedPredicateException(this, "precpred(_ctx, 11)");
          setState(526);
          _la = _input->LA(1);
          if (!(_la == TzdLangParser::PLUS

          || _la == TzdLangParser::MINUS)) {
          _errHandler->recoverInline(this);
          }
          else {
            _errHandler->reportMatch(this);
            consume();
          }
          setState(527);
          expression(12);
          break;
        }

        case 4: {
          auto newContext = _tracker.createInstance<ShiftExprContext>(_tracker.createInstance<ExpressionContext>(parentContext, parentState));
          _localctx = newContext;
          pushNewRecursionContext(newContext, startState, RuleExpression);
          setState(528);

          if (!(precpred(_ctx, 10))) throw FailedPredicateException(this, "precpred(_ctx, 10)");
          setState(529);
          _la = _input->LA(1);
          if (!(((((_la - 63) & ~ 0x3fULL) == 0) &&
            ((1ULL << (_la - 63)) & 7) != 0))) {
          _errHandler->recoverInline(this);
          }
          else {
            _errHandler->reportMatch(this);
            consume();
          }
          setState(530);
          expression(11);
          break;
        }

        case 5: {
          auto newContext = _tracker.createInstance<RelationalExprContext>(_tracker.createInstance<ExpressionContext>(parentContext, parentState));
          _localctx = newContext;
          pushNewRecursionContext(newContext, startState, RuleExpression);
          setState(531);

          if (!(precpred(_ctx, 9))) throw FailedPredicateException(this, "precpred(_ctx, 9)");
          setState(532);
          _la = _input->LA(1);
          if (!(((((_la - 76) & ~ 0x3fULL) == 0) &&
            ((1ULL << (_la - 76)) & 196611) != 0))) {
          _errHandler->recoverInline(this);
          }
          else {
            _errHandler->reportMatch(this);
            consume();
          }
          setState(533);
          expression(10);
          break;
        }

        case 6: {
          auto newContext = _tracker.createInstance<EqualityExprContext>(_tracker.createInstance<ExpressionContext>(parentContext, parentState));
          _localctx = newContext;
          pushNewRecursionContext(newContext, startState, RuleExpression);
          setState(534);

          if (!(precpred(_ctx, 8))) throw FailedPredicateException(this, "precpred(_ctx, 8)");
          setState(535);
          _la = _input->LA(1);
          if (!(_la == TzdLangParser::EEQ

          || _la == TzdLangParser::NEQ)) {
          _errHandler->recoverInline(this);
          }
          else {
            _errHandler->reportMatch(this);
            consume();
          }
          setState(536);
          expression(9);
          break;
        }

        case 7: {
          auto newContext = _tracker.createInstance<BitAndExprContext>(_tracker.createInstance<ExpressionContext>(parentContext, parentState));
          _localctx = newContext;
          pushNewRecursionContext(newContext, startState, RuleExpression);
          setState(537);

          if (!(precpred(_ctx, 7))) throw FailedPredicateException(this, "precpred(_ctx, 7)");
          setState(538);
          match(TzdLangParser::BIT_AND);
          setState(539);
          expression(8);
          break;
        }

        case 8: {
          auto newContext = _tracker.createInstance<BitXorExprContext>(_tracker.createInstance<ExpressionContext>(parentContext, parentState));
          _localctx = newContext;
          pushNewRecursionContext(newContext, startState, RuleExpression);
          setState(540);

          if (!(precpred(_ctx, 6))) throw FailedPredicateException(this, "precpred(_ctx, 6)");
          setState(541);
          match(TzdLangParser::BIT_XOR);
          setState(542);
          expression(7);
          break;
        }

        case 9: {
          auto newContext = _tracker.createInstance<BitOrExprContext>(_tracker.createInstance<ExpressionContext>(parentContext, parentState));
          _localctx = newContext;
          pushNewRecursionContext(newContext, startState, RuleExpression);
          setState(543);

          if (!(precpred(_ctx, 5))) throw FailedPredicateException(this, "precpred(_ctx, 5)");
          setState(544);
          match(TzdLangParser::BIT_OR);
          setState(545);
          expression(6);
          break;
        }

        case 10: {
          auto newContext = _tracker.createInstance<LogicalAndExprContext>(_tracker.createInstance<ExpressionContext>(parentContext, parentState));
          _localctx = newContext;
          pushNewRecursionContext(newContext, startState, RuleExpression);
          setState(546);

          if (!(precpred(_ctx, 4))) throw FailedPredicateException(this, "precpred(_ctx, 4)");
          setState(547);
          match(TzdLangParser::AND);
          setState(548);
          expression(5);
          break;
        }

        case 11: {
          auto newContext = _tracker.createInstance<LogicalOrExprContext>(_tracker.createInstance<ExpressionContext>(parentContext, parentState));
          _localctx = newContext;
          pushNewRecursionContext(newContext, startState, RuleExpression);
          setState(549);

          if (!(precpred(_ctx, 3))) throw FailedPredicateException(this, "precpred(_ctx, 3)");
          setState(550);
          match(TzdLangParser::OR);
          setState(551);
          expression(4);
          break;
        }

        case 12: {
          auto newContext = _tracker.createInstance<AssignmentExprContext>(_tracker.createInstance<ExpressionContext>(parentContext, parentState));
          _localctx = newContext;
          pushNewRecursionContext(newContext, startState, RuleExpression);
          setState(552);

          if (!(precpred(_ctx, 2))) throw FailedPredicateException(this, "precpred(_ctx, 2)");
          setState(553);
          _la = _input->LA(1);
          if (!(((((_la - 60) & ~ 0x3fULL) == 0) &&
            ((1ULL << (_la - 60)) & 17179885511) != 0))) {
          _errHandler->recoverInline(this);
          }
          else {
            _errHandler->reportMatch(this);
            consume();
          }
          setState(554);
          expression(2);
          break;
        }

        case 13: {
          auto newContext = _tracker.createInstance<IndexExprContext>(_tracker.createInstance<ExpressionContext>(parentContext, parentState));
          _localctx = newContext;
          pushNewRecursionContext(newContext, startState, RuleExpression);
          setState(555);

          if (!(precpred(_ctx, 18))) throw FailedPredicateException(this, "precpred(_ctx, 18)");
          setState(556);
          match(TzdLangParser::T__12);
          setState(557);
          expression(0);
          setState(558);
          match(TzdLangParser::T__13);
          break;
        }

        case 14: {
          auto newContext = _tracker.createInstance<PostfixExprContext>(_tracker.createInstance<ExpressionContext>(parentContext, parentState));
          _localctx = newContext;
          pushNewRecursionContext(newContext, startState, RuleExpression);
          setState(560);

          if (!(precpred(_ctx, 17))) throw FailedPredicateException(this, "precpred(_ctx, 17)");
          setState(561);
          _la = _input->LA(1);
          if (!(_la == TzdLangParser::INC

          || _la == TzdLangParser::DEC)) {
          _errHandler->recoverInline(this);
          }
          else {
            _errHandler->reportMatch(this);
            consume();
          }
          break;
        }

        case 15: {
          auto newContext = _tracker.createInstance<TypeCheckExprContext>(_tracker.createInstance<ExpressionContext>(parentContext, parentState));
          _localctx = newContext;
          pushNewRecursionContext(newContext, startState, RuleExpression);
          setState(562);

          if (!(precpred(_ctx, 13))) throw FailedPredicateException(this, "precpred(_ctx, 13)");
          setState(563);
          match(TzdLangParser::KW_IN);
          setState(566);
          _errHandler->sync(this);
          switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 61, _ctx)) {
          case 1: {
            setState(564);
            qualifiedName();
            break;
          }

          case 2: {
            setState(565);
            typeType(0);
            break;
          }

          default:
            break;
          }
          break;
        }

        default:
          break;
        } 
      }
      setState(572);
      _errHandler->sync(this);
      alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 63, _ctx);
    }
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }
  return _localctx;
}

//----------------- AtomContext ------------------------------------------------------------------

TzdLangParser::AtomContext::AtomContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}


size_t TzdLangParser::AtomContext::getRuleIndex() const {
  return TzdLangParser::RuleAtom;
}

void TzdLangParser::AtomContext::copyFrom(AtomContext *ctx) {
  ParserRuleContext::copyFrom(ctx);
}

//----------------- BoolTrueExprContext ------------------------------------------------------------------

tree::TerminalNode* TzdLangParser::BoolTrueExprContext::KW_TRUE() {
  return getToken(TzdLangParser::KW_TRUE, 0);
}

TzdLangParser::BoolTrueExprContext::BoolTrueExprContext(AtomContext *ctx) { copyFrom(ctx); }

void TzdLangParser::BoolTrueExprContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterBoolTrueExpr(this);
}
void TzdLangParser::BoolTrueExprContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitBoolTrueExpr(this);
}

std::any TzdLangParser::BoolTrueExprContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitBoolTrueExpr(this);
  else
    return visitor->visitChildren(this);
}
//----------------- StringExprContext ------------------------------------------------------------------

tree::TerminalNode* TzdLangParser::StringExprContext::STRING() {
  return getToken(TzdLangParser::STRING, 0);
}

TzdLangParser::StringExprContext::StringExprContext(AtomContext *ctx) { copyFrom(ctx); }

void TzdLangParser::StringExprContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterStringExpr(this);
}
void TzdLangParser::StringExprContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitStringExpr(this);
}

std::any TzdLangParser::StringExprContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitStringExpr(this);
  else
    return visitor->visitChildren(this);
}
//----------------- FloatExprContext ------------------------------------------------------------------

tree::TerminalNode* TzdLangParser::FloatExprContext::FLOAT() {
  return getToken(TzdLangParser::FLOAT, 0);
}

TzdLangParser::FloatExprContext::FloatExprContext(AtomContext *ctx) { copyFrom(ctx); }

void TzdLangParser::FloatExprContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterFloatExpr(this);
}
void TzdLangParser::FloatExprContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitFloatExpr(this);
}

std::any TzdLangParser::FloatExprContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitFloatExpr(this);
  else
    return visitor->visitChildren(this);
}
//----------------- BoolFalseExprContext ------------------------------------------------------------------

tree::TerminalNode* TzdLangParser::BoolFalseExprContext::KW_FALSE() {
  return getToken(TzdLangParser::KW_FALSE, 0);
}

TzdLangParser::BoolFalseExprContext::BoolFalseExprContext(AtomContext *ctx) { copyFrom(ctx); }

void TzdLangParser::BoolFalseExprContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterBoolFalseExpr(this);
}
void TzdLangParser::BoolFalseExprContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitBoolFalseExpr(this);
}

std::any TzdLangParser::BoolFalseExprContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitBoolFalseExpr(this);
  else
    return visitor->visitChildren(this);
}
//----------------- IdExprContext ------------------------------------------------------------------

tree::TerminalNode* TzdLangParser::IdExprContext::IDENTIFIER() {
  return getToken(TzdLangParser::IDENTIFIER, 0);
}

TzdLangParser::IdExprContext::IdExprContext(AtomContext *ctx) { copyFrom(ctx); }

void TzdLangParser::IdExprContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterIdExpr(this);
}
void TzdLangParser::IdExprContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitIdExpr(this);
}

std::any TzdLangParser::IdExprContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitIdExpr(this);
  else
    return visitor->visitChildren(this);
}
//----------------- SuperExprContext ------------------------------------------------------------------

tree::TerminalNode* TzdLangParser::SuperExprContext::KW_SUPER() {
  return getToken(TzdLangParser::KW_SUPER, 0);
}

TzdLangParser::ExprListContext* TzdLangParser::SuperExprContext::exprList() {
  return getRuleContext<TzdLangParser::ExprListContext>(0);
}

TzdLangParser::SuperExprContext::SuperExprContext(AtomContext *ctx) { copyFrom(ctx); }

void TzdLangParser::SuperExprContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterSuperExpr(this);
}
void TzdLangParser::SuperExprContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitSuperExpr(this);
}

std::any TzdLangParser::SuperExprContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitSuperExpr(this);
  else
    return visitor->visitChildren(this);
}
//----------------- GpuLaunchExprContext ------------------------------------------------------------------

TzdLangParser::AtomContext* TzdLangParser::GpuLaunchExprContext::atom() {
  return getRuleContext<TzdLangParser::AtomContext>(0);
}

tree::TerminalNode* TzdLangParser::GpuLaunchExprContext::TRIPLE_LT() {
  return getToken(TzdLangParser::TRIPLE_LT, 0);
}

tree::TerminalNode* TzdLangParser::GpuLaunchExprContext::USHR() {
  return getToken(TzdLangParser::USHR, 0);
}

TzdLangParser::GpuLaunchConfigContext* TzdLangParser::GpuLaunchExprContext::gpuLaunchConfig() {
  return getRuleContext<TzdLangParser::GpuLaunchConfigContext>(0);
}

TzdLangParser::ExprListContext* TzdLangParser::GpuLaunchExprContext::exprList() {
  return getRuleContext<TzdLangParser::ExprListContext>(0);
}

TzdLangParser::GpuLaunchExprContext::GpuLaunchExprContext(AtomContext *ctx) { copyFrom(ctx); }

void TzdLangParser::GpuLaunchExprContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterGpuLaunchExpr(this);
}
void TzdLangParser::GpuLaunchExprContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitGpuLaunchExpr(this);
}

std::any TzdLangParser::GpuLaunchExprContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitGpuLaunchExpr(this);
  else
    return visitor->visitChildren(this);
}
//----------------- LambdaExprContext ------------------------------------------------------------------

tree::TerminalNode* TzdLangParser::LambdaExprContext::KW_FUN() {
  return getToken(TzdLangParser::KW_FUN, 0);
}

TzdLangParser::BlockContext* TzdLangParser::LambdaExprContext::block() {
  return getRuleContext<TzdLangParser::BlockContext>(0);
}

TzdLangParser::ParamListContext* TzdLangParser::LambdaExprContext::paramList() {
  return getRuleContext<TzdLangParser::ParamListContext>(0);
}

tree::TerminalNode* TzdLangParser::LambdaExprContext::ARROW() {
  return getToken(TzdLangParser::ARROW, 0);
}

TzdLangParser::TypeTypeContext* TzdLangParser::LambdaExprContext::typeType() {
  return getRuleContext<TzdLangParser::TypeTypeContext>(0);
}

TzdLangParser::LambdaExprContext::LambdaExprContext(AtomContext *ctx) { copyFrom(ctx); }

void TzdLangParser::LambdaExprContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterLambdaExpr(this);
}
void TzdLangParser::LambdaExprContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitLambdaExpr(this);
}

std::any TzdLangParser::LambdaExprContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitLambdaExpr(this);
  else
    return visitor->visitChildren(this);
}
//----------------- NullExprContext ------------------------------------------------------------------

tree::TerminalNode* TzdLangParser::NullExprContext::KW_NULL() {
  return getToken(TzdLangParser::KW_NULL, 0);
}

TzdLangParser::NullExprContext::NullExprContext(AtomContext *ctx) { copyFrom(ctx); }

void TzdLangParser::NullExprContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterNullExpr(this);
}
void TzdLangParser::NullExprContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitNullExpr(this);
}

std::any TzdLangParser::NullExprContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitNullExpr(this);
  else
    return visitor->visitChildren(this);
}
//----------------- PrintFunExprContext ------------------------------------------------------------------

TzdLangParser::PrintFunctionContext* TzdLangParser::PrintFunExprContext::printFunction() {
  return getRuleContext<TzdLangParser::PrintFunctionContext>(0);
}

TzdLangParser::PrintFunExprContext::PrintFunExprContext(AtomContext *ctx) { copyFrom(ctx); }

void TzdLangParser::PrintFunExprContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterPrintFunExpr(this);
}
void TzdLangParser::PrintFunExprContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitPrintFunExpr(this);
}

std::any TzdLangParser::PrintFunExprContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitPrintFunExpr(this);
  else
    return visitor->visitChildren(this);
}
//----------------- ArrayLiteralExprContext ------------------------------------------------------------------

TzdLangParser::ExprListContext* TzdLangParser::ArrayLiteralExprContext::exprList() {
  return getRuleContext<TzdLangParser::ExprListContext>(0);
}

TzdLangParser::ArrayLiteralExprContext::ArrayLiteralExprContext(AtomContext *ctx) { copyFrom(ctx); }

void TzdLangParser::ArrayLiteralExprContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterArrayLiteralExpr(this);
}
void TzdLangParser::ArrayLiteralExprContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitArrayLiteralExpr(this);
}

std::any TzdLangParser::ArrayLiteralExprContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitArrayLiteralExpr(this);
  else
    return visitor->visitChildren(this);
}
//----------------- MapLiteralExprContext ------------------------------------------------------------------

TzdLangParser::MapEntryListContext* TzdLangParser::MapLiteralExprContext::mapEntryList() {
  return getRuleContext<TzdLangParser::MapEntryListContext>(0);
}

TzdLangParser::MapLiteralExprContext::MapLiteralExprContext(AtomContext *ctx) { copyFrom(ctx); }

void TzdLangParser::MapLiteralExprContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterMapLiteralExpr(this);
}
void TzdLangParser::MapLiteralExprContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitMapLiteralExpr(this);
}

std::any TzdLangParser::MapLiteralExprContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitMapLiteralExpr(this);
  else
    return visitor->visitChildren(this);
}
//----------------- NewExprContext ------------------------------------------------------------------

tree::TerminalNode* TzdLangParser::NewExprContext::KW_NEW() {
  return getToken(TzdLangParser::KW_NEW, 0);
}

TzdLangParser::QualifiedNameContext* TzdLangParser::NewExprContext::qualifiedName() {
  return getRuleContext<TzdLangParser::QualifiedNameContext>(0);
}

TzdLangParser::ExprListContext* TzdLangParser::NewExprContext::exprList() {
  return getRuleContext<TzdLangParser::ExprListContext>(0);
}

TzdLangParser::ClassOverrideBlockContext* TzdLangParser::NewExprContext::classOverrideBlock() {
  return getRuleContext<TzdLangParser::ClassOverrideBlockContext>(0);
}

TzdLangParser::NewExprContext::NewExprContext(AtomContext *ctx) { copyFrom(ctx); }

void TzdLangParser::NewExprContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterNewExpr(this);
}
void TzdLangParser::NewExprContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitNewExpr(this);
}

std::any TzdLangParser::NewExprContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitNewExpr(this);
  else
    return visitor->visitChildren(this);
}
//----------------- TupleLiteralExprContext ------------------------------------------------------------------

std::vector<TzdLangParser::ExpressionContext *> TzdLangParser::TupleLiteralExprContext::expression() {
  return getRuleContexts<TzdLangParser::ExpressionContext>();
}

TzdLangParser::ExpressionContext* TzdLangParser::TupleLiteralExprContext::expression(size_t i) {
  return getRuleContext<TzdLangParser::ExpressionContext>(i);
}

TzdLangParser::TupleLiteralExprContext::TupleLiteralExprContext(AtomContext *ctx) { copyFrom(ctx); }

void TzdLangParser::TupleLiteralExprContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterTupleLiteralExpr(this);
}
void TzdLangParser::TupleLiteralExprContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitTupleLiteralExpr(this);
}

std::any TzdLangParser::TupleLiteralExprContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitTupleLiteralExpr(this);
  else
    return visitor->visitChildren(this);
}
//----------------- CallExprContext ------------------------------------------------------------------

TzdLangParser::AtomContext* TzdLangParser::CallExprContext::atom() {
  return getRuleContext<TzdLangParser::AtomContext>(0);
}

TzdLangParser::ExprListContext* TzdLangParser::CallExprContext::exprList() {
  return getRuleContext<TzdLangParser::ExprListContext>(0);
}

TzdLangParser::CallExprContext::CallExprContext(AtomContext *ctx) { copyFrom(ctx); }

void TzdLangParser::CallExprContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterCallExpr(this);
}
void TzdLangParser::CallExprContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitCallExpr(this);
}

std::any TzdLangParser::CallExprContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitCallExpr(this);
  else
    return visitor->visitChildren(this);
}
//----------------- IntExprContext ------------------------------------------------------------------

tree::TerminalNode* TzdLangParser::IntExprContext::INTEGER() {
  return getToken(TzdLangParser::INTEGER, 0);
}

TzdLangParser::IntExprContext::IntExprContext(AtomContext *ctx) { copyFrom(ctx); }

void TzdLangParser::IntExprContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterIntExpr(this);
}
void TzdLangParser::IntExprContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitIntExpr(this);
}

std::any TzdLangParser::IntExprContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitIntExpr(this);
  else
    return visitor->visitChildren(this);
}
//----------------- ParenExprContext ------------------------------------------------------------------

TzdLangParser::ExpressionContext* TzdLangParser::ParenExprContext::expression() {
  return getRuleContext<TzdLangParser::ExpressionContext>(0);
}

TzdLangParser::ParenExprContext::ParenExprContext(AtomContext *ctx) { copyFrom(ctx); }

void TzdLangParser::ParenExprContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterParenExpr(this);
}
void TzdLangParser::ParenExprContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitParenExpr(this);
}

std::any TzdLangParser::ParenExprContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitParenExpr(this);
  else
    return visitor->visitChildren(this);
}
//----------------- MemberAccessExprContext ------------------------------------------------------------------

TzdLangParser::AtomContext* TzdLangParser::MemberAccessExprContext::atom() {
  return getRuleContext<TzdLangParser::AtomContext>(0);
}

tree::TerminalNode* TzdLangParser::MemberAccessExprContext::IDENTIFIER() {
  return getToken(TzdLangParser::IDENTIFIER, 0);
}

TzdLangParser::MemberAccessExprContext::MemberAccessExprContext(AtomContext *ctx) { copyFrom(ctx); }

void TzdLangParser::MemberAccessExprContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterMemberAccessExpr(this);
}
void TzdLangParser::MemberAccessExprContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitMemberAccessExpr(this);
}

std::any TzdLangParser::MemberAccessExprContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitMemberAccessExpr(this);
  else
    return visitor->visitChildren(this);
}

TzdLangParser::AtomContext* TzdLangParser::atom() {
   return atom(0);
}

TzdLangParser::AtomContext* TzdLangParser::atom(int precedence) {
  ParserRuleContext *parentContext = _ctx;
  size_t parentState = getState();
  TzdLangParser::AtomContext *_localctx = _tracker.createInstance<AtomContext>(_ctx, parentState);
  TzdLangParser::AtomContext *previousContext = _localctx;
  (void)previousContext; // Silence compiler, in case the context is not used by generated code.
  size_t startState = 56;
  enterRecursionRule(_localctx, 56, TzdLangParser::RuleAtom, precedence);

    size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    unrollRecursionContexts(parentContext);
  });
  try {
    size_t alt;
    enterOuterAlt(_localctx, 1);
    setState(641);
    _errHandler->sync(this);
    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 73, _ctx)) {
    case 1: {
      _localctx = _tracker.createInstance<ParenExprContext>(_localctx);
      _ctx = _localctx;
      previousContext = _localctx;

      setState(574);
      match(TzdLangParser::T__1);
      setState(575);
      expression(0);
      setState(576);
      match(TzdLangParser::T__3);
      break;
    }

    case 2: {
      _localctx = _tracker.createInstance<TupleLiteralExprContext>(_localctx);
      _ctx = _localctx;
      previousContext = _localctx;
      setState(578);
      match(TzdLangParser::T__1);
      setState(579);
      expression(0);
      setState(580);
      match(TzdLangParser::T__2);
      setState(581);
      expression(0);
      setState(586);
      _errHandler->sync(this);
      _la = _input->LA(1);
      while (_la == TzdLangParser::T__2) {
        setState(582);
        match(TzdLangParser::T__2);
        setState(583);
        expression(0);
        setState(588);
        _errHandler->sync(this);
        _la = _input->LA(1);
      }
      setState(589);
      match(TzdLangParser::T__3);
      break;
    }

    case 3: {
      _localctx = _tracker.createInstance<ArrayLiteralExprContext>(_localctx);
      _ctx = _localctx;
      previousContext = _localctx;
      setState(591);
      match(TzdLangParser::T__12);
      setState(593);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if ((((_la & ~ 0x3fULL) == 0) &&
        ((1ULL << _la) & 504469131148402820) != 0) || ((((_la - 81) & ~ 0x3fULL) == 0) &&
        ((1ULL << (_la - 81)) & 492641) != 0)) {
        setState(592);
        exprList();
      }
      setState(595);
      match(TzdLangParser::T__13);
      break;
    }

    case 4: {
      _localctx = _tracker.createInstance<MapLiteralExprContext>(_localctx);
      _ctx = _localctx;
      previousContext = _localctx;
      setState(596);
      match(TzdLangParser::T__6);
      setState(598);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if (_la == TzdLangParser::T__1 || ((((_la - 96) & ~ 0x3fULL) == 0) &&
        ((1ULL << (_la - 96)) & 11) != 0)) {
        setState(597);
        mapEntryList();
      }
      setState(600);
      match(TzdLangParser::T__7);
      break;
    }

    case 5: {
      _localctx = _tracker.createInstance<ArrayLiteralExprContext>(_localctx);
      _ctx = _localctx;
      previousContext = _localctx;
      setState(601);
      match(TzdLangParser::T__6);
      setState(603);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if ((((_la & ~ 0x3fULL) == 0) &&
        ((1ULL << _la) & 504469131148402820) != 0) || ((((_la - 81) & ~ 0x3fULL) == 0) &&
        ((1ULL << (_la - 81)) & 492641) != 0)) {
        setState(602);
        exprList();
      }
      setState(605);
      match(TzdLangParser::T__7);
      break;
    }

    case 6: {
      _localctx = _tracker.createInstance<IntExprContext>(_localctx);
      _ctx = _localctx;
      previousContext = _localctx;
      setState(606);
      match(TzdLangParser::INTEGER);
      break;
    }

    case 7: {
      _localctx = _tracker.createInstance<FloatExprContext>(_localctx);
      _ctx = _localctx;
      previousContext = _localctx;
      setState(607);
      match(TzdLangParser::FLOAT);
      break;
    }

    case 8: {
      _localctx = _tracker.createInstance<StringExprContext>(_localctx);
      _ctx = _localctx;
      previousContext = _localctx;
      setState(608);
      match(TzdLangParser::STRING);
      break;
    }

    case 9: {
      _localctx = _tracker.createInstance<BoolTrueExprContext>(_localctx);
      _ctx = _localctx;
      previousContext = _localctx;
      setState(609);
      match(TzdLangParser::KW_TRUE);
      break;
    }

    case 10: {
      _localctx = _tracker.createInstance<BoolFalseExprContext>(_localctx);
      _ctx = _localctx;
      previousContext = _localctx;
      setState(610);
      match(TzdLangParser::KW_FALSE);
      break;
    }

    case 11: {
      _localctx = _tracker.createInstance<NullExprContext>(_localctx);
      _ctx = _localctx;
      previousContext = _localctx;
      setState(611);
      match(TzdLangParser::KW_NULL);
      break;
    }

    case 12: {
      _localctx = _tracker.createInstance<IdExprContext>(_localctx);
      _ctx = _localctx;
      previousContext = _localctx;
      setState(612);
      match(TzdLangParser::IDENTIFIER);
      break;
    }

    case 13: {
      _localctx = _tracker.createInstance<SuperExprContext>(_localctx);
      _ctx = _localctx;
      previousContext = _localctx;
      setState(613);
      match(TzdLangParser::KW_SUPER);
      setState(614);
      match(TzdLangParser::T__1);
      setState(616);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if ((((_la & ~ 0x3fULL) == 0) &&
        ((1ULL << _la) & 504469131148402820) != 0) || ((((_la - 81) & ~ 0x3fULL) == 0) &&
        ((1ULL << (_la - 81)) & 492641) != 0)) {
        setState(615);
        exprList();
      }
      setState(618);
      match(TzdLangParser::T__3);
      break;
    }

    case 14: {
      _localctx = _tracker.createInstance<PrintFunExprContext>(_localctx);
      _ctx = _localctx;
      previousContext = _localctx;
      setState(619);
      printFunction();
      break;
    }

    case 15: {
      _localctx = _tracker.createInstance<NewExprContext>(_localctx);
      _ctx = _localctx;
      previousContext = _localctx;
      setState(620);
      match(TzdLangParser::KW_NEW);
      setState(621);
      qualifiedName();
      setState(622);
      match(TzdLangParser::T__1);
      setState(624);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if ((((_la & ~ 0x3fULL) == 0) &&
        ((1ULL << _la) & 504469131148402820) != 0) || ((((_la - 81) & ~ 0x3fULL) == 0) &&
        ((1ULL << (_la - 81)) & 492641) != 0)) {
        setState(623);
        exprList();
      }
      setState(626);
      match(TzdLangParser::T__3);
      setState(628);
      _errHandler->sync(this);

      switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 70, _ctx)) {
      case 1: {
        setState(627);
        classOverrideBlock();
        break;
      }

      default:
        break;
      }
      break;
    }

    case 16: {
      _localctx = _tracker.createInstance<LambdaExprContext>(_localctx);
      _ctx = _localctx;
      previousContext = _localctx;
      setState(630);
      match(TzdLangParser::KW_FUN);
      setState(631);
      match(TzdLangParser::T__1);
      setState(633);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if ((((_la & ~ 0x3fULL) == 0) &&
        ((1ULL << _la) & 71494648379473920) != 0) || _la == TzdLangParser::ELLIPSIS

      || _la == TzdLangParser::IDENTIFIER) {
        setState(632);
        paramList();
      }
      setState(635);
      match(TzdLangParser::T__3);
      setState(638);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if (_la == TzdLangParser::ARROW) {
        setState(636);
        match(TzdLangParser::ARROW);
        setState(637);
        typeType(0);
      }
      setState(640);
      block();
      break;
    }

    default:
      break;
    }
    _ctx->stop = _input->LT(-1);
    setState(665);
    _errHandler->sync(this);
    alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 78, _ctx);
    while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER) {
      if (alt == 1) {
        if (!_parseListeners.empty())
          triggerExitRuleEvent();
        previousContext = _localctx;
        setState(663);
        _errHandler->sync(this);
        switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 77, _ctx)) {
        case 1: {
          auto newContext = _tracker.createInstance<CallExprContext>(_tracker.createInstance<AtomContext>(parentContext, parentState));
          _localctx = newContext;
          pushNewRecursionContext(newContext, startState, RuleAtom);
          setState(643);

          if (!(precpred(_ctx, 5))) throw FailedPredicateException(this, "precpred(_ctx, 5)");
          setState(644);
          match(TzdLangParser::T__1);
          setState(646);
          _errHandler->sync(this);

          _la = _input->LA(1);
          if ((((_la & ~ 0x3fULL) == 0) &&
            ((1ULL << _la) & 504469131148402820) != 0) || ((((_la - 81) & ~ 0x3fULL) == 0) &&
            ((1ULL << (_la - 81)) & 492641) != 0)) {
            setState(645);
            exprList();
          }
          setState(648);
          match(TzdLangParser::T__3);
          break;
        }

        case 2: {
          auto newContext = _tracker.createInstance<GpuLaunchExprContext>(_tracker.createInstance<AtomContext>(parentContext, parentState));
          _localctx = newContext;
          pushNewRecursionContext(newContext, startState, RuleAtom);
          setState(649);

          if (!(precpred(_ctx, 4))) throw FailedPredicateException(this, "precpred(_ctx, 4)");
          setState(650);
          match(TzdLangParser::TRIPLE_LT);
          setState(652);
          _errHandler->sync(this);

          _la = _input->LA(1);
          if ((((_la & ~ 0x3fULL) == 0) &&
            ((1ULL << _la) & 504469131148402820) != 0) || ((((_la - 81) & ~ 0x3fULL) == 0) &&
            ((1ULL << (_la - 81)) & 492641) != 0)) {
            setState(651);
            gpuLaunchConfig();
          }
          setState(654);
          match(TzdLangParser::USHR);
          setState(655);
          match(TzdLangParser::T__1);
          setState(657);
          _errHandler->sync(this);

          _la = _input->LA(1);
          if ((((_la & ~ 0x3fULL) == 0) &&
            ((1ULL << _la) & 504469131148402820) != 0) || ((((_la - 81) & ~ 0x3fULL) == 0) &&
            ((1ULL << (_la - 81)) & 492641) != 0)) {
            setState(656);
            exprList();
          }
          setState(659);
          match(TzdLangParser::T__3);
          break;
        }

        case 3: {
          auto newContext = _tracker.createInstance<MemberAccessExprContext>(_tracker.createInstance<AtomContext>(parentContext, parentState));
          _localctx = newContext;
          pushNewRecursionContext(newContext, startState, RuleAtom);
          setState(660);

          if (!(precpred(_ctx, 3))) throw FailedPredicateException(this, "precpred(_ctx, 3)");
          setState(661);
          match(TzdLangParser::T__0);
          setState(662);
          match(TzdLangParser::IDENTIFIER);
          break;
        }

        default:
          break;
        } 
      }
      setState(667);
      _errHandler->sync(this);
      alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 78, _ctx);
    }
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }
  return _localctx;
}

//----------------- ClassOverrideBlockContext ------------------------------------------------------------------

TzdLangParser::ClassOverrideBlockContext::ClassOverrideBlockContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<TzdLangParser::ClassMemberContext *> TzdLangParser::ClassOverrideBlockContext::classMember() {
  return getRuleContexts<TzdLangParser::ClassMemberContext>();
}

TzdLangParser::ClassMemberContext* TzdLangParser::ClassOverrideBlockContext::classMember(size_t i) {
  return getRuleContext<TzdLangParser::ClassMemberContext>(i);
}


size_t TzdLangParser::ClassOverrideBlockContext::getRuleIndex() const {
  return TzdLangParser::RuleClassOverrideBlock;
}

void TzdLangParser::ClassOverrideBlockContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterClassOverrideBlock(this);
}

void TzdLangParser::ClassOverrideBlockContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitClassOverrideBlock(this);
}


std::any TzdLangParser::ClassOverrideBlockContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitClassOverrideBlock(this);
  else
    return visitor->visitChildren(this);
}

TzdLangParser::ClassOverrideBlockContext* TzdLangParser::classOverrideBlock() {
  ClassOverrideBlockContext *_localctx = _tracker.createInstance<ClassOverrideBlockContext>(_ctx, getState());
  enterRule(_localctx, 58, TzdLangParser::RuleClassOverrideBlock);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(668);
    match(TzdLangParser::T__6);
    setState(672);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while ((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & 4035936768) != 0) || _la == TzdLangParser::IDENTIFIER) {
      setState(669);
      classMember();
      setState(674);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
    setState(675);
    match(TzdLangParser::T__7);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- PrintFunctionContext ------------------------------------------------------------------

TzdLangParser::PrintFunctionContext::PrintFunctionContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* TzdLangParser::PrintFunctionContext::KW_PRINT() {
  return getToken(TzdLangParser::KW_PRINT, 0);
}

TzdLangParser::ExprListContext* TzdLangParser::PrintFunctionContext::exprList() {
  return getRuleContext<TzdLangParser::ExprListContext>(0);
}


size_t TzdLangParser::PrintFunctionContext::getRuleIndex() const {
  return TzdLangParser::RulePrintFunction;
}

void TzdLangParser::PrintFunctionContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterPrintFunction(this);
}

void TzdLangParser::PrintFunctionContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitPrintFunction(this);
}


std::any TzdLangParser::PrintFunctionContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitPrintFunction(this);
  else
    return visitor->visitChildren(this);
}

TzdLangParser::PrintFunctionContext* TzdLangParser::printFunction() {
  PrintFunctionContext *_localctx = _tracker.createInstance<PrintFunctionContext>(_ctx, getState());
  enterRule(_localctx, 60, TzdLangParser::RulePrintFunction);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(677);
    match(TzdLangParser::KW_PRINT);
    setState(678);
    match(TzdLangParser::T__1);
    setState(680);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if ((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & 504469131148402820) != 0) || ((((_la - 81) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 81)) & 492641) != 0)) {
      setState(679);
      exprList();
    }
    setState(682);
    match(TzdLangParser::T__3);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- ExprListContext ------------------------------------------------------------------

TzdLangParser::ExprListContext::ExprListContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<TzdLangParser::ExpressionContext *> TzdLangParser::ExprListContext::expression() {
  return getRuleContexts<TzdLangParser::ExpressionContext>();
}

TzdLangParser::ExpressionContext* TzdLangParser::ExprListContext::expression(size_t i) {
  return getRuleContext<TzdLangParser::ExpressionContext>(i);
}


size_t TzdLangParser::ExprListContext::getRuleIndex() const {
  return TzdLangParser::RuleExprList;
}

void TzdLangParser::ExprListContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterExprList(this);
}

void TzdLangParser::ExprListContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitExprList(this);
}


std::any TzdLangParser::ExprListContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitExprList(this);
  else
    return visitor->visitChildren(this);
}

TzdLangParser::ExprListContext* TzdLangParser::exprList() {
  ExprListContext *_localctx = _tracker.createInstance<ExprListContext>(_ctx, getState());
  enterRule(_localctx, 62, TzdLangParser::RuleExprList);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(684);
    expression(0);
    setState(689);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == TzdLangParser::T__2) {
      setState(685);
      match(TzdLangParser::T__2);
      setState(686);
      expression(0);
      setState(691);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- MapEntryListContext ------------------------------------------------------------------

TzdLangParser::MapEntryListContext::MapEntryListContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<TzdLangParser::MapEntryContext *> TzdLangParser::MapEntryListContext::mapEntry() {
  return getRuleContexts<TzdLangParser::MapEntryContext>();
}

TzdLangParser::MapEntryContext* TzdLangParser::MapEntryListContext::mapEntry(size_t i) {
  return getRuleContext<TzdLangParser::MapEntryContext>(i);
}


size_t TzdLangParser::MapEntryListContext::getRuleIndex() const {
  return TzdLangParser::RuleMapEntryList;
}

void TzdLangParser::MapEntryListContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterMapEntryList(this);
}

void TzdLangParser::MapEntryListContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitMapEntryList(this);
}


std::any TzdLangParser::MapEntryListContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitMapEntryList(this);
  else
    return visitor->visitChildren(this);
}

TzdLangParser::MapEntryListContext* TzdLangParser::mapEntryList() {
  MapEntryListContext *_localctx = _tracker.createInstance<MapEntryListContext>(_ctx, getState());
  enterRule(_localctx, 64, TzdLangParser::RuleMapEntryList);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    size_t alt;
    enterOuterAlt(_localctx, 1);
    setState(692);
    mapEntry();
    setState(697);
    _errHandler->sync(this);
    alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 82, _ctx);
    while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER) {
      if (alt == 1) {
        setState(693);
        match(TzdLangParser::T__2);
        setState(694);
        mapEntry(); 
      }
      setState(699);
      _errHandler->sync(this);
      alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 82, _ctx);
    }
    setState(701);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == TzdLangParser::T__2) {
      setState(700);
      match(TzdLangParser::T__2);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- MapEntryContext ------------------------------------------------------------------

TzdLangParser::MapEntryContext::MapEntryContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

TzdLangParser::MapKeyContext* TzdLangParser::MapEntryContext::mapKey() {
  return getRuleContext<TzdLangParser::MapKeyContext>(0);
}

TzdLangParser::ExpressionContext* TzdLangParser::MapEntryContext::expression() {
  return getRuleContext<TzdLangParser::ExpressionContext>(0);
}


size_t TzdLangParser::MapEntryContext::getRuleIndex() const {
  return TzdLangParser::RuleMapEntry;
}

void TzdLangParser::MapEntryContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterMapEntry(this);
}

void TzdLangParser::MapEntryContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitMapEntry(this);
}


std::any TzdLangParser::MapEntryContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitMapEntry(this);
  else
    return visitor->visitChildren(this);
}

TzdLangParser::MapEntryContext* TzdLangParser::mapEntry() {
  MapEntryContext *_localctx = _tracker.createInstance<MapEntryContext>(_ctx, getState());
  enterRule(_localctx, 66, TzdLangParser::RuleMapEntry);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(703);
    mapKey();
    setState(704);
    match(TzdLangParser::T__5);
    setState(705);
    expression(0);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- MapKeyContext ------------------------------------------------------------------

TzdLangParser::MapKeyContext::MapKeyContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* TzdLangParser::MapKeyContext::STRING() {
  return getToken(TzdLangParser::STRING, 0);
}

tree::TerminalNode* TzdLangParser::MapKeyContext::IDENTIFIER() {
  return getToken(TzdLangParser::IDENTIFIER, 0);
}

tree::TerminalNode* TzdLangParser::MapKeyContext::INTEGER() {
  return getToken(TzdLangParser::INTEGER, 0);
}

TzdLangParser::ExpressionContext* TzdLangParser::MapKeyContext::expression() {
  return getRuleContext<TzdLangParser::ExpressionContext>(0);
}


size_t TzdLangParser::MapKeyContext::getRuleIndex() const {
  return TzdLangParser::RuleMapKey;
}

void TzdLangParser::MapKeyContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterMapKey(this);
}

void TzdLangParser::MapKeyContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitMapKey(this);
}


std::any TzdLangParser::MapKeyContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitMapKey(this);
  else
    return visitor->visitChildren(this);
}

TzdLangParser::MapKeyContext* TzdLangParser::mapKey() {
  MapKeyContext *_localctx = _tracker.createInstance<MapKeyContext>(_ctx, getState());
  enterRule(_localctx, 68, TzdLangParser::RuleMapKey);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    setState(714);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case TzdLangParser::STRING: {
        enterOuterAlt(_localctx, 1);
        setState(707);
        match(TzdLangParser::STRING);
        break;
      }

      case TzdLangParser::IDENTIFIER: {
        enterOuterAlt(_localctx, 2);
        setState(708);
        match(TzdLangParser::IDENTIFIER);
        break;
      }

      case TzdLangParser::INTEGER: {
        enterOuterAlt(_localctx, 3);
        setState(709);
        match(TzdLangParser::INTEGER);
        break;
      }

      case TzdLangParser::T__1: {
        enterOuterAlt(_localctx, 4);
        setState(710);
        match(TzdLangParser::T__1);
        setState(711);
        expression(0);
        setState(712);
        match(TzdLangParser::T__3);
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- GpuLaunchConfigContext ------------------------------------------------------------------

TzdLangParser::GpuLaunchConfigContext::GpuLaunchConfigContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

TzdLangParser::MapEntryListContext* TzdLangParser::GpuLaunchConfigContext::mapEntryList() {
  return getRuleContext<TzdLangParser::MapEntryListContext>(0);
}

TzdLangParser::ExprListContext* TzdLangParser::GpuLaunchConfigContext::exprList() {
  return getRuleContext<TzdLangParser::ExprListContext>(0);
}


size_t TzdLangParser::GpuLaunchConfigContext::getRuleIndex() const {
  return TzdLangParser::RuleGpuLaunchConfig;
}

void TzdLangParser::GpuLaunchConfigContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterGpuLaunchConfig(this);
}

void TzdLangParser::GpuLaunchConfigContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitGpuLaunchConfig(this);
}


std::any TzdLangParser::GpuLaunchConfigContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitGpuLaunchConfig(this);
  else
    return visitor->visitChildren(this);
}

TzdLangParser::GpuLaunchConfigContext* TzdLangParser::gpuLaunchConfig() {
  GpuLaunchConfigContext *_localctx = _tracker.createInstance<GpuLaunchConfigContext>(_ctx, getState());
  enterRule(_localctx, 70, TzdLangParser::RuleGpuLaunchConfig);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    setState(718);
    _errHandler->sync(this);
    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 85, _ctx)) {
    case 1: {
      enterOuterAlt(_localctx, 1);
      setState(716);
      mapEntryList();
      break;
    }

    case 2: {
      enterOuterAlt(_localctx, 2);
      setState(717);
      exprList();
      break;
    }

    default:
      break;
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- TypeTypeContext ------------------------------------------------------------------

TzdLangParser::TypeTypeContext::TypeTypeContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* TzdLangParser::TypeTypeContext::T_INT() {
  return getToken(TzdLangParser::T_INT, 0);
}

tree::TerminalNode* TzdLangParser::TypeTypeContext::T_FLOAT() {
  return getToken(TzdLangParser::T_FLOAT, 0);
}

tree::TerminalNode* TzdLangParser::TypeTypeContext::T_STRING() {
  return getToken(TzdLangParser::T_STRING, 0);
}

tree::TerminalNode* TzdLangParser::TypeTypeContext::T_BOOL() {
  return getToken(TzdLangParser::T_BOOL, 0);
}

tree::TerminalNode* TzdLangParser::TypeTypeContext::T_VOID() {
  return getToken(TzdLangParser::T_VOID, 0);
}

tree::TerminalNode* TzdLangParser::TypeTypeContext::T_PTR() {
  return getToken(TzdLangParser::T_PTR, 0);
}

tree::TerminalNode* TzdLangParser::TypeTypeContext::T_FUNCTION() {
  return getToken(TzdLangParser::T_FUNCTION, 0);
}

TzdLangParser::QualifiedNameContext* TzdLangParser::TypeTypeContext::qualifiedName() {
  return getRuleContext<TzdLangParser::QualifiedNameContext>(0);
}

TzdLangParser::TypeTypeContext* TzdLangParser::TypeTypeContext::typeType() {
  return getRuleContext<TzdLangParser::TypeTypeContext>(0);
}


size_t TzdLangParser::TypeTypeContext::getRuleIndex() const {
  return TzdLangParser::RuleTypeType;
}

void TzdLangParser::TypeTypeContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterTypeType(this);
}

void TzdLangParser::TypeTypeContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<TzdLangListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitTypeType(this);
}


std::any TzdLangParser::TypeTypeContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<TzdLangVisitor*>(visitor))
    return parserVisitor->visitTypeType(this);
  else
    return visitor->visitChildren(this);
}


TzdLangParser::TypeTypeContext* TzdLangParser::typeType() {
   return typeType(0);
}

TzdLangParser::TypeTypeContext* TzdLangParser::typeType(int precedence) {
  ParserRuleContext *parentContext = _ctx;
  size_t parentState = getState();
  TzdLangParser::TypeTypeContext *_localctx = _tracker.createInstance<TypeTypeContext>(_ctx, parentState);
  TzdLangParser::TypeTypeContext *previousContext = _localctx;
  (void)previousContext; // Silence compiler, in case the context is not used by generated code.
  size_t startState = 72;
  enterRecursionRule(_localctx, 72, TzdLangParser::RuleTypeType, precedence);

    

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    unrollRecursionContexts(parentContext);
  });
  try {
    size_t alt;
    enterOuterAlt(_localctx, 1);
    setState(729);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case TzdLangParser::T_INT: {
        setState(721);
        match(TzdLangParser::T_INT);
        break;
      }

      case TzdLangParser::T_FLOAT: {
        setState(722);
        match(TzdLangParser::T_FLOAT);
        break;
      }

      case TzdLangParser::T_STRING: {
        setState(723);
        match(TzdLangParser::T_STRING);
        break;
      }

      case TzdLangParser::T_BOOL: {
        setState(724);
        match(TzdLangParser::T_BOOL);
        break;
      }

      case TzdLangParser::T_VOID: {
        setState(725);
        match(TzdLangParser::T_VOID);
        break;
      }

      case TzdLangParser::T_PTR: {
        setState(726);
        match(TzdLangParser::T_PTR);
        break;
      }

      case TzdLangParser::T_FUNCTION: {
        setState(727);
        match(TzdLangParser::T_FUNCTION);
        break;
      }

      case TzdLangParser::IDENTIFIER: {
        setState(728);
        qualifiedName();
        break;
      }

    default:
      throw NoViableAltException(this);
    }
    _ctx->stop = _input->LT(-1);
    setState(736);
    _errHandler->sync(this);
    alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 87, _ctx);
    while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER) {
      if (alt == 1) {
        if (!_parseListeners.empty())
          triggerExitRuleEvent();
        previousContext = _localctx;
        _localctx = _tracker.createInstance<TypeTypeContext>(parentContext, parentState);
        pushNewRecursionContext(_localctx, startState, RuleTypeType);
        setState(731);

        if (!(precpred(_ctx, 1))) throw FailedPredicateException(this, "precpred(_ctx, 1)");
        setState(732);
        match(TzdLangParser::T__12);
        setState(733);
        match(TzdLangParser::T__13); 
      }
      setState(738);
      _errHandler->sync(this);
      alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 87, _ctx);
    }
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }
  return _localctx;
}

bool TzdLangParser::sempred(RuleContext *context, size_t ruleIndex, size_t predicateIndex) {
  switch (ruleIndex) {
    case 22: return moduleDeclarationSempred(antlrcpp::downCast<ModuleDeclarationContext *>(context), predicateIndex);
    case 27: return expressionSempred(antlrcpp::downCast<ExpressionContext *>(context), predicateIndex);
    case 28: return atomSempred(antlrcpp::downCast<AtomContext *>(context), predicateIndex);
    case 36: return typeTypeSempred(antlrcpp::downCast<TypeTypeContext *>(context), predicateIndex);

  default:
    break;
  }
  return true;
}

bool TzdLangParser::moduleDeclarationSempred(ModuleDeclarationContext *_localctx, size_t predicateIndex) {
  switch (predicateIndex) {
    case 0: return _input->LT(1)->getText() == "module";

  default:
    break;
  }
  return true;
}

bool TzdLangParser::expressionSempred(ExpressionContext *_localctx, size_t predicateIndex) {
  switch (predicateIndex) {
    case 1: return precpred(_ctx, 16);
    case 2: return precpred(_ctx, 12);
    case 3: return precpred(_ctx, 11);
    case 4: return precpred(_ctx, 10);
    case 5: return precpred(_ctx, 9);
    case 6: return precpred(_ctx, 8);
    case 7: return precpred(_ctx, 7);
    case 8: return precpred(_ctx, 6);
    case 9: return precpred(_ctx, 5);
    case 10: return precpred(_ctx, 4);
    case 11: return precpred(_ctx, 3);
    case 12: return precpred(_ctx, 2);
    case 13: return precpred(_ctx, 18);
    case 14: return precpred(_ctx, 17);
    case 15: return precpred(_ctx, 13);

  default:
    break;
  }
  return true;
}

bool TzdLangParser::atomSempred(AtomContext *_localctx, size_t predicateIndex) {
  switch (predicateIndex) {
    case 16: return precpred(_ctx, 5);
    case 17: return precpred(_ctx, 4);
    case 18: return precpred(_ctx, 3);

  default:
    break;
  }
  return true;
}

bool TzdLangParser::typeTypeSempred(TypeTypeContext *_localctx, size_t predicateIndex) {
  switch (predicateIndex) {
    case 19: return precpred(_ctx, 1);

  default:
    break;
  }
  return true;
}

void TzdLangParser::initialize() {
#if ANTLR4_USE_THREAD_LOCAL_CACHE
  tzdlangParserInitialize();
#else
  ::antlr4::internal::call_once(tzdlangParserOnceFlag, tzdlangParserInitialize);
#endif
}
