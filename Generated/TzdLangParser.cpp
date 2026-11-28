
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
      "importStatement", "paramList", "param", "block", "expression", "atom", 
      "classOverrideBlock", "printFunction", "exprList", "mapEntryList", 
      "mapEntry", "mapKey", "gpuLaunchConfig", "typeType"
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
  	4,1,102,724,2,0,7,0,2,1,7,1,2,2,7,2,2,3,7,3,2,4,7,4,2,5,7,5,2,6,7,6,2,
  	7,7,7,2,8,7,8,2,9,7,9,2,10,7,10,2,11,7,11,2,12,7,12,2,13,7,13,2,14,7,
  	14,2,15,7,15,2,16,7,16,2,17,7,17,2,18,7,18,2,19,7,19,2,20,7,20,2,21,7,
  	21,2,22,7,22,2,23,7,23,2,24,7,24,2,25,7,25,2,26,7,26,2,27,7,27,2,28,7,
  	28,2,29,7,29,2,30,7,30,2,31,7,31,2,32,7,32,2,33,7,33,2,34,7,34,2,35,7,
  	35,1,0,5,0,74,8,0,10,0,12,0,77,9,0,1,0,1,0,1,1,1,1,1,1,5,1,84,8,1,10,
  	1,12,1,87,9,1,1,2,1,2,1,2,1,2,1,2,1,2,1,2,3,2,96,8,2,1,2,1,2,1,2,1,2,
  	4,2,102,8,2,11,2,12,2,103,1,2,1,2,1,2,1,2,1,2,1,2,1,2,1,2,1,2,1,2,1,2,
  	3,2,117,8,2,1,2,1,2,1,2,1,2,1,2,1,2,1,2,1,2,3,2,127,8,2,1,2,1,2,1,2,1,
  	2,1,2,1,2,1,2,1,2,1,2,3,2,138,8,2,1,2,1,2,3,2,142,8,2,1,2,1,2,3,2,146,
  	8,2,1,2,1,2,1,2,1,2,1,2,1,2,1,2,1,2,1,2,1,2,1,2,1,2,1,2,1,2,1,2,1,2,1,
  	2,1,2,1,2,1,2,5,2,168,8,2,10,2,12,2,171,9,2,1,2,3,2,174,8,2,1,2,1,2,1,
  	2,1,2,1,2,1,2,1,2,1,2,1,2,1,2,1,2,1,2,1,2,1,2,1,2,1,2,1,2,1,2,3,2,194,
  	8,2,1,3,1,3,1,3,1,3,5,3,200,8,3,10,3,12,3,203,9,3,1,4,1,4,1,4,5,4,208,
  	8,4,10,4,12,4,211,9,4,1,5,1,5,1,5,1,5,1,5,3,5,218,8,5,1,5,1,5,1,6,1,6,
  	1,6,1,6,3,6,226,8,6,1,6,1,6,1,7,1,7,1,7,5,7,233,8,7,10,7,12,7,236,9,7,
  	1,8,3,8,239,8,8,1,8,1,8,1,8,1,8,3,8,245,8,8,1,8,1,8,1,8,1,8,1,8,3,8,252,
  	8,8,1,8,1,8,1,8,1,8,3,8,258,8,8,1,8,1,8,1,8,1,8,3,8,264,8,8,1,9,5,9,267,
  	8,9,10,9,12,9,270,9,9,1,10,3,10,273,8,10,1,10,3,10,276,8,10,1,10,1,10,
  	3,10,280,8,10,1,11,1,11,1,11,1,11,1,11,3,11,287,8,11,1,11,1,11,1,11,1,
  	11,1,11,1,11,1,11,3,11,296,8,11,1,11,1,11,1,11,1,11,1,11,1,11,3,11,304,
  	8,11,1,11,1,11,1,11,1,11,1,11,1,11,1,11,1,11,1,11,3,11,315,8,11,1,11,
  	1,11,1,11,3,11,320,8,11,1,11,1,11,1,11,1,11,1,11,1,11,3,11,328,8,11,1,
  	11,1,11,1,11,3,11,333,8,11,1,11,1,11,1,11,1,11,1,11,3,11,340,8,11,1,11,
  	1,11,1,11,3,11,345,8,11,1,11,1,11,1,11,1,11,3,11,351,8,11,1,11,1,11,3,
  	11,355,8,11,1,12,1,12,1,12,1,12,3,12,361,8,12,1,12,3,12,364,8,12,1,13,
  	1,13,1,14,3,14,369,8,14,1,14,1,14,1,14,1,14,3,14,375,8,14,1,14,1,14,1,
  	14,3,14,380,8,14,1,14,1,14,1,15,3,15,385,8,15,1,15,1,15,1,15,1,15,1,15,
  	3,15,392,8,15,1,15,1,15,1,15,3,15,397,8,15,1,15,1,15,3,15,401,8,15,1,
  	15,1,15,1,15,1,16,1,16,1,16,5,16,409,8,16,10,16,12,16,412,9,16,1,17,1,
  	17,3,17,416,8,17,1,17,1,17,1,17,1,18,1,18,1,19,1,19,1,19,1,19,3,19,427,
  	8,19,1,19,1,19,1,19,1,19,3,19,433,8,19,1,19,1,19,1,19,1,19,1,19,3,19,
  	440,8,19,3,19,442,8,19,1,20,1,20,3,20,446,8,20,1,21,1,21,3,21,450,8,21,
  	1,21,1,21,1,22,1,22,1,22,1,22,1,23,1,23,1,23,5,23,461,8,23,10,23,12,23,
  	464,9,23,1,24,1,24,1,24,1,24,1,24,1,24,1,24,1,24,1,24,1,24,1,24,1,24,
  	3,24,478,8,24,3,24,480,8,24,1,25,1,25,5,25,484,8,25,10,25,12,25,487,9,
  	25,1,25,1,25,1,26,1,26,1,26,1,26,1,26,1,26,1,26,1,26,1,26,1,26,1,26,3,
  	26,502,8,26,1,26,1,26,1,26,1,26,1,26,1,26,1,26,1,26,1,26,1,26,1,26,1,
  	26,1,26,1,26,1,26,1,26,1,26,1,26,1,26,1,26,1,26,1,26,1,26,1,26,1,26,1,
  	26,1,26,1,26,1,26,1,26,1,26,1,26,1,26,1,26,1,26,1,26,1,26,1,26,1,26,1,
  	26,1,26,1,26,1,26,1,26,1,26,1,26,1,26,3,26,551,8,26,5,26,553,8,26,10,
  	26,12,26,556,9,26,1,27,1,27,1,27,1,27,1,27,1,27,1,27,1,27,1,27,1,27,1,
  	27,5,27,569,8,27,10,27,12,27,572,9,27,1,27,1,27,1,27,1,27,3,27,578,8,
  	27,1,27,1,27,1,27,3,27,583,8,27,1,27,1,27,1,27,3,27,588,8,27,1,27,1,27,
  	1,27,1,27,1,27,1,27,1,27,1,27,1,27,1,27,1,27,3,27,601,8,27,1,27,1,27,
  	1,27,1,27,1,27,1,27,3,27,609,8,27,1,27,1,27,3,27,613,8,27,1,27,1,27,1,
  	27,3,27,618,8,27,1,27,1,27,1,27,3,27,623,8,27,1,27,3,27,626,8,27,1,27,
  	1,27,1,27,3,27,631,8,27,1,27,1,27,1,27,1,27,3,27,637,8,27,1,27,1,27,1,
  	27,3,27,642,8,27,1,27,1,27,1,27,1,27,5,27,648,8,27,10,27,12,27,651,9,
  	27,1,28,1,28,5,28,655,8,28,10,28,12,28,658,9,28,1,28,1,28,1,29,1,29,1,
  	29,3,29,665,8,29,1,29,1,29,1,30,1,30,1,30,5,30,672,8,30,10,30,12,30,675,
  	9,30,1,31,1,31,1,31,5,31,680,8,31,10,31,12,31,683,9,31,1,31,3,31,686,
  	8,31,1,32,1,32,1,32,1,32,1,33,1,33,1,33,1,33,1,33,1,33,1,33,3,33,699,
  	8,33,1,34,1,34,3,34,703,8,34,1,35,1,35,1,35,1,35,1,35,1,35,1,35,1,35,
  	1,35,3,35,714,8,35,1,35,1,35,1,35,5,35,719,8,35,10,35,12,35,722,9,35,
  	1,35,0,3,52,54,70,36,0,2,4,6,8,10,12,14,16,18,20,22,24,26,28,30,32,34,
  	36,38,40,42,44,46,48,50,52,54,56,58,60,62,64,66,68,70,0,12,1,0,28,30,
  	2,0,97,97,99,99,3,0,10,12,31,32,49,55,3,0,32,32,49,55,96,96,1,0,56,57,
  	4,0,58,58,81,81,86,87,91,91,1,0,88,90,1,0,86,87,1,0,63,65,2,0,76,77,92,
  	93,1,0,74,75,3,0,60,62,66,73,94,94,839,0,75,1,0,0,0,2,80,1,0,0,0,4,193,
  	1,0,0,0,6,195,1,0,0,0,8,204,1,0,0,0,10,212,1,0,0,0,12,221,1,0,0,0,14,
  	229,1,0,0,0,16,263,1,0,0,0,18,268,1,0,0,0,20,279,1,0,0,0,22,354,1,0,0,
  	0,24,356,1,0,0,0,26,365,1,0,0,0,28,368,1,0,0,0,30,384,1,0,0,0,32,405,
  	1,0,0,0,34,415,1,0,0,0,36,420,1,0,0,0,38,441,1,0,0,0,40,445,1,0,0,0,42,
  	449,1,0,0,0,44,453,1,0,0,0,46,457,1,0,0,0,48,479,1,0,0,0,50,481,1,0,0,
  	0,52,501,1,0,0,0,54,625,1,0,0,0,56,652,1,0,0,0,58,661,1,0,0,0,60,668,
  	1,0,0,0,62,676,1,0,0,0,64,687,1,0,0,0,66,698,1,0,0,0,68,702,1,0,0,0,70,
  	713,1,0,0,0,72,74,3,4,2,0,73,72,1,0,0,0,74,77,1,0,0,0,75,73,1,0,0,0,75,
  	76,1,0,0,0,76,78,1,0,0,0,77,75,1,0,0,0,78,79,5,0,0,1,79,1,1,0,0,0,80,
  	85,5,96,0,0,81,82,5,1,0,0,82,84,5,96,0,0,83,81,1,0,0,0,84,87,1,0,0,0,
  	85,83,1,0,0,0,85,86,1,0,0,0,86,3,1,0,0,0,87,85,1,0,0,0,88,194,3,50,25,
  	0,89,194,3,16,8,0,90,194,3,10,5,0,91,194,3,12,6,0,92,194,3,28,14,0,93,
  	194,3,30,15,0,94,96,5,15,0,0,95,94,1,0,0,0,95,96,1,0,0,0,96,97,1,0,0,
  	0,97,98,5,2,0,0,98,101,5,96,0,0,99,100,5,3,0,0,100,102,5,96,0,0,101,99,
  	1,0,0,0,102,103,1,0,0,0,103,101,1,0,0,0,103,104,1,0,0,0,104,105,1,0,0,
  	0,105,106,5,4,0,0,106,107,5,94,0,0,107,108,3,52,26,0,108,109,5,5,0,0,
  	109,194,1,0,0,0,110,111,3,38,19,0,111,112,5,5,0,0,112,194,1,0,0,0,113,
  	194,3,44,22,0,114,116,5,32,0,0,115,117,3,52,26,0,116,115,1,0,0,0,116,
  	117,1,0,0,0,117,118,1,0,0,0,118,194,5,5,0,0,119,120,5,33,0,0,120,121,
  	5,2,0,0,121,122,3,52,26,0,122,123,5,4,0,0,123,126,3,4,2,0,124,125,5,34,
  	0,0,125,127,3,4,2,0,126,124,1,0,0,0,126,127,1,0,0,0,127,194,1,0,0,0,128,
  	129,5,35,0,0,129,130,5,2,0,0,130,131,3,52,26,0,131,132,5,4,0,0,132,133,
  	3,4,2,0,133,194,1,0,0,0,134,135,5,36,0,0,135,137,5,2,0,0,136,138,3,40,
  	20,0,137,136,1,0,0,0,137,138,1,0,0,0,138,139,1,0,0,0,139,141,5,5,0,0,
  	140,142,3,52,26,0,141,140,1,0,0,0,141,142,1,0,0,0,142,143,1,0,0,0,143,
  	145,5,5,0,0,144,146,3,52,26,0,145,144,1,0,0,0,145,146,1,0,0,0,146,147,
  	1,0,0,0,147,148,5,4,0,0,148,194,3,4,2,0,149,150,5,36,0,0,150,151,5,2,
  	0,0,151,152,3,42,21,0,152,153,5,6,0,0,153,154,3,52,26,0,154,155,5,4,0,
  	0,155,156,3,4,2,0,156,194,1,0,0,0,157,158,5,37,0,0,158,194,5,5,0,0,159,
  	160,5,38,0,0,160,194,5,5,0,0,161,162,5,39,0,0,162,163,5,2,0,0,163,164,
  	3,52,26,0,164,165,5,4,0,0,165,169,5,7,0,0,166,168,3,6,3,0,167,166,1,0,
  	0,0,168,171,1,0,0,0,169,167,1,0,0,0,169,170,1,0,0,0,170,173,1,0,0,0,171,
  	169,1,0,0,0,172,174,3,8,4,0,173,172,1,0,0,0,173,174,1,0,0,0,174,175,1,
  	0,0,0,175,176,5,8,0,0,176,194,1,0,0,0,177,178,5,47,0,0,178,179,3,50,25,
  	0,179,180,5,48,0,0,180,181,5,2,0,0,181,182,5,96,0,0,182,183,5,4,0,0,183,
  	184,3,50,25,0,184,194,1,0,0,0,185,186,5,46,0,0,186,187,3,52,26,0,187,
  	188,5,5,0,0,188,194,1,0,0,0,189,190,3,52,26,0,190,191,5,5,0,0,191,194,
  	1,0,0,0,192,194,5,5,0,0,193,88,1,0,0,0,193,89,1,0,0,0,193,90,1,0,0,0,
  	193,91,1,0,0,0,193,92,1,0,0,0,193,93,1,0,0,0,193,95,1,0,0,0,193,110,1,
  	0,0,0,193,113,1,0,0,0,193,114,1,0,0,0,193,119,1,0,0,0,193,128,1,0,0,0,
  	193,134,1,0,0,0,193,149,1,0,0,0,193,157,1,0,0,0,193,159,1,0,0,0,193,161,
  	1,0,0,0,193,177,1,0,0,0,193,185,1,0,0,0,193,189,1,0,0,0,193,192,1,0,0,
  	0,194,5,1,0,0,0,195,196,5,40,0,0,196,197,3,52,26,0,197,201,5,6,0,0,198,
  	200,3,4,2,0,199,198,1,0,0,0,200,203,1,0,0,0,201,199,1,0,0,0,201,202,1,
  	0,0,0,202,7,1,0,0,0,203,201,1,0,0,0,204,205,5,41,0,0,205,209,5,6,0,0,
  	206,208,3,4,2,0,207,206,1,0,0,0,208,211,1,0,0,0,209,207,1,0,0,0,209,210,
  	1,0,0,0,210,9,1,0,0,0,211,209,1,0,0,0,212,213,5,26,0,0,213,214,5,9,0,
  	0,214,215,5,96,0,0,215,217,5,2,0,0,216,218,3,46,23,0,217,216,1,0,0,0,
  	217,218,1,0,0,0,218,219,1,0,0,0,219,220,5,4,0,0,220,11,1,0,0,0,221,222,
  	5,20,0,0,222,223,5,96,0,0,223,225,5,7,0,0,224,226,3,14,7,0,225,224,1,
  	0,0,0,225,226,1,0,0,0,226,227,1,0,0,0,227,228,5,8,0,0,228,13,1,0,0,0,
  	229,234,5,96,0,0,230,231,5,3,0,0,231,233,5,96,0,0,232,230,1,0,0,0,233,
  	236,1,0,0,0,234,232,1,0,0,0,234,235,1,0,0,0,235,15,1,0,0,0,236,234,1,
  	0,0,0,237,239,3,24,12,0,238,237,1,0,0,0,238,239,1,0,0,0,239,240,1,0,0,
  	0,240,241,5,26,0,0,241,244,3,2,1,0,242,243,5,6,0,0,243,245,3,2,1,0,244,
  	242,1,0,0,0,244,245,1,0,0,0,245,246,1,0,0,0,246,247,5,7,0,0,247,248,3,
  	18,9,0,248,249,5,8,0,0,249,264,1,0,0,0,250,252,3,24,12,0,251,250,1,0,
  	0,0,251,252,1,0,0,0,252,253,1,0,0,0,253,254,5,26,0,0,254,257,3,2,1,0,
  	255,256,5,27,0,0,256,258,3,2,1,0,257,255,1,0,0,0,257,258,1,0,0,0,258,
  	259,1,0,0,0,259,260,5,7,0,0,260,261,3,18,9,0,261,262,5,8,0,0,262,264,
  	1,0,0,0,263,238,1,0,0,0,263,251,1,0,0,0,264,17,1,0,0,0,265,267,3,20,10,
  	0,266,265,1,0,0,0,267,270,1,0,0,0,268,266,1,0,0,0,268,269,1,0,0,0,269,
  	19,1,0,0,0,270,268,1,0,0,0,271,273,3,24,12,0,272,271,1,0,0,0,272,273,
  	1,0,0,0,273,275,1,0,0,0,274,276,3,26,13,0,275,274,1,0,0,0,275,276,1,0,
  	0,0,276,277,1,0,0,0,277,280,3,22,11,0,278,280,3,30,15,0,279,272,1,0,0,
  	0,279,278,1,0,0,0,280,21,1,0,0,0,281,282,5,15,0,0,282,283,3,70,35,0,283,
  	286,5,96,0,0,284,285,5,94,0,0,285,287,3,52,26,0,286,284,1,0,0,0,286,287,
  	1,0,0,0,287,288,1,0,0,0,288,289,5,5,0,0,289,355,1,0,0,0,290,291,5,17,
  	0,0,291,292,3,70,35,0,292,295,5,96,0,0,293,294,5,94,0,0,294,296,3,52,
  	26,0,295,293,1,0,0,0,295,296,1,0,0,0,296,297,1,0,0,0,297,298,5,5,0,0,
  	298,355,1,0,0,0,299,300,5,16,0,0,300,303,5,96,0,0,301,302,5,6,0,0,302,
  	304,3,70,35,0,303,301,1,0,0,0,303,304,1,0,0,0,304,305,1,0,0,0,305,306,
  	5,94,0,0,306,307,3,52,26,0,307,308,5,5,0,0,308,355,1,0,0,0,309,310,5,
  	18,0,0,310,311,5,31,0,0,311,312,5,96,0,0,312,314,5,2,0,0,313,315,3,46,
  	23,0,314,313,1,0,0,0,314,315,1,0,0,0,315,316,1,0,0,0,316,319,5,4,0,0,
  	317,318,5,85,0,0,318,320,3,70,35,0,319,317,1,0,0,0,319,320,1,0,0,0,320,
  	321,1,0,0,0,321,355,3,50,25,0,322,323,5,19,0,0,323,324,5,31,0,0,324,325,
  	5,96,0,0,325,327,5,2,0,0,326,328,3,46,23,0,327,326,1,0,0,0,327,328,1,
  	0,0,0,328,329,1,0,0,0,329,332,5,4,0,0,330,331,5,85,0,0,331,333,3,70,35,
  	0,332,330,1,0,0,0,332,333,1,0,0,0,333,334,1,0,0,0,334,355,5,5,0,0,335,
  	336,5,31,0,0,336,337,5,96,0,0,337,339,5,2,0,0,338,340,3,46,23,0,339,338,
  	1,0,0,0,339,340,1,0,0,0,340,341,1,0,0,0,341,344,5,4,0,0,342,343,5,85,
  	0,0,343,345,3,70,35,0,344,342,1,0,0,0,344,345,1,0,0,0,345,346,1,0,0,0,
  	346,355,3,50,25,0,347,348,5,96,0,0,348,350,5,2,0,0,349,351,3,46,23,0,
  	350,349,1,0,0,0,350,351,1,0,0,0,351,352,1,0,0,0,352,353,5,4,0,0,353,355,
  	3,50,25,0,354,281,1,0,0,0,354,290,1,0,0,0,354,299,1,0,0,0,354,309,1,0,
  	0,0,354,322,1,0,0,0,354,335,1,0,0,0,354,347,1,0,0,0,355,23,1,0,0,0,356,
  	357,5,9,0,0,357,363,5,96,0,0,358,360,5,2,0,0,359,361,3,60,30,0,360,359,
  	1,0,0,0,360,361,1,0,0,0,361,362,1,0,0,0,362,364,5,4,0,0,363,358,1,0,0,
  	0,363,364,1,0,0,0,364,25,1,0,0,0,365,366,7,0,0,0,366,27,1,0,0,0,367,369,
  	3,24,12,0,368,367,1,0,0,0,368,369,1,0,0,0,369,370,1,0,0,0,370,371,5,31,
  	0,0,371,372,5,96,0,0,372,374,5,2,0,0,373,375,3,46,23,0,374,373,1,0,0,
  	0,374,375,1,0,0,0,375,376,1,0,0,0,376,379,5,4,0,0,377,378,5,85,0,0,378,
  	380,3,70,35,0,379,377,1,0,0,0,379,380,1,0,0,0,380,381,1,0,0,0,381,382,
  	3,50,25,0,382,29,1,0,0,0,383,385,3,24,12,0,384,383,1,0,0,0,384,385,1,
  	0,0,0,385,386,1,0,0,0,386,387,5,23,0,0,387,388,5,31,0,0,388,389,5,96,
  	0,0,389,391,5,2,0,0,390,392,3,46,23,0,391,390,1,0,0,0,391,392,1,0,0,0,
  	392,393,1,0,0,0,393,396,5,4,0,0,394,395,5,85,0,0,395,397,3,70,35,0,396,
  	394,1,0,0,0,396,397,1,0,0,0,397,398,1,0,0,0,398,400,5,2,0,0,399,401,3,
  	32,16,0,400,399,1,0,0,0,400,401,1,0,0,0,401,402,1,0,0,0,402,403,5,4,0,
  	0,403,404,5,5,0,0,404,31,1,0,0,0,405,410,3,34,17,0,406,407,5,3,0,0,407,
  	409,3,34,17,0,408,406,1,0,0,0,409,412,1,0,0,0,410,408,1,0,0,0,410,411,
  	1,0,0,0,411,33,1,0,0,0,412,410,1,0,0,0,413,416,5,96,0,0,414,416,3,36,
  	18,0,415,413,1,0,0,0,415,414,1,0,0,0,416,417,1,0,0,0,417,418,5,94,0,0,
  	418,419,7,1,0,0,419,35,1,0,0,0,420,421,7,2,0,0,421,37,1,0,0,0,422,423,
  	3,70,35,0,423,426,5,96,0,0,424,425,5,94,0,0,425,427,3,52,26,0,426,424,
  	1,0,0,0,426,427,1,0,0,0,427,442,1,0,0,0,428,429,5,15,0,0,429,432,5,96,
  	0,0,430,431,5,94,0,0,431,433,3,52,26,0,432,430,1,0,0,0,432,433,1,0,0,
  	0,433,442,1,0,0,0,434,435,5,96,0,0,435,436,5,6,0,0,436,439,3,70,35,0,
  	437,438,5,94,0,0,438,440,3,52,26,0,439,437,1,0,0,0,439,440,1,0,0,0,440,
  	442,1,0,0,0,441,422,1,0,0,0,441,428,1,0,0,0,441,434,1,0,0,0,442,39,1,
  	0,0,0,443,446,3,38,19,0,444,446,3,52,26,0,445,443,1,0,0,0,445,444,1,0,
  	0,0,446,41,1,0,0,0,447,450,3,70,35,0,448,450,5,15,0,0,449,447,1,0,0,0,
  	449,448,1,0,0,0,449,450,1,0,0,0,450,451,1,0,0,0,451,452,5,96,0,0,452,
  	43,1,0,0,0,453,454,5,24,0,0,454,455,5,99,0,0,455,456,5,5,0,0,456,45,1,
  	0,0,0,457,462,3,48,24,0,458,459,5,3,0,0,459,461,3,48,24,0,460,458,1,0,
  	0,0,461,464,1,0,0,0,462,460,1,0,0,0,462,463,1,0,0,0,463,47,1,0,0,0,464,
  	462,1,0,0,0,465,466,3,70,35,0,466,467,5,95,0,0,467,468,5,96,0,0,468,480,
  	1,0,0,0,469,470,5,95,0,0,470,480,5,96,0,0,471,472,3,70,35,0,472,473,5,
  	96,0,0,473,480,1,0,0,0,474,477,7,3,0,0,475,476,5,6,0,0,476,478,3,70,35,
  	0,477,475,1,0,0,0,477,478,1,0,0,0,478,480,1,0,0,0,479,465,1,0,0,0,479,
  	469,1,0,0,0,479,471,1,0,0,0,479,474,1,0,0,0,480,49,1,0,0,0,481,485,5,
  	7,0,0,482,484,3,4,2,0,483,482,1,0,0,0,484,487,1,0,0,0,485,483,1,0,0,0,
  	485,486,1,0,0,0,486,488,1,0,0,0,487,485,1,0,0,0,488,489,5,8,0,0,489,51,
  	1,0,0,0,490,491,6,26,-1,0,491,492,5,2,0,0,492,493,3,70,35,0,493,494,5,
  	4,0,0,494,495,3,52,26,19,495,502,1,0,0,0,496,497,7,4,0,0,497,502,3,52,
  	26,15,498,499,7,5,0,0,499,502,3,52,26,14,500,502,3,54,27,0,501,490,1,
  	0,0,0,501,496,1,0,0,0,501,498,1,0,0,0,501,500,1,0,0,0,502,554,1,0,0,0,
  	503,504,10,16,0,0,504,505,5,80,0,0,505,553,3,52,26,16,506,507,10,12,0,
  	0,507,508,7,6,0,0,508,553,3,52,26,13,509,510,10,11,0,0,510,511,7,7,0,
  	0,511,553,3,52,26,12,512,513,10,10,0,0,513,514,7,8,0,0,514,553,3,52,26,
  	11,515,516,10,9,0,0,516,517,7,9,0,0,517,553,3,52,26,10,518,519,10,8,0,
  	0,519,520,7,10,0,0,520,553,3,52,26,9,521,522,10,7,0,0,522,523,5,82,0,
  	0,523,553,3,52,26,8,524,525,10,6,0,0,525,526,5,84,0,0,526,553,3,52,26,
  	7,527,528,10,5,0,0,528,529,5,83,0,0,529,553,3,52,26,6,530,531,10,4,0,
  	0,531,532,5,78,0,0,532,553,3,52,26,5,533,534,10,3,0,0,534,535,5,79,0,
  	0,535,553,3,52,26,4,536,537,10,2,0,0,537,538,7,11,0,0,538,553,3,52,26,
  	2,539,540,10,18,0,0,540,541,5,13,0,0,541,542,3,52,26,0,542,543,5,14,0,
  	0,543,553,1,0,0,0,544,545,10,17,0,0,545,553,7,4,0,0,546,547,10,13,0,0,
  	547,550,5,21,0,0,548,551,3,2,1,0,549,551,3,70,35,0,550,548,1,0,0,0,550,
  	549,1,0,0,0,551,553,1,0,0,0,552,503,1,0,0,0,552,506,1,0,0,0,552,509,1,
  	0,0,0,552,512,1,0,0,0,552,515,1,0,0,0,552,518,1,0,0,0,552,521,1,0,0,0,
  	552,524,1,0,0,0,552,527,1,0,0,0,552,530,1,0,0,0,552,533,1,0,0,0,552,536,
  	1,0,0,0,552,539,1,0,0,0,552,544,1,0,0,0,552,546,1,0,0,0,553,556,1,0,0,
  	0,554,552,1,0,0,0,554,555,1,0,0,0,555,53,1,0,0,0,556,554,1,0,0,0,557,
  	558,6,27,-1,0,558,559,5,2,0,0,559,560,3,52,26,0,560,561,5,4,0,0,561,626,
  	1,0,0,0,562,563,5,2,0,0,563,564,3,52,26,0,564,565,5,3,0,0,565,570,3,52,
  	26,0,566,567,5,3,0,0,567,569,3,52,26,0,568,566,1,0,0,0,569,572,1,0,0,
  	0,570,568,1,0,0,0,570,571,1,0,0,0,571,573,1,0,0,0,572,570,1,0,0,0,573,
  	574,5,4,0,0,574,626,1,0,0,0,575,577,5,13,0,0,576,578,3,60,30,0,577,576,
  	1,0,0,0,577,578,1,0,0,0,578,579,1,0,0,0,579,626,5,14,0,0,580,582,5,7,
  	0,0,581,583,3,62,31,0,582,581,1,0,0,0,582,583,1,0,0,0,583,584,1,0,0,0,
  	584,626,5,8,0,0,585,587,5,7,0,0,586,588,3,60,30,0,587,586,1,0,0,0,587,
  	588,1,0,0,0,588,589,1,0,0,0,589,626,5,8,0,0,590,626,5,97,0,0,591,626,
  	5,98,0,0,592,626,5,99,0,0,593,626,5,43,0,0,594,626,5,44,0,0,595,626,5,
  	45,0,0,596,626,5,96,0,0,597,598,5,22,0,0,598,600,5,2,0,0,599,601,3,60,
  	30,0,600,599,1,0,0,0,600,601,1,0,0,0,601,602,1,0,0,0,602,626,5,4,0,0,
  	603,626,3,58,29,0,604,605,5,42,0,0,605,606,3,2,1,0,606,608,5,2,0,0,607,
  	609,3,60,30,0,608,607,1,0,0,0,608,609,1,0,0,0,609,610,1,0,0,0,610,612,
  	5,4,0,0,611,613,3,56,28,0,612,611,1,0,0,0,612,613,1,0,0,0,613,626,1,0,
  	0,0,614,615,5,31,0,0,615,617,5,2,0,0,616,618,3,46,23,0,617,616,1,0,0,
  	0,617,618,1,0,0,0,618,619,1,0,0,0,619,622,5,4,0,0,620,621,5,85,0,0,621,
  	623,3,70,35,0,622,620,1,0,0,0,622,623,1,0,0,0,623,624,1,0,0,0,624,626,
  	3,50,25,0,625,557,1,0,0,0,625,562,1,0,0,0,625,575,1,0,0,0,625,580,1,0,
  	0,0,625,585,1,0,0,0,625,590,1,0,0,0,625,591,1,0,0,0,625,592,1,0,0,0,625,
  	593,1,0,0,0,625,594,1,0,0,0,625,595,1,0,0,0,625,596,1,0,0,0,625,597,1,
  	0,0,0,625,603,1,0,0,0,625,604,1,0,0,0,625,614,1,0,0,0,626,649,1,0,0,0,
  	627,628,10,5,0,0,628,630,5,2,0,0,629,631,3,60,30,0,630,629,1,0,0,0,630,
  	631,1,0,0,0,631,632,1,0,0,0,632,648,5,4,0,0,633,634,10,4,0,0,634,636,
  	5,59,0,0,635,637,3,68,34,0,636,635,1,0,0,0,636,637,1,0,0,0,637,638,1,
  	0,0,0,638,639,5,63,0,0,639,641,5,2,0,0,640,642,3,60,30,0,641,640,1,0,
  	0,0,641,642,1,0,0,0,642,643,1,0,0,0,643,648,5,4,0,0,644,645,10,3,0,0,
  	645,646,5,1,0,0,646,648,5,96,0,0,647,627,1,0,0,0,647,633,1,0,0,0,647,
  	644,1,0,0,0,648,651,1,0,0,0,649,647,1,0,0,0,649,650,1,0,0,0,650,55,1,
  	0,0,0,651,649,1,0,0,0,652,656,5,7,0,0,653,655,3,20,10,0,654,653,1,0,0,
  	0,655,658,1,0,0,0,656,654,1,0,0,0,656,657,1,0,0,0,657,659,1,0,0,0,658,
  	656,1,0,0,0,659,660,5,8,0,0,660,57,1,0,0,0,661,662,5,25,0,0,662,664,5,
  	2,0,0,663,665,3,60,30,0,664,663,1,0,0,0,664,665,1,0,0,0,665,666,1,0,0,
  	0,666,667,5,4,0,0,667,59,1,0,0,0,668,673,3,52,26,0,669,670,5,3,0,0,670,
  	672,3,52,26,0,671,669,1,0,0,0,672,675,1,0,0,0,673,671,1,0,0,0,673,674,
  	1,0,0,0,674,61,1,0,0,0,675,673,1,0,0,0,676,681,3,64,32,0,677,678,5,3,
  	0,0,678,680,3,64,32,0,679,677,1,0,0,0,680,683,1,0,0,0,681,679,1,0,0,0,
  	681,682,1,0,0,0,682,685,1,0,0,0,683,681,1,0,0,0,684,686,5,3,0,0,685,684,
  	1,0,0,0,685,686,1,0,0,0,686,63,1,0,0,0,687,688,3,66,33,0,688,689,5,6,
  	0,0,689,690,3,52,26,0,690,65,1,0,0,0,691,699,5,99,0,0,692,699,5,96,0,
  	0,693,699,5,97,0,0,694,695,5,2,0,0,695,696,3,52,26,0,696,697,5,4,0,0,
  	697,699,1,0,0,0,698,691,1,0,0,0,698,692,1,0,0,0,698,693,1,0,0,0,698,694,
  	1,0,0,0,699,67,1,0,0,0,700,703,3,62,31,0,701,703,3,60,30,0,702,700,1,
  	0,0,0,702,701,1,0,0,0,703,69,1,0,0,0,704,705,6,35,-1,0,705,714,5,49,0,
  	0,706,714,5,50,0,0,707,714,5,51,0,0,708,714,5,52,0,0,709,714,5,53,0,0,
  	710,714,5,54,0,0,711,714,5,55,0,0,712,714,3,2,1,0,713,704,1,0,0,0,713,
  	706,1,0,0,0,713,707,1,0,0,0,713,708,1,0,0,0,713,709,1,0,0,0,713,710,1,
  	0,0,0,713,711,1,0,0,0,713,712,1,0,0,0,714,720,1,0,0,0,715,716,10,1,0,
  	0,716,717,5,13,0,0,717,719,5,14,0,0,718,715,1,0,0,0,719,722,1,0,0,0,720,
  	718,1,0,0,0,720,721,1,0,0,0,721,71,1,0,0,0,722,720,1,0,0,0,86,75,85,95,
  	103,116,126,137,141,145,169,173,193,201,209,217,225,234,238,244,251,257,
  	263,268,272,275,279,286,295,303,314,319,327,332,339,344,350,354,360,363,
  	368,374,379,384,391,396,400,410,415,426,432,439,441,445,449,462,477,479,
  	485,501,550,552,554,570,577,582,587,600,608,612,617,622,625,630,636,641,
  	647,649,656,664,673,681,685,698,702,713,720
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
    setState(75);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while ((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & 576175959595590308) != 0) || ((((_la - 81) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 81)) & 492641) != 0)) {
      setState(72);
      statement();
      setState(77);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
    setState(78);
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
    setState(80);
    match(TzdLangParser::IDENTIFIER);
    setState(85);
    _errHandler->sync(this);
    alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 1, _ctx);
    while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER) {
      if (alt == 1) {
        setState(81);
        match(TzdLangParser::T__0);
        setState(82);
        match(TzdLangParser::IDENTIFIER); 
      }
      setState(87);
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
    setState(193);
    _errHandler->sync(this);
    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 11, _ctx)) {
    case 1: {
      _localctx = _tracker.createInstance<TzdLangParser::BlockStmtContext>(_localctx);
      enterOuterAlt(_localctx, 1);
      setState(88);
      block();
      break;
    }

    case 2: {
      _localctx = _tracker.createInstance<TzdLangParser::ClassDeclStmtContext>(_localctx);
      enterOuterAlt(_localctx, 2);
      setState(89);
      classDeclaration();
      break;
    }

    case 3: {
      _localctx = _tracker.createInstance<TzdLangParser::AnnotationDeclStmtContext>(_localctx);
      enterOuterAlt(_localctx, 3);
      setState(90);
      annotationDeclaration();
      break;
    }

    case 4: {
      _localctx = _tracker.createInstance<TzdLangParser::EnumDeclStmtContext>(_localctx);
      enterOuterAlt(_localctx, 4);
      setState(91);
      enumDeclaration();
      break;
    }

    case 5: {
      _localctx = _tracker.createInstance<TzdLangParser::FunDeclStmtContext>(_localctx);
      enterOuterAlt(_localctx, 5);
      setState(92);
      functionDeclaration();
      break;
    }

    case 6: {
      _localctx = _tracker.createInstance<TzdLangParser::NativeFunDeclStmtContext>(_localctx);
      enterOuterAlt(_localctx, 6);
      setState(93);
      nativeFunctionDeclaration();
      break;
    }

    case 7: {
      _localctx = _tracker.createInstance<TzdLangParser::TupleUnpackStmtContext>(_localctx);
      enterOuterAlt(_localctx, 7);
      setState(95);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if (_la == TzdLangParser::KW_VAR) {
        setState(94);
        match(TzdLangParser::KW_VAR);
      }
      setState(97);
      match(TzdLangParser::T__1);
      setState(98);
      match(TzdLangParser::IDENTIFIER);
      setState(101); 
      _errHandler->sync(this);
      _la = _input->LA(1);
      do {
        setState(99);
        match(TzdLangParser::T__2);
        setState(100);
        match(TzdLangParser::IDENTIFIER);
        setState(103); 
        _errHandler->sync(this);
        _la = _input->LA(1);
      } while (_la == TzdLangParser::T__2);
      setState(105);
      match(TzdLangParser::T__3);
      setState(106);
      match(TzdLangParser::ASSIGN);
      setState(107);
      expression(0);
      setState(108);
      match(TzdLangParser::T__4);
      break;
    }

    case 8: {
      _localctx = _tracker.createInstance<TzdLangParser::VarDeclStmtContext>(_localctx);
      enterOuterAlt(_localctx, 8);
      setState(110);
      variableDeclaration();
      setState(111);
      match(TzdLangParser::T__4);
      break;
    }

    case 9: {
      _localctx = _tracker.createInstance<TzdLangParser::ImportStmtContext>(_localctx);
      enterOuterAlt(_localctx, 9);
      setState(113);
      importStatement();
      break;
    }

    case 10: {
      _localctx = _tracker.createInstance<TzdLangParser::ReturnStmtContext>(_localctx);
      enterOuterAlt(_localctx, 10);
      setState(114);
      match(TzdLangParser::KW_RET);
      setState(116);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if ((((_la & ~ 0x3fULL) == 0) &&
        ((1ULL << _la) & 504469131148402820) != 0) || ((((_la - 81) & ~ 0x3fULL) == 0) &&
        ((1ULL << (_la - 81)) & 492641) != 0)) {
        setState(115);
        expression(0);
      }
      setState(118);
      match(TzdLangParser::T__4);
      break;
    }

    case 11: {
      _localctx = _tracker.createInstance<TzdLangParser::IfStmtContext>(_localctx);
      enterOuterAlt(_localctx, 11);
      setState(119);
      match(TzdLangParser::KW_IF);
      setState(120);
      match(TzdLangParser::T__1);
      setState(121);
      expression(0);
      setState(122);
      match(TzdLangParser::T__3);
      setState(123);
      statement();
      setState(126);
      _errHandler->sync(this);

      switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 5, _ctx)) {
      case 1: {
        setState(124);
        match(TzdLangParser::KW_ELSE);
        setState(125);
        statement();
        break;
      }

      default:
        break;
      }
      break;
    }

    case 12: {
      _localctx = _tracker.createInstance<TzdLangParser::WhileStmtContext>(_localctx);
      enterOuterAlt(_localctx, 12);
      setState(128);
      match(TzdLangParser::KW_WHILE);
      setState(129);
      match(TzdLangParser::T__1);
      setState(130);
      expression(0);
      setState(131);
      match(TzdLangParser::T__3);
      setState(132);
      statement();
      break;
    }

    case 13: {
      _localctx = _tracker.createInstance<TzdLangParser::ForStmtContext>(_localctx);
      enterOuterAlt(_localctx, 13);
      setState(134);
      match(TzdLangParser::KW_FOR);
      setState(135);
      match(TzdLangParser::T__1);
      setState(137);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if ((((_la & ~ 0x3fULL) == 0) &&
        ((1ULL << _la) & 575963775232942212) != 0) || ((((_la - 81) & ~ 0x3fULL) == 0) &&
        ((1ULL << (_la - 81)) & 492641) != 0)) {
        setState(136);
        forInit();
      }
      setState(139);
      match(TzdLangParser::T__4);
      setState(141);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if ((((_la & ~ 0x3fULL) == 0) &&
        ((1ULL << _la) & 504469131148402820) != 0) || ((((_la - 81) & ~ 0x3fULL) == 0) &&
        ((1ULL << (_la - 81)) & 492641) != 0)) {
        setState(140);
        antlrcpp::downCast<ForStmtContext *>(_localctx)->cond = expression(0);
      }
      setState(143);
      match(TzdLangParser::T__4);
      setState(145);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if ((((_la & ~ 0x3fULL) == 0) &&
        ((1ULL << _la) & 504469131148402820) != 0) || ((((_la - 81) & ~ 0x3fULL) == 0) &&
        ((1ULL << (_la - 81)) & 492641) != 0)) {
        setState(144);
        antlrcpp::downCast<ForStmtContext *>(_localctx)->step = expression(0);
      }
      setState(147);
      match(TzdLangParser::T__3);
      setState(148);
      statement();
      break;
    }

    case 14: {
      _localctx = _tracker.createInstance<TzdLangParser::ForEachStmtContext>(_localctx);
      enterOuterAlt(_localctx, 14);
      setState(149);
      match(TzdLangParser::KW_FOR);
      setState(150);
      match(TzdLangParser::T__1);
      setState(151);
      forEachInit();
      setState(152);
      match(TzdLangParser::T__5);
      setState(153);
      expression(0);
      setState(154);
      match(TzdLangParser::T__3);
      setState(155);
      statement();
      break;
    }

    case 15: {
      _localctx = _tracker.createInstance<TzdLangParser::BreakStmtContext>(_localctx);
      enterOuterAlt(_localctx, 15);
      setState(157);
      match(TzdLangParser::KW_BREAK);
      setState(158);
      match(TzdLangParser::T__4);
      break;
    }

    case 16: {
      _localctx = _tracker.createInstance<TzdLangParser::ContinueStmtContext>(_localctx);
      enterOuterAlt(_localctx, 16);
      setState(159);
      match(TzdLangParser::KW_CONTINUE);
      setState(160);
      match(TzdLangParser::T__4);
      break;
    }

    case 17: {
      _localctx = _tracker.createInstance<TzdLangParser::SwitchStmtContext>(_localctx);
      enterOuterAlt(_localctx, 17);
      setState(161);
      match(TzdLangParser::KW_SWITCH);
      setState(162);
      match(TzdLangParser::T__1);
      setState(163);
      expression(0);
      setState(164);
      match(TzdLangParser::T__3);
      setState(165);
      match(TzdLangParser::T__6);
      setState(169);
      _errHandler->sync(this);
      _la = _input->LA(1);
      while (_la == TzdLangParser::KW_CASE) {
        setState(166);
        switchCase();
        setState(171);
        _errHandler->sync(this);
        _la = _input->LA(1);
      }
      setState(173);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if (_la == TzdLangParser::KW_DEFAULT) {
        setState(172);
        switchDefault();
      }
      setState(175);
      match(TzdLangParser::T__7);
      break;
    }

    case 18: {
      _localctx = _tracker.createInstance<TzdLangParser::TryCatchStmtContext>(_localctx);
      enterOuterAlt(_localctx, 18);
      setState(177);
      match(TzdLangParser::KW_TRY);
      setState(178);
      block();
      setState(179);
      match(TzdLangParser::KW_CATCH);
      setState(180);
      match(TzdLangParser::T__1);
      setState(181);
      match(TzdLangParser::IDENTIFIER);
      setState(182);
      match(TzdLangParser::T__3);
      setState(183);
      block();
      break;
    }

    case 19: {
      _localctx = _tracker.createInstance<TzdLangParser::ThrowStmtContext>(_localctx);
      enterOuterAlt(_localctx, 19);
      setState(185);
      match(TzdLangParser::KW_THROW);
      setState(186);
      expression(0);
      setState(187);
      match(TzdLangParser::T__4);
      break;
    }

    case 20: {
      _localctx = _tracker.createInstance<TzdLangParser::ExprStmtContext>(_localctx);
      enterOuterAlt(_localctx, 20);
      setState(189);
      expression(0);
      setState(190);
      match(TzdLangParser::T__4);
      break;
    }

    case 21: {
      _localctx = _tracker.createInstance<TzdLangParser::EmptyStmtContext>(_localctx);
      enterOuterAlt(_localctx, 21);
      setState(192);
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
    setState(195);
    match(TzdLangParser::KW_CASE);
    setState(196);
    expression(0);
    setState(197);
    match(TzdLangParser::T__5);
    setState(201);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while ((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & 576175959595590308) != 0) || ((((_la - 81) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 81)) & 492641) != 0)) {
      setState(198);
      statement();
      setState(203);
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
    setState(204);
    match(TzdLangParser::KW_DEFAULT);
    setState(205);
    match(TzdLangParser::T__5);
    setState(209);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while ((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & 576175959595590308) != 0) || ((((_la - 81) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 81)) & 492641) != 0)) {
      setState(206);
      statement();
      setState(211);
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
    setState(212);
    match(TzdLangParser::KW_CLASS);
    setState(213);
    match(TzdLangParser::T__8);
    setState(214);
    match(TzdLangParser::IDENTIFIER);
    setState(215);
    match(TzdLangParser::T__1);
    setState(217);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if ((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & 71494648379473920) != 0) || _la == TzdLangParser::ELLIPSIS

    || _la == TzdLangParser::IDENTIFIER) {
      setState(216);
      paramList();
    }
    setState(219);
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
    setState(221);
    match(TzdLangParser::KW_ENUM);
    setState(222);
    match(TzdLangParser::IDENTIFIER);
    setState(223);
    match(TzdLangParser::T__6);
    setState(225);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == TzdLangParser::IDENTIFIER) {
      setState(224);
      enumList();
    }
    setState(227);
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
    setState(229);
    match(TzdLangParser::IDENTIFIER);
    setState(234);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == TzdLangParser::T__2) {
      setState(230);
      match(TzdLangParser::T__2);
      setState(231);
      match(TzdLangParser::IDENTIFIER);
      setState(236);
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
    setState(263);
    _errHandler->sync(this);
    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 21, _ctx)) {
    case 1: {
      enterOuterAlt(_localctx, 1);
      setState(238);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if (_la == TzdLangParser::T__8) {
        setState(237);
        annotationUsage();
      }
      setState(240);
      match(TzdLangParser::KW_CLASS);
      setState(241);
      qualifiedName();
      setState(244);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if (_la == TzdLangParser::T__5) {
        setState(242);
        match(TzdLangParser::T__5);
        setState(243);
        qualifiedName();
      }
      setState(246);
      match(TzdLangParser::T__6);
      setState(247);
      classBody();
      setState(248);
      match(TzdLangParser::T__7);
      break;
    }

    case 2: {
      enterOuterAlt(_localctx, 2);
      setState(251);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if (_la == TzdLangParser::T__8) {
        setState(250);
        annotationUsage();
      }
      setState(253);
      match(TzdLangParser::KW_CLASS);
      setState(254);
      qualifiedName();
      setState(257);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if (_la == TzdLangParser::KW_EXTENDS) {
        setState(255);
        match(TzdLangParser::KW_EXTENDS);
        setState(256);
        qualifiedName();
      }
      setState(259);
      match(TzdLangParser::T__6);
      setState(260);
      classBody();
      setState(261);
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
    setState(268);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while ((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & 4035936768) != 0) || _la == TzdLangParser::IDENTIFIER) {
      setState(265);
      classMember();
      setState(270);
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
    setState(279);
    _errHandler->sync(this);
    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 25, _ctx)) {
    case 1: {
      enterOuterAlt(_localctx, 1);
      setState(272);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if (_la == TzdLangParser::T__8) {
        setState(271);
        annotationUsage();
      }
      setState(275);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if ((((_la & ~ 0x3fULL) == 0) &&
        ((1ULL << _la) & 1879048192) != 0)) {
        setState(274);
        accessModifier();
      }
      setState(277);
      memberDecl();
      break;
    }

    case 2: {
      enterOuterAlt(_localctx, 2);
      setState(278);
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
    setState(354);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case TzdLangParser::KW_VAR: {
        _localctx = _tracker.createInstance<TzdLangParser::FieldVarDeclContext>(_localctx);
        enterOuterAlt(_localctx, 1);
        setState(281);
        match(TzdLangParser::KW_VAR);
        setState(282);
        typeType(0);
        setState(283);
        match(TzdLangParser::IDENTIFIER);
        setState(286);
        _errHandler->sync(this);

        _la = _input->LA(1);
        if (_la == TzdLangParser::ASSIGN) {
          setState(284);
          match(TzdLangParser::ASSIGN);
          setState(285);
          expression(0);
        }
        setState(288);
        match(TzdLangParser::T__4);
        break;
      }

      case TzdLangParser::KW_LET: {
        _localctx = _tracker.createInstance<TzdLangParser::FieldLetDeclContext>(_localctx);
        enterOuterAlt(_localctx, 2);
        setState(290);
        match(TzdLangParser::KW_LET);
        setState(291);
        typeType(0);
        setState(292);
        match(TzdLangParser::IDENTIFIER);
        setState(295);
        _errHandler->sync(this);

        _la = _input->LA(1);
        if (_la == TzdLangParser::ASSIGN) {
          setState(293);
          match(TzdLangParser::ASSIGN);
          setState(294);
          expression(0);
        }
        setState(297);
        match(TzdLangParser::T__4);
        break;
      }

      case TzdLangParser::KW_CONST: {
        _localctx = _tracker.createInstance<TzdLangParser::FieldConstDeclContext>(_localctx);
        enterOuterAlt(_localctx, 3);
        setState(299);
        match(TzdLangParser::KW_CONST);
        setState(300);
        match(TzdLangParser::IDENTIFIER);
        setState(303);
        _errHandler->sync(this);

        _la = _input->LA(1);
        if (_la == TzdLangParser::T__5) {
          setState(301);
          match(TzdLangParser::T__5);
          setState(302);
          typeType(0);
        }
        setState(305);
        match(TzdLangParser::ASSIGN);
        setState(306);
        expression(0);
        setState(307);
        match(TzdLangParser::T__4);
        break;
      }

      case TzdLangParser::KW_STATIC: {
        _localctx = _tracker.createInstance<TzdLangParser::MethodStaticDeclContext>(_localctx);
        enterOuterAlt(_localctx, 4);
        setState(309);
        match(TzdLangParser::KW_STATIC);
        setState(310);
        match(TzdLangParser::KW_FUN);
        setState(311);
        match(TzdLangParser::IDENTIFIER);
        setState(312);
        match(TzdLangParser::T__1);
        setState(314);
        _errHandler->sync(this);

        _la = _input->LA(1);
        if ((((_la & ~ 0x3fULL) == 0) &&
          ((1ULL << _la) & 71494648379473920) != 0) || _la == TzdLangParser::ELLIPSIS

        || _la == TzdLangParser::IDENTIFIER) {
          setState(313);
          paramList();
        }
        setState(316);
        match(TzdLangParser::T__3);
        setState(319);
        _errHandler->sync(this);

        _la = _input->LA(1);
        if (_la == TzdLangParser::ARROW) {
          setState(317);
          match(TzdLangParser::ARROW);
          setState(318);
          typeType(0);
        }
        setState(321);
        block();
        break;
      }

      case TzdLangParser::KW_ABSTRACT: {
        _localctx = _tracker.createInstance<TzdLangParser::MethodAbstractDeclContext>(_localctx);
        enterOuterAlt(_localctx, 5);
        setState(322);
        match(TzdLangParser::KW_ABSTRACT);
        setState(323);
        match(TzdLangParser::KW_FUN);
        setState(324);
        match(TzdLangParser::IDENTIFIER);
        setState(325);
        match(TzdLangParser::T__1);
        setState(327);
        _errHandler->sync(this);

        _la = _input->LA(1);
        if ((((_la & ~ 0x3fULL) == 0) &&
          ((1ULL << _la) & 71494648379473920) != 0) || _la == TzdLangParser::ELLIPSIS

        || _la == TzdLangParser::IDENTIFIER) {
          setState(326);
          paramList();
        }
        setState(329);
        match(TzdLangParser::T__3);
        setState(332);
        _errHandler->sync(this);

        _la = _input->LA(1);
        if (_la == TzdLangParser::ARROW) {
          setState(330);
          match(TzdLangParser::ARROW);
          setState(331);
          typeType(0);
        }
        setState(334);
        match(TzdLangParser::T__4);
        break;
      }

      case TzdLangParser::KW_FUN: {
        _localctx = _tracker.createInstance<TzdLangParser::MethodDeclContext>(_localctx);
        enterOuterAlt(_localctx, 6);
        setState(335);
        match(TzdLangParser::KW_FUN);
        setState(336);
        match(TzdLangParser::IDENTIFIER);
        setState(337);
        match(TzdLangParser::T__1);
        setState(339);
        _errHandler->sync(this);

        _la = _input->LA(1);
        if ((((_la & ~ 0x3fULL) == 0) &&
          ((1ULL << _la) & 71494648379473920) != 0) || _la == TzdLangParser::ELLIPSIS

        || _la == TzdLangParser::IDENTIFIER) {
          setState(338);
          paramList();
        }
        setState(341);
        match(TzdLangParser::T__3);
        setState(344);
        _errHandler->sync(this);

        _la = _input->LA(1);
        if (_la == TzdLangParser::ARROW) {
          setState(342);
          match(TzdLangParser::ARROW);
          setState(343);
          typeType(0);
        }
        setState(346);
        block();
        break;
      }

      case TzdLangParser::IDENTIFIER: {
        _localctx = _tracker.createInstance<TzdLangParser::ConstructorDeclContext>(_localctx);
        enterOuterAlt(_localctx, 7);
        setState(347);
        match(TzdLangParser::IDENTIFIER);
        setState(348);
        match(TzdLangParser::T__1);
        setState(350);
        _errHandler->sync(this);

        _la = _input->LA(1);
        if ((((_la & ~ 0x3fULL) == 0) &&
          ((1ULL << _la) & 71494648379473920) != 0) || _la == TzdLangParser::ELLIPSIS

        || _la == TzdLangParser::IDENTIFIER) {
          setState(349);
          paramList();
        }
        setState(352);
        match(TzdLangParser::T__3);
        setState(353);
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
    setState(356);
    match(TzdLangParser::T__8);
    setState(357);
    match(TzdLangParser::IDENTIFIER);
    setState(363);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == TzdLangParser::T__1) {
      setState(358);
      match(TzdLangParser::T__1);
      setState(360);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if ((((_la & ~ 0x3fULL) == 0) &&
        ((1ULL << _la) & 504469131148402820) != 0) || ((((_la - 81) & ~ 0x3fULL) == 0) &&
        ((1ULL << (_la - 81)) & 492641) != 0)) {
        setState(359);
        exprList();
      }
      setState(362);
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
    setState(365);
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
    setState(368);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == TzdLangParser::T__8) {
      setState(367);
      annotationUsage();
    }
    setState(370);
    match(TzdLangParser::KW_FUN);
    setState(371);
    match(TzdLangParser::IDENTIFIER);
    setState(372);
    match(TzdLangParser::T__1);
    setState(374);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if ((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & 71494648379473920) != 0) || _la == TzdLangParser::ELLIPSIS

    || _la == TzdLangParser::IDENTIFIER) {
      setState(373);
      paramList();
    }
    setState(376);
    match(TzdLangParser::T__3);
    setState(379);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == TzdLangParser::ARROW) {
      setState(377);
      match(TzdLangParser::ARROW);
      setState(378);
      typeType(0);
    }
    setState(381);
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
    setState(384);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == TzdLangParser::T__8) {
      setState(383);
      annotationUsage();
    }
    setState(386);
    match(TzdLangParser::KW_NATIVE);
    setState(387);
    match(TzdLangParser::KW_FUN);
    setState(388);
    match(TzdLangParser::IDENTIFIER);
    setState(389);
    match(TzdLangParser::T__1);
    setState(391);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if ((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & 71494648379473920) != 0) || _la == TzdLangParser::ELLIPSIS

    || _la == TzdLangParser::IDENTIFIER) {
      setState(390);
      paramList();
    }
    setState(393);
    match(TzdLangParser::T__3);
    setState(396);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == TzdLangParser::ARROW) {
      setState(394);
      match(TzdLangParser::ARROW);
      setState(395);
      typeType(0);
    }
    setState(398);
    match(TzdLangParser::T__1);
    setState(400);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if ((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & 71494650526964736) != 0) || _la == TzdLangParser::IDENTIFIER) {
      setState(399);
      nativeAttrList();
    }
    setState(402);
    match(TzdLangParser::T__3);
    setState(403);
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
    setState(405);
    nativeAttr();
    setState(410);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == TzdLangParser::T__2) {
      setState(406);
      match(TzdLangParser::T__2);
      setState(407);
      nativeAttr();
      setState(412);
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
    setState(415);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case TzdLangParser::IDENTIFIER: {
        setState(413);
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
        setState(414);
        nativePropKey();
        break;
      }

    default:
      throw NoViableAltException(this);
    }
    setState(417);
    match(TzdLangParser::ASSIGN);
    setState(418);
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
    setState(420);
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
    setState(441);
    _errHandler->sync(this);
    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 51, _ctx)) {
    case 1: {
      enterOuterAlt(_localctx, 1);
      setState(422);
      typeType(0);
      setState(423);
      match(TzdLangParser::IDENTIFIER);
      setState(426);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if (_la == TzdLangParser::ASSIGN) {
        setState(424);
        match(TzdLangParser::ASSIGN);
        setState(425);
        expression(0);
      }
      break;
    }

    case 2: {
      enterOuterAlt(_localctx, 2);
      setState(428);
      match(TzdLangParser::KW_VAR);
      setState(429);
      match(TzdLangParser::IDENTIFIER);
      setState(432);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if (_la == TzdLangParser::ASSIGN) {
        setState(430);
        match(TzdLangParser::ASSIGN);
        setState(431);
        expression(0);
      }
      break;
    }

    case 3: {
      enterOuterAlt(_localctx, 3);
      setState(434);
      match(TzdLangParser::IDENTIFIER);
      setState(435);
      match(TzdLangParser::T__5);
      setState(436);
      typeType(0);
      setState(439);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if (_la == TzdLangParser::ASSIGN) {
        setState(437);
        match(TzdLangParser::ASSIGN);
        setState(438);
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
    setState(445);
    _errHandler->sync(this);
    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 52, _ctx)) {
    case 1: {
      enterOuterAlt(_localctx, 1);
      setState(443);
      variableDeclaration();
      break;
    }

    case 2: {
      enterOuterAlt(_localctx, 2);
      setState(444);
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
    setState(449);
    _errHandler->sync(this);

    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 53, _ctx)) {
    case 1: {
      setState(447);
      typeType(0);
      break;
    }

    case 2: {
      setState(448);
      match(TzdLangParser::KW_VAR);
      break;
    }

    default:
      break;
    }
    setState(451);
    match(TzdLangParser::IDENTIFIER);
   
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
  enterRule(_localctx, 44, TzdLangParser::RuleImportStatement);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(453);
    match(TzdLangParser::KW_IMPORT);
    setState(454);
    match(TzdLangParser::STRING);
    setState(455);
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
  enterRule(_localctx, 46, TzdLangParser::RuleParamList);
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
    setState(457);
    param();
    setState(462);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == TzdLangParser::T__2) {
      setState(458);
      match(TzdLangParser::T__2);
      setState(459);
      param();
      setState(464);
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
  enterRule(_localctx, 48, TzdLangParser::RuleParam);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    setState(479);
    _errHandler->sync(this);
    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 56, _ctx)) {
    case 1: {
      enterOuterAlt(_localctx, 1);
      setState(465);
      typeType(0);
      setState(466);
      match(TzdLangParser::ELLIPSIS);
      setState(467);
      match(TzdLangParser::IDENTIFIER);
      break;
    }

    case 2: {
      enterOuterAlt(_localctx, 2);
      setState(469);
      match(TzdLangParser::ELLIPSIS);
      setState(470);
      match(TzdLangParser::IDENTIFIER);
      break;
    }

    case 3: {
      enterOuterAlt(_localctx, 3);
      setState(471);
      typeType(0);
      setState(472);
      match(TzdLangParser::IDENTIFIER);
      break;
    }

    case 4: {
      enterOuterAlt(_localctx, 4);
      setState(474);
      _la = _input->LA(1);
      if (!((((_la & ~ 0x3fULL) == 0) &&
        ((1ULL << _la) & 71494648379473920) != 0) || _la == TzdLangParser::IDENTIFIER)) {
      _errHandler->recoverInline(this);
      }
      else {
        _errHandler->reportMatch(this);
        consume();
      }
      setState(477);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if (_la == TzdLangParser::T__5) {
        setState(475);
        match(TzdLangParser::T__5);
        setState(476);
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
  enterRule(_localctx, 50, TzdLangParser::RuleBlock);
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
    setState(481);
    match(TzdLangParser::T__6);
    setState(485);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while ((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & 576175959595590308) != 0) || ((((_la - 81) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 81)) & 492641) != 0)) {
      setState(482);
      statement();
      setState(487);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
    setState(488);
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
  size_t startState = 52;
  enterRecursionRule(_localctx, 52, TzdLangParser::RuleExpression, precedence);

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
    setState(501);
    _errHandler->sync(this);
    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 58, _ctx)) {
    case 1: {
      _localctx = _tracker.createInstance<CastExprContext>(_localctx);
      _ctx = _localctx;
      previousContext = _localctx;

      setState(491);
      match(TzdLangParser::T__1);
      setState(492);
      typeType(0);
      setState(493);
      match(TzdLangParser::T__3);
      setState(494);
      expression(19);
      break;
    }

    case 2: {
      _localctx = _tracker.createInstance<PrefixExprContext>(_localctx);
      _ctx = _localctx;
      previousContext = _localctx;
      setState(496);
      _la = _input->LA(1);
      if (!(_la == TzdLangParser::INC

      || _la == TzdLangParser::DEC)) {
      _errHandler->recoverInline(this);
      }
      else {
        _errHandler->reportMatch(this);
        consume();
      }
      setState(497);
      expression(15);
      break;
    }

    case 3: {
      _localctx = _tracker.createInstance<UnaryExprContext>(_localctx);
      _ctx = _localctx;
      previousContext = _localctx;
      setState(498);
      _la = _input->LA(1);
      if (!(((((_la - 58) & ~ 0x3fULL) == 0) &&
        ((1ULL << (_la - 58)) & 9403629569) != 0))) {
      _errHandler->recoverInline(this);
      }
      else {
        _errHandler->reportMatch(this);
        consume();
      }
      setState(499);
      expression(14);
      break;
    }

    case 4: {
      _localctx = _tracker.createInstance<AtomExprContext>(_localctx);
      _ctx = _localctx;
      previousContext = _localctx;
      setState(500);
      atom(0);
      break;
    }

    default:
      break;
    }
    _ctx->stop = _input->LT(-1);
    setState(554);
    _errHandler->sync(this);
    alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 61, _ctx);
    while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER) {
      if (alt == 1) {
        if (!_parseListeners.empty())
          triggerExitRuleEvent();
        previousContext = _localctx;
        setState(552);
        _errHandler->sync(this);
        switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 60, _ctx)) {
        case 1: {
          auto newContext = _tracker.createInstance<PowerExprContext>(_tracker.createInstance<ExpressionContext>(parentContext, parentState));
          _localctx = newContext;
          pushNewRecursionContext(newContext, startState, RuleExpression);
          setState(503);

          if (!(precpred(_ctx, 16))) throw FailedPredicateException(this, "precpred(_ctx, 16)");
          setState(504);
          match(TzdLangParser::POW);
          setState(505);
          expression(16);
          break;
        }

        case 2: {
          auto newContext = _tracker.createInstance<MultiplicativeExprContext>(_tracker.createInstance<ExpressionContext>(parentContext, parentState));
          _localctx = newContext;
          pushNewRecursionContext(newContext, startState, RuleExpression);
          setState(506);

          if (!(precpred(_ctx, 12))) throw FailedPredicateException(this, "precpred(_ctx, 12)");
          setState(507);
          _la = _input->LA(1);
          if (!(((((_la - 88) & ~ 0x3fULL) == 0) &&
            ((1ULL << (_la - 88)) & 7) != 0))) {
          _errHandler->recoverInline(this);
          }
          else {
            _errHandler->reportMatch(this);
            consume();
          }
          setState(508);
          expression(13);
          break;
        }

        case 3: {
          auto newContext = _tracker.createInstance<AdditiveExprContext>(_tracker.createInstance<ExpressionContext>(parentContext, parentState));
          _localctx = newContext;
          pushNewRecursionContext(newContext, startState, RuleExpression);
          setState(509);

          if (!(precpred(_ctx, 11))) throw FailedPredicateException(this, "precpred(_ctx, 11)");
          setState(510);
          _la = _input->LA(1);
          if (!(_la == TzdLangParser::PLUS

          || _la == TzdLangParser::MINUS)) {
          _errHandler->recoverInline(this);
          }
          else {
            _errHandler->reportMatch(this);
            consume();
          }
          setState(511);
          expression(12);
          break;
        }

        case 4: {
          auto newContext = _tracker.createInstance<ShiftExprContext>(_tracker.createInstance<ExpressionContext>(parentContext, parentState));
          _localctx = newContext;
          pushNewRecursionContext(newContext, startState, RuleExpression);
          setState(512);

          if (!(precpred(_ctx, 10))) throw FailedPredicateException(this, "precpred(_ctx, 10)");
          setState(513);
          _la = _input->LA(1);
          if (!(((((_la - 63) & ~ 0x3fULL) == 0) &&
            ((1ULL << (_la - 63)) & 7) != 0))) {
          _errHandler->recoverInline(this);
          }
          else {
            _errHandler->reportMatch(this);
            consume();
          }
          setState(514);
          expression(11);
          break;
        }

        case 5: {
          auto newContext = _tracker.createInstance<RelationalExprContext>(_tracker.createInstance<ExpressionContext>(parentContext, parentState));
          _localctx = newContext;
          pushNewRecursionContext(newContext, startState, RuleExpression);
          setState(515);

          if (!(precpred(_ctx, 9))) throw FailedPredicateException(this, "precpred(_ctx, 9)");
          setState(516);
          _la = _input->LA(1);
          if (!(((((_la - 76) & ~ 0x3fULL) == 0) &&
            ((1ULL << (_la - 76)) & 196611) != 0))) {
          _errHandler->recoverInline(this);
          }
          else {
            _errHandler->reportMatch(this);
            consume();
          }
          setState(517);
          expression(10);
          break;
        }

        case 6: {
          auto newContext = _tracker.createInstance<EqualityExprContext>(_tracker.createInstance<ExpressionContext>(parentContext, parentState));
          _localctx = newContext;
          pushNewRecursionContext(newContext, startState, RuleExpression);
          setState(518);

          if (!(precpred(_ctx, 8))) throw FailedPredicateException(this, "precpred(_ctx, 8)");
          setState(519);
          _la = _input->LA(1);
          if (!(_la == TzdLangParser::EEQ

          || _la == TzdLangParser::NEQ)) {
          _errHandler->recoverInline(this);
          }
          else {
            _errHandler->reportMatch(this);
            consume();
          }
          setState(520);
          expression(9);
          break;
        }

        case 7: {
          auto newContext = _tracker.createInstance<BitAndExprContext>(_tracker.createInstance<ExpressionContext>(parentContext, parentState));
          _localctx = newContext;
          pushNewRecursionContext(newContext, startState, RuleExpression);
          setState(521);

          if (!(precpred(_ctx, 7))) throw FailedPredicateException(this, "precpred(_ctx, 7)");
          setState(522);
          match(TzdLangParser::BIT_AND);
          setState(523);
          expression(8);
          break;
        }

        case 8: {
          auto newContext = _tracker.createInstance<BitXorExprContext>(_tracker.createInstance<ExpressionContext>(parentContext, parentState));
          _localctx = newContext;
          pushNewRecursionContext(newContext, startState, RuleExpression);
          setState(524);

          if (!(precpred(_ctx, 6))) throw FailedPredicateException(this, "precpred(_ctx, 6)");
          setState(525);
          match(TzdLangParser::BIT_XOR);
          setState(526);
          expression(7);
          break;
        }

        case 9: {
          auto newContext = _tracker.createInstance<BitOrExprContext>(_tracker.createInstance<ExpressionContext>(parentContext, parentState));
          _localctx = newContext;
          pushNewRecursionContext(newContext, startState, RuleExpression);
          setState(527);

          if (!(precpred(_ctx, 5))) throw FailedPredicateException(this, "precpred(_ctx, 5)");
          setState(528);
          match(TzdLangParser::BIT_OR);
          setState(529);
          expression(6);
          break;
        }

        case 10: {
          auto newContext = _tracker.createInstance<LogicalAndExprContext>(_tracker.createInstance<ExpressionContext>(parentContext, parentState));
          _localctx = newContext;
          pushNewRecursionContext(newContext, startState, RuleExpression);
          setState(530);

          if (!(precpred(_ctx, 4))) throw FailedPredicateException(this, "precpred(_ctx, 4)");
          setState(531);
          match(TzdLangParser::AND);
          setState(532);
          expression(5);
          break;
        }

        case 11: {
          auto newContext = _tracker.createInstance<LogicalOrExprContext>(_tracker.createInstance<ExpressionContext>(parentContext, parentState));
          _localctx = newContext;
          pushNewRecursionContext(newContext, startState, RuleExpression);
          setState(533);

          if (!(precpred(_ctx, 3))) throw FailedPredicateException(this, "precpred(_ctx, 3)");
          setState(534);
          match(TzdLangParser::OR);
          setState(535);
          expression(4);
          break;
        }

        case 12: {
          auto newContext = _tracker.createInstance<AssignmentExprContext>(_tracker.createInstance<ExpressionContext>(parentContext, parentState));
          _localctx = newContext;
          pushNewRecursionContext(newContext, startState, RuleExpression);
          setState(536);

          if (!(precpred(_ctx, 2))) throw FailedPredicateException(this, "precpred(_ctx, 2)");
          setState(537);
          _la = _input->LA(1);
          if (!(((((_la - 60) & ~ 0x3fULL) == 0) &&
            ((1ULL << (_la - 60)) & 17179885511) != 0))) {
          _errHandler->recoverInline(this);
          }
          else {
            _errHandler->reportMatch(this);
            consume();
          }
          setState(538);
          expression(2);
          break;
        }

        case 13: {
          auto newContext = _tracker.createInstance<IndexExprContext>(_tracker.createInstance<ExpressionContext>(parentContext, parentState));
          _localctx = newContext;
          pushNewRecursionContext(newContext, startState, RuleExpression);
          setState(539);

          if (!(precpred(_ctx, 18))) throw FailedPredicateException(this, "precpred(_ctx, 18)");
          setState(540);
          match(TzdLangParser::T__12);
          setState(541);
          expression(0);
          setState(542);
          match(TzdLangParser::T__13);
          break;
        }

        case 14: {
          auto newContext = _tracker.createInstance<PostfixExprContext>(_tracker.createInstance<ExpressionContext>(parentContext, parentState));
          _localctx = newContext;
          pushNewRecursionContext(newContext, startState, RuleExpression);
          setState(544);

          if (!(precpred(_ctx, 17))) throw FailedPredicateException(this, "precpred(_ctx, 17)");
          setState(545);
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
          setState(546);

          if (!(precpred(_ctx, 13))) throw FailedPredicateException(this, "precpred(_ctx, 13)");
          setState(547);
          match(TzdLangParser::KW_IN);
          setState(550);
          _errHandler->sync(this);
          switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 59, _ctx)) {
          case 1: {
            setState(548);
            qualifiedName();
            break;
          }

          case 2: {
            setState(549);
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
      setState(556);
      _errHandler->sync(this);
      alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 61, _ctx);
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
  size_t startState = 54;
  enterRecursionRule(_localctx, 54, TzdLangParser::RuleAtom, precedence);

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
    setState(625);
    _errHandler->sync(this);
    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 71, _ctx)) {
    case 1: {
      _localctx = _tracker.createInstance<ParenExprContext>(_localctx);
      _ctx = _localctx;
      previousContext = _localctx;

      setState(558);
      match(TzdLangParser::T__1);
      setState(559);
      expression(0);
      setState(560);
      match(TzdLangParser::T__3);
      break;
    }

    case 2: {
      _localctx = _tracker.createInstance<TupleLiteralExprContext>(_localctx);
      _ctx = _localctx;
      previousContext = _localctx;
      setState(562);
      match(TzdLangParser::T__1);
      setState(563);
      expression(0);
      setState(564);
      match(TzdLangParser::T__2);
      setState(565);
      expression(0);
      setState(570);
      _errHandler->sync(this);
      _la = _input->LA(1);
      while (_la == TzdLangParser::T__2) {
        setState(566);
        match(TzdLangParser::T__2);
        setState(567);
        expression(0);
        setState(572);
        _errHandler->sync(this);
        _la = _input->LA(1);
      }
      setState(573);
      match(TzdLangParser::T__3);
      break;
    }

    case 3: {
      _localctx = _tracker.createInstance<ArrayLiteralExprContext>(_localctx);
      _ctx = _localctx;
      previousContext = _localctx;
      setState(575);
      match(TzdLangParser::T__12);
      setState(577);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if ((((_la & ~ 0x3fULL) == 0) &&
        ((1ULL << _la) & 504469131148402820) != 0) || ((((_la - 81) & ~ 0x3fULL) == 0) &&
        ((1ULL << (_la - 81)) & 492641) != 0)) {
        setState(576);
        exprList();
      }
      setState(579);
      match(TzdLangParser::T__13);
      break;
    }

    case 4: {
      _localctx = _tracker.createInstance<MapLiteralExprContext>(_localctx);
      _ctx = _localctx;
      previousContext = _localctx;
      setState(580);
      match(TzdLangParser::T__6);
      setState(582);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if (_la == TzdLangParser::T__1 || ((((_la - 96) & ~ 0x3fULL) == 0) &&
        ((1ULL << (_la - 96)) & 11) != 0)) {
        setState(581);
        mapEntryList();
      }
      setState(584);
      match(TzdLangParser::T__7);
      break;
    }

    case 5: {
      _localctx = _tracker.createInstance<ArrayLiteralExprContext>(_localctx);
      _ctx = _localctx;
      previousContext = _localctx;
      setState(585);
      match(TzdLangParser::T__6);
      setState(587);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if ((((_la & ~ 0x3fULL) == 0) &&
        ((1ULL << _la) & 504469131148402820) != 0) || ((((_la - 81) & ~ 0x3fULL) == 0) &&
        ((1ULL << (_la - 81)) & 492641) != 0)) {
        setState(586);
        exprList();
      }
      setState(589);
      match(TzdLangParser::T__7);
      break;
    }

    case 6: {
      _localctx = _tracker.createInstance<IntExprContext>(_localctx);
      _ctx = _localctx;
      previousContext = _localctx;
      setState(590);
      match(TzdLangParser::INTEGER);
      break;
    }

    case 7: {
      _localctx = _tracker.createInstance<FloatExprContext>(_localctx);
      _ctx = _localctx;
      previousContext = _localctx;
      setState(591);
      match(TzdLangParser::FLOAT);
      break;
    }

    case 8: {
      _localctx = _tracker.createInstance<StringExprContext>(_localctx);
      _ctx = _localctx;
      previousContext = _localctx;
      setState(592);
      match(TzdLangParser::STRING);
      break;
    }

    case 9: {
      _localctx = _tracker.createInstance<BoolTrueExprContext>(_localctx);
      _ctx = _localctx;
      previousContext = _localctx;
      setState(593);
      match(TzdLangParser::KW_TRUE);
      break;
    }

    case 10: {
      _localctx = _tracker.createInstance<BoolFalseExprContext>(_localctx);
      _ctx = _localctx;
      previousContext = _localctx;
      setState(594);
      match(TzdLangParser::KW_FALSE);
      break;
    }

    case 11: {
      _localctx = _tracker.createInstance<NullExprContext>(_localctx);
      _ctx = _localctx;
      previousContext = _localctx;
      setState(595);
      match(TzdLangParser::KW_NULL);
      break;
    }

    case 12: {
      _localctx = _tracker.createInstance<IdExprContext>(_localctx);
      _ctx = _localctx;
      previousContext = _localctx;
      setState(596);
      match(TzdLangParser::IDENTIFIER);
      break;
    }

    case 13: {
      _localctx = _tracker.createInstance<SuperExprContext>(_localctx);
      _ctx = _localctx;
      previousContext = _localctx;
      setState(597);
      match(TzdLangParser::KW_SUPER);
      setState(598);
      match(TzdLangParser::T__1);
      setState(600);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if ((((_la & ~ 0x3fULL) == 0) &&
        ((1ULL << _la) & 504469131148402820) != 0) || ((((_la - 81) & ~ 0x3fULL) == 0) &&
        ((1ULL << (_la - 81)) & 492641) != 0)) {
        setState(599);
        exprList();
      }
      setState(602);
      match(TzdLangParser::T__3);
      break;
    }

    case 14: {
      _localctx = _tracker.createInstance<PrintFunExprContext>(_localctx);
      _ctx = _localctx;
      previousContext = _localctx;
      setState(603);
      printFunction();
      break;
    }

    case 15: {
      _localctx = _tracker.createInstance<NewExprContext>(_localctx);
      _ctx = _localctx;
      previousContext = _localctx;
      setState(604);
      match(TzdLangParser::KW_NEW);
      setState(605);
      qualifiedName();
      setState(606);
      match(TzdLangParser::T__1);
      setState(608);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if ((((_la & ~ 0x3fULL) == 0) &&
        ((1ULL << _la) & 504469131148402820) != 0) || ((((_la - 81) & ~ 0x3fULL) == 0) &&
        ((1ULL << (_la - 81)) & 492641) != 0)) {
        setState(607);
        exprList();
      }
      setState(610);
      match(TzdLangParser::T__3);
      setState(612);
      _errHandler->sync(this);

      switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 68, _ctx)) {
      case 1: {
        setState(611);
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
      setState(614);
      match(TzdLangParser::KW_FUN);
      setState(615);
      match(TzdLangParser::T__1);
      setState(617);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if ((((_la & ~ 0x3fULL) == 0) &&
        ((1ULL << _la) & 71494648379473920) != 0) || _la == TzdLangParser::ELLIPSIS

      || _la == TzdLangParser::IDENTIFIER) {
        setState(616);
        paramList();
      }
      setState(619);
      match(TzdLangParser::T__3);
      setState(622);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if (_la == TzdLangParser::ARROW) {
        setState(620);
        match(TzdLangParser::ARROW);
        setState(621);
        typeType(0);
      }
      setState(624);
      block();
      break;
    }

    default:
      break;
    }
    _ctx->stop = _input->LT(-1);
    setState(649);
    _errHandler->sync(this);
    alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 76, _ctx);
    while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER) {
      if (alt == 1) {
        if (!_parseListeners.empty())
          triggerExitRuleEvent();
        previousContext = _localctx;
        setState(647);
        _errHandler->sync(this);
        switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 75, _ctx)) {
        case 1: {
          auto newContext = _tracker.createInstance<CallExprContext>(_tracker.createInstance<AtomContext>(parentContext, parentState));
          _localctx = newContext;
          pushNewRecursionContext(newContext, startState, RuleAtom);
          setState(627);

          if (!(precpred(_ctx, 5))) throw FailedPredicateException(this, "precpred(_ctx, 5)");
          setState(628);
          match(TzdLangParser::T__1);
          setState(630);
          _errHandler->sync(this);

          _la = _input->LA(1);
          if ((((_la & ~ 0x3fULL) == 0) &&
            ((1ULL << _la) & 504469131148402820) != 0) || ((((_la - 81) & ~ 0x3fULL) == 0) &&
            ((1ULL << (_la - 81)) & 492641) != 0)) {
            setState(629);
            exprList();
          }
          setState(632);
          match(TzdLangParser::T__3);
          break;
        }

        case 2: {
          auto newContext = _tracker.createInstance<GpuLaunchExprContext>(_tracker.createInstance<AtomContext>(parentContext, parentState));
          _localctx = newContext;
          pushNewRecursionContext(newContext, startState, RuleAtom);
          setState(633);

          if (!(precpred(_ctx, 4))) throw FailedPredicateException(this, "precpred(_ctx, 4)");
          setState(634);
          match(TzdLangParser::TRIPLE_LT);
          setState(636);
          _errHandler->sync(this);

          _la = _input->LA(1);
          if ((((_la & ~ 0x3fULL) == 0) &&
            ((1ULL << _la) & 504469131148402820) != 0) || ((((_la - 81) & ~ 0x3fULL) == 0) &&
            ((1ULL << (_la - 81)) & 492641) != 0)) {
            setState(635);
            gpuLaunchConfig();
          }
          setState(638);
          match(TzdLangParser::USHR);
          setState(639);
          match(TzdLangParser::T__1);
          setState(641);
          _errHandler->sync(this);

          _la = _input->LA(1);
          if ((((_la & ~ 0x3fULL) == 0) &&
            ((1ULL << _la) & 504469131148402820) != 0) || ((((_la - 81) & ~ 0x3fULL) == 0) &&
            ((1ULL << (_la - 81)) & 492641) != 0)) {
            setState(640);
            exprList();
          }
          setState(643);
          match(TzdLangParser::T__3);
          break;
        }

        case 3: {
          auto newContext = _tracker.createInstance<MemberAccessExprContext>(_tracker.createInstance<AtomContext>(parentContext, parentState));
          _localctx = newContext;
          pushNewRecursionContext(newContext, startState, RuleAtom);
          setState(644);

          if (!(precpred(_ctx, 3))) throw FailedPredicateException(this, "precpred(_ctx, 3)");
          setState(645);
          match(TzdLangParser::T__0);
          setState(646);
          match(TzdLangParser::IDENTIFIER);
          break;
        }

        default:
          break;
        } 
      }
      setState(651);
      _errHandler->sync(this);
      alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 76, _ctx);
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
  enterRule(_localctx, 56, TzdLangParser::RuleClassOverrideBlock);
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
    setState(652);
    match(TzdLangParser::T__6);
    setState(656);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while ((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & 4035936768) != 0) || _la == TzdLangParser::IDENTIFIER) {
      setState(653);
      classMember();
      setState(658);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
    setState(659);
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
  enterRule(_localctx, 58, TzdLangParser::RulePrintFunction);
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
    setState(661);
    match(TzdLangParser::KW_PRINT);
    setState(662);
    match(TzdLangParser::T__1);
    setState(664);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if ((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & 504469131148402820) != 0) || ((((_la - 81) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 81)) & 492641) != 0)) {
      setState(663);
      exprList();
    }
    setState(666);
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
  enterRule(_localctx, 60, TzdLangParser::RuleExprList);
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
    expression(0);
    setState(673);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == TzdLangParser::T__2) {
      setState(669);
      match(TzdLangParser::T__2);
      setState(670);
      expression(0);
      setState(675);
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
  enterRule(_localctx, 62, TzdLangParser::RuleMapEntryList);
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
    setState(676);
    mapEntry();
    setState(681);
    _errHandler->sync(this);
    alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 80, _ctx);
    while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER) {
      if (alt == 1) {
        setState(677);
        match(TzdLangParser::T__2);
        setState(678);
        mapEntry(); 
      }
      setState(683);
      _errHandler->sync(this);
      alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 80, _ctx);
    }
    setState(685);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == TzdLangParser::T__2) {
      setState(684);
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
  enterRule(_localctx, 64, TzdLangParser::RuleMapEntry);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(687);
    mapKey();
    setState(688);
    match(TzdLangParser::T__5);
    setState(689);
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
  enterRule(_localctx, 66, TzdLangParser::RuleMapKey);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    setState(698);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case TzdLangParser::STRING: {
        enterOuterAlt(_localctx, 1);
        setState(691);
        match(TzdLangParser::STRING);
        break;
      }

      case TzdLangParser::IDENTIFIER: {
        enterOuterAlt(_localctx, 2);
        setState(692);
        match(TzdLangParser::IDENTIFIER);
        break;
      }

      case TzdLangParser::INTEGER: {
        enterOuterAlt(_localctx, 3);
        setState(693);
        match(TzdLangParser::INTEGER);
        break;
      }

      case TzdLangParser::T__1: {
        enterOuterAlt(_localctx, 4);
        setState(694);
        match(TzdLangParser::T__1);
        setState(695);
        expression(0);
        setState(696);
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
  enterRule(_localctx, 68, TzdLangParser::RuleGpuLaunchConfig);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    setState(702);
    _errHandler->sync(this);
    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 83, _ctx)) {
    case 1: {
      enterOuterAlt(_localctx, 1);
      setState(700);
      mapEntryList();
      break;
    }

    case 2: {
      enterOuterAlt(_localctx, 2);
      setState(701);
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
  size_t startState = 70;
  enterRecursionRule(_localctx, 70, TzdLangParser::RuleTypeType, precedence);

    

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
    setState(713);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case TzdLangParser::T_INT: {
        setState(705);
        match(TzdLangParser::T_INT);
        break;
      }

      case TzdLangParser::T_FLOAT: {
        setState(706);
        match(TzdLangParser::T_FLOAT);
        break;
      }

      case TzdLangParser::T_STRING: {
        setState(707);
        match(TzdLangParser::T_STRING);
        break;
      }

      case TzdLangParser::T_BOOL: {
        setState(708);
        match(TzdLangParser::T_BOOL);
        break;
      }

      case TzdLangParser::T_VOID: {
        setState(709);
        match(TzdLangParser::T_VOID);
        break;
      }

      case TzdLangParser::T_PTR: {
        setState(710);
        match(TzdLangParser::T_PTR);
        break;
      }

      case TzdLangParser::T_FUNCTION: {
        setState(711);
        match(TzdLangParser::T_FUNCTION);
        break;
      }

      case TzdLangParser::IDENTIFIER: {
        setState(712);
        qualifiedName();
        break;
      }

    default:
      throw NoViableAltException(this);
    }
    _ctx->stop = _input->LT(-1);
    setState(720);
    _errHandler->sync(this);
    alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 85, _ctx);
    while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER) {
      if (alt == 1) {
        if (!_parseListeners.empty())
          triggerExitRuleEvent();
        previousContext = _localctx;
        _localctx = _tracker.createInstance<TypeTypeContext>(parentContext, parentState);
        pushNewRecursionContext(_localctx, startState, RuleTypeType);
        setState(715);

        if (!(precpred(_ctx, 1))) throw FailedPredicateException(this, "precpred(_ctx, 1)");
        setState(716);
        match(TzdLangParser::T__12);
        setState(717);
        match(TzdLangParser::T__13); 
      }
      setState(722);
      _errHandler->sync(this);
      alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 85, _ctx);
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
    case 26: return expressionSempred(antlrcpp::downCast<ExpressionContext *>(context), predicateIndex);
    case 27: return atomSempred(antlrcpp::downCast<AtomContext *>(context), predicateIndex);
    case 35: return typeTypeSempred(antlrcpp::downCast<TypeTypeContext *>(context), predicateIndex);

  default:
    break;
  }
  return true;
}

