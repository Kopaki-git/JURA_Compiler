#include "symbols.h"
#include <stddef.h>

const char* keyword_token[] = {
    "boolean", "class", "else", "extends", "false", "for", "if", "instanceof", "int", "new", "null", "public", "return", "static", "this", "true", "void", "Main", "main", "String",
    NULL 
};

const char* symbol_token[] = {
    "{", "}", "(", ")", "[", "]", ";", ",", ".", "=", "==", "!=", "<", "<=", ">", ">=", "+", "-", "*", "/", "%", "&&", "||", "!", "|",
    NULL  
};