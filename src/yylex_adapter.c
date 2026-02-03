#include <stdio.h>
#include "lexer.h"
#include "symbols.h"
#include "../build/parser.tab.h" // Bison-generated, provides BIS_* and YYSTYPE

FILE *yyin;

int yylex(void) {
    TOKEN t = getToken(yyin);
    switch (t.type) {
        case IDF_TOKEN:
            yylval.sval = t.properties.idf.name;
            return BIS_IDF_TOKEN;
        case NUMBER_TOKEN:
            yylval.ival = t.properties.number.value;
            return BIS_NUMBER_TOKEN;
        case CHAR_TOKEN:
            yylval.sval = t.properties.varchar.value;
            return BIS_CHAR_TOKEN;

        // Keywords
        case BOOLEAN_TOKEN: return BIS_BOOLEAN_TOKEN;
        case CLASS_TOKEN: return BIS_CLASS_TOKEN;
        case ELSE_TOKEN: return BIS_ELSE_TOKEN;
        case EXTENDS_TOKEN: return BIS_EXTENDS_TOKEN;
        case FALSE_TOKEN: return BIS_FALSE_TOKEN;
        case FOR_TOKEN: return BIS_FOR_TOKEN;
        case IF_TOKEN: return BIS_IF_TOKEN;
        case INSTANCEOF_TOKEN: return BIS_INSTANCEOF_TOKEN;
        case INT_TOKEN: return BIS_INT_TOKEN;
        case NEW_TOKEN: return BIS_NEW_TOKEN;
        case NULL_TOKEN: return BIS_NULL_TOKEN;
        case PUBLIC_TOKEN: return BIS_PUBLIC_TOKEN;
        case RETURN_TOKEN: return BIS_RETURN_TOKEN;
        case STATIC_TOKEN: return BIS_STATIC_TOKEN;
        case THIS_TOKEN: return BIS_THIS_TOKEN;
        case TRUE_TOKEN: return BIS_TRUE_TOKEN;
        case VOID_TOKEN: return BIS_VOID_TOKEN;
        case MAIN_TOKEN: return BIS_MAIN_TOKEN;
        case MAIN1_TOKEN: return BIS_MAIN1_TOKEN;
        case STRING_TOKEN: return BIS_STRING_TOKEN;

        // Symbols
        case LBRACE_TOKEN: return BIS_LBRACE_TOKEN;
        case RBRACE_TOKEN: return BIS_RBRACE_TOKEN;
        case LPAREN_TOKEN: return BIS_LPAREN_TOKEN;
        case RPAREN_TOKEN: return BIS_RPAREN_TOKEN;
        case LBRACKET_TOKEN: return BIS_LBRACKET_TOKEN;
        case RBRACKET_TOKEN: return BIS_RBRACKET_TOKEN;
        case SEMICOLON_TOKEN: return BIS_SEMICOLON_TOKEN;
        case COMMA_TOKEN: return BIS_COMMA_TOKEN;
        case DOT_TOKEN: return BIS_DOT_TOKEN;
        case ASSIGN_TOKEN: return BIS_ASSIGN_TOKEN;
        case EQ_TOKEN: return BIS_EQ_TOKEN;
        case NE_TOKEN: return BIS_NE_TOKEN;
        case LT_TOKEN: return BIS_LT_TOKEN;
        case LE_TOKEN: return BIS_LE_TOKEN;
        case GT_TOKEN: return BIS_GT_TOKEN;
        case GE_TOKEN: return BIS_GE_TOKEN;
        case PLUS_TOKEN: return BIS_PLUS_TOKEN;
        case MINUS_TOKEN: return BIS_MINUS_TOKEN;
        case MULT_TOKEN: return BIS_MULT_TOKEN;
        case DIV_TOKEN: return BIS_DIV_TOKEN;
        case MOD_TOKEN: return BIS_MOD_TOKEN;
        case AND_TOKEN: return BIS_AND_TOKEN;
        case OR_TOKEN: return BIS_OR_TOKEN;
        case NOT_TOKEN: return BIS_NOT_TOKEN;
        case PIPE_TOKEN: return BIS_PIPE_TOKEN;

        case EOF_TOKEN:
            return 0; // Return Bison's EOF (token value 0)
        case ERROR_TOKEN:
        default:
            return BIS_ERROR_TOKEN;
    }
}
