#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../build/parser.tab.h"
#include "lexer.h"
#include "ast.h"
#include "ast_to_dot.h"

extern FILE *yyin;
int yyparse(void);

extern int yyline;
extern int yycol;

extern Node* root;

void yyerror(const char *s) {
    fprintf(stderr, "Erreur de syntaxe ligne %d, colonne %d: %s\n", yyline, yycol, s);
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <input-file>\n", argv[0]);
        return 1;
    }

    const char *path = argv[1];
    FILE *f = fopen(path, "r");
    if (!f) {
        perror(path);
        return 1;
    }

    yyin = f;
    int res = yyparse();
    fclose(f);

    if (res == 0) {
        printf("Parse OK\n");

        printf("Abstract Syntax Tree:\n");
        print_ast(root, 0);

        /* -----------------------------
           Génération du DOT et du PNG
           ----------------------------- */

        // fichier .dot
        const char *dot_file = "ast.dot";
        const char *png_file = "ast.png";

        printf("Génération du fichier DOT : %s\n", dot_file);
        ast_to_dot(root, dot_file);

        // commande Graphviz
        char cmd[256];
        snprintf(cmd, sizeof(cmd), "dot -Tpng %s -o %s 2>/dev/null", dot_file, png_file);

        printf("Génération de l'image PNG...\n");
        int status = system(cmd);

        if (status != 0) {
            printf("⚠️  ERREUR : Impossible d’exécuter 'dot'.\n");
            printf("Installe Graphviz (commande 'dot').\n");
            printf("macOS : brew install graphviz\n");
            printf("Linux : sudo apt install graphviz\n");
        } else {
            printf("Image générée : %s\n", png_file);
        }

        /* -----------------------------
           FIN - libération mémoire
           ----------------------------- */
        free_ast(root);
        return 0;
    } else {
        printf("Parse FAILED\n");
        return 2;
    }
}
