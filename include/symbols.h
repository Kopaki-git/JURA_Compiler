#ifndef SYMBOLS_H
#define SYMBOLS_H
#include "stdbool.h"

extern const char* keyword_token[];

extern const char* symbol_token[];

typedef enum {
    // Keywords
    BOOLEAN_TOKEN,
    CLASS_TOKEN,
    ELSE_TOKEN,
    EXTENDS_TOKEN,
    FALSE_TOKEN,
    FOR_TOKEN,
    IF_TOKEN,
    INSTANCEOF_TOKEN,
    INT_TOKEN, //mot de clef int
    NEW_TOKEN,
    NULL_TOKEN,
    PUBLIC_TOKEN,
    RETURN_TOKEN,
    STATIC_TOKEN,
    THIS_TOKEN,
    TRUE_TOKEN,
    VOID_TOKEN,
    MAIN_TOKEN,          // mot Main
    MAIN1_TOKEN,         // mot main
    STRING_TOKEN,       //mot string
    
    // Symbols
    LBRACE_TOKEN,        // {
    RBRACE_TOKEN,        // }
    LPAREN_TOKEN,        // (
    RPAREN_TOKEN,        // )
    LBRACKET_TOKEN,      // [
    RBRACKET_TOKEN,      // ]
    SEMICOLON_TOKEN,     // ;
    COMMA_TOKEN,         // ,
    DOT_TOKEN,           // .
    ASSIGN_TOKEN,        // =
    EQ_TOKEN,            // ==
    NE_TOKEN,            // !=
    LT_TOKEN,            // <
    LE_TOKEN,            // <=
    GT_TOKEN,            // >
    GE_TOKEN,            // >=
    PLUS_TOKEN,          // +
    MINUS_TOKEN,         // -
    MULT_TOKEN,          // *
    DIV_TOKEN,           // /
    MOD_TOKEN,           // %
    AND_TOKEN,           // &&
    OR_TOKEN,            // ||
    NOT_TOKEN,           // !
    PIPE_TOKEN,           // |

    IDF_TOKEN,
    CHAR_TOKEN,
    NUMBER_TOKEN,
    EOF_TOKEN,
    ERROR_TOKEN
} tokenName;

// structure d'un identificateur
typedef struct{
    char* name;
}idfToken;

// structure d'un variable texte
typedef struct{
    char c; //  " ou '
    char* value;
}varcharToken;

// structure d'un nombre
typedef struct{
    int value;
}numberToken;

typedef struct {
    tokenName type;
    union{
       idfToken idf; // les informations de l'identificateur (si le token est IDF_TOKEN)
       numberToken number; // les informations du nombre (si le token est NUMBER_TOKEN)
       varcharToken varchar; // les informations du texte (si le token est VARCHAR_TOKEN)
    }properties;
} TOKEN;

#endif