bool TzdLangParser::expressionSempred(ExpressionContext *_localctx, size_t predicateIndex) {
  switch (predicateIndex) {
    case 0: return precpred(_ctx, 16);
    case 1: return precpred(_ctx, 12);
    case 2: return precpred(_ctx, 11);
    case 3: return precpred(_ctx, 10);
    case 4: return precpred(_ctx, 9);
    case 5: return precpred(_ctx, 8);
    case 6: return precpred(_ctx, 7);
    case 7: return precpred(_ctx, 6);
    case 8: return precpred(_ctx, 5);
    case 9: return precpred(_ctx, 4);
    case 10: return precpred(_ctx, 3);
    case 11: return precpred(_ctx, 2);
    case 12: return precpred(_ctx, 18);
    case 13: return precpred(_ctx, 17);
    case 14: return precpred(_ctx, 13);

  default:
    break;
  }
  return true;
}

bool TzdLangParser::atomSempred(AtomContext *_localctx, size_t predicateIndex) {
  switch (predicateIndex) {
    case 15: return precpred(_ctx, 5);
    case 16: return precpred(_ctx, 4);
    case 17: return precpred(_ctx, 3);

  default:
    break;
  }
  return true;
}

bool TzdLangParser::typeTypeSempred(TypeTypeContext *_localctx, size_t predicateIndex) {
  switch (predicateIndex) {
    case 18: return precpred(_ctx, 1);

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
