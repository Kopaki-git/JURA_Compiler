%{
  #include <stdio.h>
  #include <stdlib.h>
  #include <string.h>
  #include "symbols.h"
  #include "ast.h"

  /* Variable globale pour récupérer la racine de l'AST depuis le main */
  Node* root = NULL; 

  extern int yylex(void);
  void yyerror(const char *s);
%}

/* Définition du préfixe et de la gestion des erreurs */
%define api.token.prefix {BIS_}
%define parse.error verbose

/* Union mise à jour avec le type 'node' */
%union {
  int ival;
  char* sval;
  struct Node* node; /* Le pointeur vers l'AST */
}

/* Tokens terminaux */
%token MAIN_TOKEN MAIN1_TOKEN BOOLEAN_TOKEN CLASS_TOKEN ELSE_TOKEN EXTENDS_TOKEN FALSE_TOKEN FOR_TOKEN IF_TOKEN INSTANCEOF_TOKEN INT_TOKEN NEW_TOKEN NULL_TOKEN PUBLIC_TOKEN RETURN_TOKEN STATIC_TOKEN THIS_TOKEN TRUE_TOKEN VOID_TOKEN

%token LBRACE_TOKEN RBRACE_TOKEN LPAREN_TOKEN RPAREN_TOKEN LBRACKET_TOKEN RBRACKET_TOKEN SEMICOLON_TOKEN COMMA_TOKEN DOT_TOKEN ASSIGN_TOKEN EQ_TOKEN NE_TOKEN LT_TOKEN LE_TOKEN GT_TOKEN GE_TOKEN PLUS_TOKEN MINUS_TOKEN MULT_TOKEN DIV_TOKEN MOD_TOKEN AND_TOKEN OR_TOKEN NOT_TOKEN EOF_TOKEN PIPE_TOKEN STRING_TOKEN

/* Tokens avec valeurs */
%token <sval> IDF_TOKEN
%token <sval> CHAR_TOKEN
%token <ival> NUMBER_TOKEN
%token ERROR_TOKEN

/* Typage des non-terminaux pour retourner des Noeuds AST */
%type <node> file classList class class_Main
%type <node> arg0 decl1 decl constructor method
%type <node> params0 params type
%type <node> stmt1 stmt stmt2 
%type <node> expr assignExpr orExpr andExpr equalsExpr cmpExpr termExpr factExpr unairExpr suffixExpr atomExpr
%type <node> expr0 lexpr0 lexpr

%start file

%%
/* ========================================================================= */
/*                                GRAMMAIRE                                  */
/* ========================================================================= */

file:
    classList { 
        root = $1; /* On sauvegarde la racine de tout le programme */
    }
;

classList:
    class classList {
        $$ = $1;
        $$->next = $2; /* Chaînage des classes */
    }
    | class_Main classList {
        $$ = $1;
        $$->next = $2;
    }
    | class_Main {
        $$ = $1;
        $$->next = NULL;
    }
;

class:
    CLASS_TOKEN IDF_TOKEN arg0 LBRACE_TOKEN decl1 RBRACE_TOKEN {
        $$ = new_node(NODE_CLASS);
        $$->sval = $2;      /* Nom de la classe */
        $$->child[0] = $3;  /* Parent (extends) ou NULL */
        $$->child[1] = $5;  /* Liste des déclarations (attributs/méthodes) */
    }
;

arg0:
    EXTENDS_TOKEN IDF_TOKEN {
        $$ = new_id($2); /* On stocke le nom de la classe parente */
    }
    | /*epsilon*/ {
        $$ = NULL;
    }
;

decl1:
    decl decl1 {
        $$ = $1;
        if ($$ != NULL) $$->next = $2; /* Chaînage, attention si decl est NULL (ex: ;) */
    }
    | /* epsilon */ {
        $$ = NULL;
    }
    //gestion d'erreur au seins du bloc decl un ; oublier par exemple
        | error SEMICOLON_TOKEN{
        yyerror("Mauvais bloc de déclaration synchronisation sur ';'1");
        $$=NULL;
        }
;

decl:
    type IDF_TOKEN SEMICOLON_TOKEN {
        $$ = new_node(NODE_VAR_DECL);
        $$->child[0] = $1; /* Type */
        $$->sval = $2;     /* Nom */
    }
    | constructor { $$ = $1; }
    | method { $$ = $1; }
    | error RBRACE_TOKEN{
        yyerror("Mauvais bloc de déclaration synchronisation sur '}'");
        $$=NULL;
    }
;

