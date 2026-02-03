#include "lexer.h"

int main(int argc, char **argv){
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <input-file>\n", argv[0]);
        return 1;
    }

    const char *path = argv[1];
    FILE *f = fopen(path, "r");
    if(f == NULL) {
        fprintf(stderr, "Erreur: impossible d'ouvrir le fichier %s\n", path);
        return 1;
    }
    
    TOKEN currentToken = getToken(f);
    
    while(currentToken.type != EOF_TOKEN){
        switch(currentToken.type) {
            case IDF_TOKEN:
                printf("Token: IDF_TOKEN, Valeur: %s\n", currentToken.properties.idf.name);
                break;
            case CHAR_TOKEN:
                printf("Token: CHAR_TOKEN, Valeur: %c\"%s\"\n", currentToken.properties.varchar.c, currentToken.properties.varchar.value);
                break;
            
            // Keywords
            case BOOLEAN_TOKEN:
                printf("Token: BOOLEAN_TOKEN\n");
                break;
            case CLASS_TOKEN:
                printf("Token: CLASS_TOKEN\n");
                break;
            case ELSE_TOKEN:
                printf("Token: ELSE_TOKEN\n");
                break;
            case EXTENDS_TOKEN:
                printf("Token: EXTENDS_TOKEN\n");
                break;
            case FALSE_TOKEN:
                printf("Token: FALSE_TOKEN\n");
                break;
            case FOR_TOKEN:
                printf("Token: FOR_TOKEN\n");
                break;
            case IF_TOKEN:
                printf("Token: IF_TOKEN\n");
                break;
            case INSTANCEOF_TOKEN:
                printf("Token: INSTANCEOF_TOKEN\n");
                break;
            case INT_TOKEN:
                printf("Token: INT_TOKEN\n");
                break;
            case NUMBER_TOKEN:
                printf("Token: NUMBER_TOKEN, Value: %d\n", currentToken.properties.number.value);
                break;
            case NEW_TOKEN:
                printf("Token: NEW_TOKEN\n");
                break;
            case NULL_TOKEN:
                printf("Token: NULL_TOKEN\n");
                break;
            case PUBLIC_TOKEN:
                printf("Token: PUBLIC_TOKEN\n");
                break;
            case RETURN_TOKEN:
                printf("Token: RETURN_TOKEN\n");
                break;
            case STATIC_TOKEN:
                printf("Token: STATIC_TOKEN\n");
                break;
            case THIS_TOKEN:
                printf("Token: THIS_TOKEN\n");
                break;
            case TRUE_TOKEN:
                printf("Token: TRUE_TOKEN\n");
                break;
            case VOID_TOKEN:
                printf("Token: VOID_TOKEN\n");
                break;
            case MAIN_TOKEN:
                printf("Token: MAIN_TOKEN\n");
                break;
            case MAIN1_TOKEN:
                printf("Token: MAIN1_TOKEN\n");
                break;
            case STRING_TOKEN:
                printf("Token: STRING_TOKEN\n");
                break;
            case PIPE_TOKEN:
                printf("Token: PIPE_TOKEN (|)\n");
                break;
            
            // Symbols
            case LBRACE_TOKEN:
                printf("Token: LBRACE_TOKEN ({)\n");
                break;
            case RBRACE_TOKEN:
                printf("Token: RBRACE_TOKEN (})\n");
                break;
            case LPAREN_TOKEN:
                printf("Token: LPAREN_TOKEN (()\n");
                break;
            case RPAREN_TOKEN:
                printf("Token: RPAREN_TOKEN ())\n");
                break;
            case LBRACKET_TOKEN:
                printf("Token: LBRACKET_TOKEN ([)\n");
                break;
            case RBRACKET_TOKEN:
                printf("Token: RBRACKET_TOKEN (])\n");
                break;
            case SEMICOLON_TOKEN:
                printf("Token: SEMICOLON_TOKEN (;)\n");
                break;
            case COMMA_TOKEN:
                printf("Token: COMMA_TOKEN (,)\n");
                break;
            case DOT_TOKEN:
                printf("Token: DOT_TOKEN (.)\n");
                break;
            case ASSIGN_TOKEN:
                printf("Token: ASSIGN_TOKEN (=)\n");
                break;
            case EQ_TOKEN:
                printf("Token: EQ_TOKEN (==)\n");
                break;
            case NE_TOKEN:
                printf("Token: NE_TOKEN (!=)\n");
                break;
            case LT_TOKEN:
                printf("Token: LT_TOKEN (<)\n");
                break;
            case LE_TOKEN:
                printf("Token: LE_TOKEN (<=)\n");
                break;
            case GT_TOKEN:
                printf("Token: GT_TOKEN (>)\n");
                break;
            case GE_TOKEN:
                printf("Token: GE_TOKEN (>=)\n");
                break;
            case PLUS_TOKEN:
                printf("Token: PLUS_TOKEN (+)\n");
                break;
            case MINUS_TOKEN:
                printf("Token: MINUS_TOKEN (-)\n");
                break;
            case MULT_TOKEN:
                printf("Token: MULT_TOKEN (*)\n");
                break;
            case DIV_TOKEN:
                printf("Token: DIV_TOKEN (/)\n");
                break;
            case MOD_TOKEN:
                printf("Token: MOD_TOKEN (%%)\n");
                break;
            case AND_TOKEN:
                printf("Token: AND_TOKEN (&&)\n");
                break;
            case OR_TOKEN:
                printf("Token: OR_TOKEN (||)\n");
                break;
            case NOT_TOKEN:
                printf("Token: NOT_TOKEN (!)\n");
                break;
            case ERROR_TOKEN:
                printf("Token: ERROR_TOKEN\n");
                break;
        }
        
        currentToken = getToken(f);
    }
        
    fclose(f);
    return 0;
}