#ifndef LEXER_H
#define LEXER_H

#include "symbols.h"
#include "stdio.h"

extern int yyline;
extern int yycol;

TOKEN getToken(FILE *f);

#endif