constructor:
    IDF_TOKEN LPAREN_TOKEN params0 RPAREN_TOKEN LBRACE_TOKEN stmt1 RBRACE_TOKEN {
        $$ = new_node(NODE_METHOD); /* Ou NODE_CONSTRUCTOR si défini */
        $$->sval = $1;     /* Nom */
        $$->child[0] = NULL; /* Pas de type de retour */
        $$->child[1] = $3; /* Paramètres */
        $$->child[2] = $6; /* Corps */
    }
;

method:
    type IDF_TOKEN LPAREN_TOKEN params0 RPAREN_TOKEN LBRACE_TOKEN stmt1 RBRACE_TOKEN {
        $$ = new_node(NODE_METHOD);
        $$->sval = $2;     /* Nom */
        $$->child[0] = $1; /* Type de retour */
        $$->child[1] = $4; /* Paramètres */
        $$->child[2] = $7; /* Corps */
    }
    | VOID_TOKEN IDF_TOKEN LPAREN_TOKEN params0 RPAREN_TOKEN LBRACE_TOKEN stmt1 RBRACE_TOKEN {
        $$ = new_node(NODE_METHOD);
        $$->sval = $2;
        $$->child[0] = NULL; /* Pas de type de retour pour void */
        $$->child[1] = $4;
        $$->child[2] = $7;
    }
;

params0:
    params { $$ = $1; }
    | /* epsilon */ { $$ = NULL; }
    //gestion d'erreur dans le cas ou le premier param est faux on saute alors directement a la fin des paramètre ')'
    | error RPAREN_TOKEN {
        yyerror("Bloc lexpr incorrect resynchronisation sur ')'");
        $$=NULL;
    }
;

params:
    type IDF_TOKEN {
        $$ = new_node(NODE_PARAM);
        $$->child[0] = $1;
        $$->sval = $2;
        $$->next = NULL;
    }
    | type IDF_TOKEN COMMA_TOKEN params {
        $$ = new_node(NODE_PARAM);
        $$->child[0] = $1;
        $$->sval = $2;
        $$->next = $4; /* Liste chainée des params */
    }
        //si erreur le bloc est toujours suivi d'un ')'
    | error RPAREN_TOKEN {
        yyerror("Bloc lexpr incorrect resynchronisation sur ')'");
        $$=NULL;
    }
;

type:
    BOOLEAN_TOKEN { $$ = NULL; }
    | INT_TOKEN   { $$ = NULL; }
    | STRING_TOKEN { $$ = NULL; }
    | IDF_TOKEN   { $$ = NULL; /* On ignore le type dans l'AST */ }
;

class_Main:
    CLASS_TOKEN MAIN_TOKEN LBRACE_TOKEN PUBLIC_TOKEN STATIC_TOKEN VOID_TOKEN MAIN1_TOKEN LPAREN_TOKEN STRING_TOKEN IDF_TOKEN LBRACKET_TOKEN RBRACKET_TOKEN RPAREN_TOKEN LBRACE_TOKEN stmt1 RBRACE_TOKEN RBRACE_TOKEN {
        /* On traite le Main comme une classe spéciale ou une méthode spéciale */
        $$ = new_node(NODE_CLASS_MAIN);
        /* Allocate a copy for the implicit name so free_ast can free it safely */
        {
            const char *tmpname = "Main";
            size_t _len = strlen(tmpname);
            $$->sval = (char*)malloc(_len + 1);
            if ($$->sval) memcpy($$->sval, tmpname, _len + 1);
        }
        $$->child[0] = $15; /* Le corps du main (stmt1) */
        /* Free the unused 'args' identifier token (was not stored) */
        if ($10 != NULL) free($10);
        /* On ignore 'args' pour l'instant ou on le stocke si besoin */
    }
;

/* ================= EXPRESSIONS ================= */

expr:
    assignExpr { $$ = $1; } // erreur seulement a la base de la construction
    | error {
        yyerror("expression invalide"); // synchronisation automatique pris en charge dans les appels de expr notamment stmt
        $$=NULL;
    }
;

assignExpr:
    orExpr { $$ = $1; }
    | orExpr ASSIGN_TOKEN assignExpr {
        /* Note: orExpr ici doit être une l-value valide (variable, array access) */
        $$ = new_node(NODE_ASSIGN);
        $$->child[0] = $1; /* Left hand side */
        $$->child[1] = $3; /* Right hand side */
    }
;

orExpr:
    andExpr { $$ = $1; }
    | orExpr OR_TOKEN andExpr {
        $$ = new_node_op(OR_TOKEN, $1, $3);
    }
;

andExpr:
    equalsExpr { $$ = $1; }
    | andExpr AND_TOKEN equalsExpr {
        $$ = new_node_op(AND_TOKEN, $1, $3);
    }
;

