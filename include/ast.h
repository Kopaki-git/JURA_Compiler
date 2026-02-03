#ifndef AST_H
#define AST_H
#define MAX_TNODES 2048
#define MAX_CHILDREN 64

#include <stdlib.h>
#include <stdio.h>

/* ========================================================================= */
/* TYPES DE NOEUDS                                                           */
/* ========================================================================= */

typedef enum {
    /* --- Structure du programme --- */
    NODE_FILE,          /* Racine du programme */
    NODE_CLASS,         /* Déclaration de classe */
    NODE_CLASS_MAIN,    /* Classe principale */
    NODE_METHOD,        /* Méthode ou Constructeur */
    NODE_PARAM,         /* Paramètre de fonction */
    NODE_VAR_DECL,      /* Déclaration de variable */
    NODE_BLOCK,         /* Bloc de code { ... } */

    /* --- Types de données --- */
    NODE_TYPE_INT,
    NODE_TYPE_BOOL,
    NODE_TYPE_STRING,
    NODE_TYPE_VOID,
    NODE_TYPE_CLASS,    /* Type objet (nom de classe) */

    /* --- Instructions de contrôle --- */
    NODE_IF,            /* child[0]: cond, child[1]: then, child[2]: else */
    NODE_FOR,           /* child[0]: init, child[1]: cond, child[2]: incr, child[3]: body */
    NODE_RETURN,        /* child[0]: expression retournée */
    NODE_EXPR_STMT,     /* Expression utilisée comme instruction (ex: a++;) */

    /* --- Expressions et Opérations --- */
    NODE_ASSIGN,        /* child[0]: gauche, child[1]: droite */
    NODE_BIN_OP,        /* Opération binaire (+, -, *, /, &&, ||, ==, <, >...) */
    NODE_UNARY_OP,      /* Opération unaire (-, !) */
    NODE_CAST,          /* child[0]: type cible, child[1]: expression */
    NODE_NEW,           /* Instanciation. child[0]: args */
    NODE_METHOD_CALL,   /* Appel fonction. child[0]: objet, child[1]: args */
    NODE_FIELD_ACCESS,  /* Accès champ (obj.champ). child[0]: objet */
    NODE_ARRAY_ACCESS,  /* Accès tableau (tab[i]). child[0]: tab, child[1]: index */

    /* --- Atomes / Feuilles --- */
    NODE_ID,            /* Identificateur utilisé dans une expression */
    NODE_LITERAL_INT,   /* Valeur entière brute */
    NODE_LITERAL_STR,   /* Chaîne de caractères brute */
    NODE_TRUE,
    NODE_FALSE,
    NODE_NULL,
    NODE_THIS
} NodeType;

/* ========================================================================= */
/* STRUCTURE DU NOEUD                                                        */
/* ========================================================================= */

typedef struct Node {
    NodeType type;      /* Type du noeud (voir enum ci-dessus) */
    
    /* Données spécifiques aux feuilles */
    int ival;           /* Pour stocker la valeur de NUMBER_TOKEN */
    char* sval;         /* Pour stocker le nom (IDF_TOKEN) ou une chaine */
    int op;             /* Pour stocker le token opérateur (PLUS_TOKEN, etc.) */

    /* Structure de l'arbre */
    /* child[] stocke les sous-expressions ou sous-instructions.
       La taille 4 est suffisante pour le cas le plus large (boucle FOR).
    */
    struct Node* child[4]; 

    /* next sert à lier des éléments de même niveau (frères) pour faire des listes.
       Utilisé pour: 
       - Liste d'instructions (stmt1)
       - Liste de paramètres (params)
       - Liste d'arguments (lexpr)
       - Liste de classes (classList)
    */
    struct Node* next;  
    
} Node;

/* ========================================================================= */
/* STRUCTURE DU NOEUD POUR AFFICHAGE                                         */
/* ========================================================================= */

typedef struct TNode {
    const Node* n;
    int children[MAX_CHILDREN];
    int childCount;
    int depth;
    double x; // position in leaf units
    int id;
    char label[256];
} TNode;

/* ========================================================================= */
/* PROTOTYPES DES FONCTIONS DE CONSTRUCTION                                  */
/* ========================================================================= */

/* Crée un noeud générique avec le type donné */
Node* new_node(NodeType type);

/* Crée un noeud pour une opération binaire (ex: 3 + 4) */
/* op: le token (PLUS_TOKEN...), left: opérande gauche, right: opérande droite */
Node* new_node_op(int op, Node* left, Node* right);

/* Crée une feuille pour un entier littéral */
Node* new_literal_int(int value);

/* Crée une feuille pour un identificateur (variable, nom de classe...) */
Node* new_id(char* name);

/* Fonction récursive pour libérer toute la mémoire de l'arbre */
void free_ast(Node* node);

/* Fonction pour afficher l'arbre (debug) */
void print_ast(Node* node, int level);

#endif