#include "lexer.h"

#include "stdlib.h"
#include "string.h"
#include "stdbool.h"

int yyline = 1;
int yycol = 1;

bool isAlphabetical(int c)
{
    // on considère _ comme une lettre (pour nom variable)
    if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_')
    {
        return true;
    }
    return false;
}

bool isNumeric(int c)
{
    if (c >= '0' && c <= '9')
    {
        return true;
    }
    return false;
}

int isKeywords(char *str)
{
    int i = 0;
    while (keyword_token[i] != NULL)
    {
        if (strcmp(str, keyword_token[i]) == 0)
        {
            return i; // Retourne l'index qui correspond au tokenName
        }
        i++;
    }
    return -1; // Retourne -1 si ce n'est pas un mot-clé
}

int isSymbols(FILE *f, int first_char, TOKEN *t)
{
    int second_char = fgetc(f);
    char two_char[3] = {(char)first_char, (char)second_char, '\0'};
    
    int i = 0;
    while (symbol_token[i] != NULL)
    {
        if (strcmp(symbol_token[i], two_char) == 0)
        {
            t->type = LBRACE_TOKEN + i;
            return 1;
        }
        i++;
    }
    
    ungetc(second_char, f);
    char one_char[2] = {(char)first_char, '\0'};
    
    i = 0;
    while (symbol_token[i] != NULL)
    {
        if (strcmp(symbol_token[i], one_char) == 0)
        {
            t->type = LBRACE_TOKEN + i;
            return 1;
        }
        i++;
    }
    
    return 0; // Symbole non reconnu
}

TOKEN getToken(FILE *f)
{
    int c = fgetc(f);
    TOKEN t;
    t.type = ERROR_TOKEN;

    if (c == ' ' || c == '\t' || c == '\n' || c == '\r')
    {
        if (c == '\n') {
            yyline++;
            yycol = 1;
        } else if (c == '\r') {
            // Ignore CR (Windows CRLF). Don't advance line here; \n will handle it.
            yycol++;
        } else {
            yycol++;
        }
        return getToken(f);
    }

    // lettre
    else if (isAlphabetical(c))
    {

        int capacity = 2;
        char *buffer = malloc(capacity * sizeof(char));

        int i = 0;
        while (isAlphabetical(c) || isNumeric(c))
        {
            if (i >= capacity - 1)
            {
                capacity *= 2;
                buffer = realloc(buffer, capacity * sizeof(char));
            }

            buffer[i] = (char)c;
            yycol++;
            i++;
            c = fgetc(f);
        }

        buffer[i] = '\0';
        ungetc(c, f);

        int keyword_index = isKeywords(buffer);
        if (keyword_index != -1)
        {
            t.type = keyword_index; 
            free(buffer);
        }
        else
        {
            t.type = IDF_TOKEN; // C'est un identifiant
            t.properties.idf.name = buffer;
        }

        return t;
    }

    // chiffre
    //page 72 du pdf
    else if (isNumeric(c))
    {
        int capacity = 2;
        char *buffer = malloc(capacity * sizeof(char));

        int i = 0;
        while (isNumeric(c))
        {
            if (i >= capacity - 1)
            {
                capacity *= 2;
                buffer = realloc(buffer, capacity * sizeof(char));
            }

            buffer[i] = (char)c;
            i++;
            yycol++;
            c = fgetc(f);
        }

        buffer[i] = '\0';
        ungetc(c, f);

        t.type = NUMBER_TOKEN;
        t.properties.number.value = atoi(buffer);
        free(buffer);
        
        return t;
    }
    // texte
    else if (c == '"')
    {
        int capacity = 2;
        char *buffer = malloc(capacity * sizeof(char));

        int start = yycol;
        yycol++; //le guillemet

        int i = 0;
        c = fgetc(f);
        
        while (c != '"' && c != EOF && c != '\n')
        {
            if (i >= capacity - 1)
            {
                capacity *= 2;
                buffer = realloc(buffer, capacity * sizeof(char));
            }

            buffer[i] = (char)c;
            i++;
            yycol++;
            c = fgetc(f);
        }

        buffer[i] = '\0';

        // Vérifier si la chaîne est bien fermée
        if (c == '"')
        {
            yycol++;
            t.type = CHAR_TOKEN;
            t.properties.varchar.c = '"';
            t.properties.varchar.value = buffer;
            return t;
        }
        else
        {
            // Erreur: chaîne non fermée
            free(buffer);
            fprintf(stderr, "Erreur ligne %d, colonne %d: Chaine non fermée\n", 
                    yyline, start);
            t.type = ERROR_TOKEN;
            return t;
        }
    }
    // commentaire
    else if (c == '/')
    {
        yycol++;
        c = fgetc(f);
        if(c == '/'){
            yycol++;
            while(c != '\n' && c != EOF){
                c = fgetc(f);
                yycol++;
            }

            if(c == '\n'){
                yyline++;
                yycol = 1;
            }

            return getToken(f);
        }
        else if(c == '*'){
            int start_line = yyline;
            int start_col = yycol -1;
            yycol++;

            while(true){
                c = fgetc(f);

                if(c == EOF){
                    //commentaire jamais fermé
                    fprintf(stderr, "Erreur ligne %d, colonne %d: Commentaire non fermé\n", 
                            start_line, start_col);
                    t.type = ERROR_TOKEN;
                    return t;
                }

                  if (c == '\n') {
                    yyline++;
                    yycol = 1;
                } else {
                    yycol++;
                }


                if (c == '*'){
                    c = fgetc(f);
                    if(c == '/'){
                        //fin du commentaire
                        yycol++;
                        return getToken(f);
                    }else if(c == EOF){
                        //commentaire non fermé
                         fprintf(stderr, "Erreur ligne %d, colonne %d: Commentaire non fermé\n", 
                                start_line, start_col);
                        t.type = ERROR_TOKEN;
                        return t;
                    }
                    else{
                        ungetc(c, f);
                    }
                }
            }
        }
        else{
            t.type = DIV_TOKEN;
            ungetc(c, f);
            return t;
        }
    }
    else if (c == EOF)
    {
        t.type = EOF_TOKEN;
        return t;
    }
    // Si on rencontre d'autres caractères non analysés
    else
    {
        if (isSymbols(f, c, &t))
        {
            yycol += (t.type == EQ_TOKEN || t.type == NE_TOKEN || 
                        t.type == LE_TOKEN || t.type == GE_TOKEN || 
                        t.type == AND_TOKEN || t.type == OR_TOKEN) ? 2 : 1;
            return t;
        }
        else
        {
            fprintf(stderr, "Erreur ligne %d, colonne %d: Caractère invalide '%c'\n", 
                    yyline, yycol, (char)c);
            yycol++;
            t.type = ERROR_TOKEN;
            return t;
        }
    }

    return t;
}