equalsExpr:
    cmpExpr { $$ = $1; }
    | equalsExpr EQ_TOKEN cmpExpr { $$ = new_node_op(EQ_TOKEN, $1, $3); }
    | equalsExpr NE_TOKEN cmpExpr { $$ = new_node_op(NE_TOKEN, $1, $3); }
;

cmpExpr:
    termExpr { $$ = $1; }
    | cmpExpr LT_TOKEN termExpr { $$ = new_node_op(LT_TOKEN, $1, $3); }
    | cmpExpr LE_TOKEN termExpr { $$ = new_node_op(LE_TOKEN, $1, $3); }
    | cmpExpr GT_TOKEN termExpr { $$ = new_node_op(GT_TOKEN, $1, $3); }
    | cmpExpr GE_TOKEN termExpr { $$ = new_node_op(GE_TOKEN, $1, $3); }
    | cmpExpr INSTANCEOF_TOKEN termExpr { 
        $$ = new_node(NODE_BIN_OP);
        $$->op = INSTANCEOF_TOKEN;
        $$->child[0] = $1;
        $$->child[1] = $3;
    }
;

termExpr:
    factExpr { $$ = $1; }
    | termExpr PLUS_TOKEN factExpr  { $$ = new_node_op(PLUS_TOKEN, $1, $3); }
    | termExpr MINUS_TOKEN factExpr { $$ = new_node_op(MINUS_TOKEN, $1, $3); }
;

factExpr:
    unairExpr { $$ = $1; }
    | factExpr MULT_TOKEN unairExpr { $$ = new_node_op(MULT_TOKEN, $1, $3); }
    | factExpr DIV_TOKEN unairExpr  { $$ = new_node_op(DIV_TOKEN, $1, $3); }
    | factExpr MOD_TOKEN unairExpr  { $$ = new_node_op(MOD_TOKEN, $1, $3); }
;

unairExpr:
    suffixExpr { $$ = $1; }
    | MINUS_TOKEN unairExpr { 
        $$ = new_node(NODE_UNARY_OP);
        $$->op = MINUS_TOKEN;
        $$->child[0] = $2;
    }
    | NOT_TOKEN unairExpr { 
        $$ = new_node(NODE_UNARY_OP);
        $$->op = NOT_TOKEN;
        $$->child[0] = $2;
    }
    | LPAREN_TOKEN type RPAREN_TOKEN unairExpr {
        /* Cast */
        $$ = new_node(NODE_CAST);
        $$->child[0] = $2; /* Type cible */
        $$->child[1] = $4; /* Expression */
    }
    | NEW_TOKEN IDF_TOKEN LPAREN_TOKEN lexpr0 RPAREN_TOKEN {
        $$ = new_node(NODE_NEW);
        $$->sval = $2; /* Nom de la classe */
        $$->child[0] = $4; /* Arguments constructeur */
    }
;

suffixExpr:
    atomExpr { $$ = $1; }
    | suffixExpr DOT_TOKEN IDF_TOKEN {
        $$ = new_node(NODE_FIELD_ACCESS);
        $$->child[0] = $1; /* Objet */
        $$->sval = $3;     /* Champ */
    }
    | suffixExpr DOT_TOKEN IDF_TOKEN LPAREN_TOKEN lexpr0 RPAREN_TOKEN {
        $$ = new_node(NODE_METHOD_CALL);
        $$->child[0] = $1; /* Objet */
        $$->sval = $3;     /* Nom méthode */
        $$->child[1] = $5; /* Arguments */
    }
    | suffixExpr LBRACKET_TOKEN expr RBRACKET_TOKEN {
        $$ = new_node(NODE_ARRAY_ACCESS);
        $$->child[0] = $1; /* Tableau */
        $$->child[1] = $3; /* Index */
    }
;

atomExpr:
    NUMBER_TOKEN { $$ = new_literal_int($1); }
    | CHAR_TOKEN { 
        /* Gérer le char comme chaîne littérale */
        $$ = new_node(NODE_LITERAL_STR);
        $$->sval = $1;
    } 
    | TRUE_TOKEN  { $$ = new_node(NODE_TRUE); }
    | FALSE_TOKEN { $$ = new_node(NODE_FALSE); }
    | THIS_TOKEN  { $$ = new_node(NODE_THIS); }
    | NULL_TOKEN  { $$ = new_node(NODE_NULL); }
    | IDF_TOKEN { 
        $$ = new_id($1); 
    }
    | IDF_TOKEN LPAREN_TOKEN lexpr0 RPAREN_TOKEN {
        /* Appel de méthode interne (this implicite) */
        $$ = new_node(NODE_METHOD_CALL);
        $$->sval = $1;
        $$->child[0] = NULL; /* Pas d'objet explicite, c'est this */
        $$->child[1] = $3;   /* Args */
    }
    | NEW_TOKEN IDF_TOKEN LPAREN_TOKEN lexpr0 RPAREN_TOKEN {
        /* Duplication de la règle vue dans unairExpr ? 
           Si la grammaire l'autorise ici aussi : */
        $$ = new_node(NODE_NEW);
        $$->sval = $2;
        $$->child[0] = $4;
    }
    | LPAREN_TOKEN expr RPAREN_TOKEN {
        $$ = $2; /* Parenthèses ignorées dans l'AST */
    }
;

expr0:
    expr { $$ = $1; }
    | /*epsilon*/ { $$ = NULL; }
;

/* 'binop' n'est plus utilisé directement car nous avons éclaté expr */

lexpr0:
    lexpr { $$ = $1; }
    | /*epsilon*/ { $$ = NULL; }
;

lexpr: 
    expr COMMA_TOKEN lexpr {
        $$ = $1;
        $$->next = $3; /* Liste chainée des arguments */
    }
    | expr {
        $$ = $1;
        $$->next = NULL;
    }
    //si erreur le bloc est toujours suivi d'un ')'
    | error RPAREN_TOKEN {
        yyerror("Bloc lexpr incorrect resynchronisation sur ')'");
        $$=NULL;
    }
;

/* ================= INSTRUCTIONS ================= */

stmt1:
    stmt stmt1 {
        $$ = $1;
        /* Si stmt est NULL (ex: ; seul), il faut gérer le chainage correctement */
        if ($$ != NULL) {
            $$->next = $2;
        } else {
            $$ = $2; /* On saute le noeud vide */
        }
    }
    | /*epsilon*/ { $$ = NULL; }
;

stmt:
    SEMICOLON_TOKEN { 
        $$ = NULL; /* Instruction vide */
    }
    | expr SEMICOLON_TOKEN {
        /* Expression utilisée comme instruction (ex: i++; ou func();) */
        $$ = new_node(NODE_EXPR_STMT);
        $$->child[0] = $1;
    }
    | type IDF_TOKEN SEMICOLON_TOKEN {
        /* Déclaration locale */
        $$ = new_node(NODE_VAR_DECL);
        $$->child[0] = $1;
        $$->sval = $2;
    }
    | type IDF_TOKEN ASSIGN_TOKEN expr SEMICOLON_TOKEN {
        /* Déclaration + Init */
        $$ = new_node(NODE_VAR_DECL);
        $$->child[0] = $1;
        $$->sval = $2;
        $$->child[1] = $4; /* Initializer */
    }
    | IF_TOKEN LPAREN_TOKEN expr RPAREN_TOKEN stmt2 {
        $$ = new_node(NODE_IF);
        $$->child[0] = $3; /* Condition */
        $$->child[1] = $5; /* Then */
        $$->child[2] = NULL; /* Else (empty) */
    }
    | IF_TOKEN LPAREN_TOKEN expr RPAREN_TOKEN stmt2 ELSE_TOKEN stmt {
        $$ = new_node(NODE_IF);
        $$->child[0] = $3; /* Condition */
        $$->child[1] = $5; /* Then */
        $$->child[2] = $7; /* Else */
    }
    | FOR_TOKEN LPAREN_TOKEN expr0 SEMICOLON_TOKEN expr0 SEMICOLON_TOKEN expr0 RPAREN_TOKEN stmt {
        $$ = new_node(NODE_FOR);
        $$->child[0] = $3; /* Init */
        $$->child[1] = $5; /* Condition */
        $$->child[2] = $7; /* Incrément */
        $$->child[3] = $9; /* Body */
    }
    | LBRACE_TOKEN stmt1 RBRACE_TOKEN {
        $$ = new_node(NODE_BLOCK);
        $$->child[0] = $2; /* Contenu du bloc */
    }
    | RETURN_TOKEN expr0 SEMICOLON_TOKEN {
        $$ = new_node(NODE_RETURN);
        $$->child[0] = $2; /* Valeur retournée (peut être NULL) */
    }
    | error SEMICOLON_TOKEN { //erreur ici on sait que il sera suivi d'un ;
        yyerror("Erreur dans une instruction, synchronisation sur ';'2");
        $$ = NULL;  /* On ignore l’instruction fautive */
    }
;

stmt2:
    LBRACE_TOKEN stmt1 RBRACE_TOKEN {//cas ou le stmt1 est un token d'erreur
        $$ = new_node(NODE_BLOCK);
        $$->child[0] = $2;
    }
    
    | LBRACE_TOKEN error RBRACE_TOKEN {
        $$ = NULL;
        yyerror("Erreur dans bloc stmt, synchrinisation automatique sur '}'3");
    }

;

%%