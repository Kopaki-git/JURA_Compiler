#include <stdio.h>
#include "symbols.h"
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "ast.h"

Node* new_node(NodeType type) {
    Node* node = (Node*)malloc(sizeof(Node));
    
    node->type = type;
    node->ival = 0;
    node->sval = NULL;
    node->op = 0;
    for (int i = 0; i < 4; i++) node->child[i] = NULL;
    node->next = NULL;
    return node;
}

Node* new_node_op(int op, Node* left, Node* right) {
    Node* node = new_node(NODE_BIN_OP);
    node->op = op;
    node->child[0] = left;
    node->child[1] = right;
    return node;
}

Node* new_literal_int(int value) {
    Node* node = new_node(NODE_LITERAL_INT);
    node->ival = value;
    return node;
}

Node* new_id(char* name) {
    Node* node = new_node(NODE_ID);
    /* take ownership of the provided string (lexer-allocated) */
    node->sval = name;
    return node;
}

void free_ast(Node* node) {
    if (node == NULL) return;

    // Libérer les enfants
    for (int i = 0; i < 4; i++) {
        free_ast(node->child[i]);
    }

    // Libérer le frère
    free_ast(node->next);

    // Libérer la chaîne si elle existe
    if (node->sval != NULL) {
        free(node->sval);
    }

    // Libérer le noeud lui-même
    free(node);
}

char* get_ope_name(int op) {
    switch(op) {
        case EQ_TOKEN: return "==";
        case NE_TOKEN: return "!=";
        case LT_TOKEN: return "<";
        case LE_TOKEN: return "<=";
        case GT_TOKEN: return ">";
        case GE_TOKEN: return ">=";
        case PLUS_TOKEN: return "+";
        case MINUS_TOKEN: return "-";
        case MULT_TOKEN: return "*";
        case DIV_TOKEN: return "/";
        case MOD_TOKEN: return "%";
        case AND_TOKEN: return "&&";
        case OR_TOKEN: return "||";
        case NOT_TOKEN: return "!";
        case INSTANCEOF_TOKEN: return "instance_of";
        default: return "?";
    }
}

// Helper: produce a one-line label for a node
static void node_label(const Node* node, char *buf, size_t bufsz) {
    if (node == NULL) {
        snprintf(buf, bufsz, "(null)");
        return;
    }
    switch (node->type) {
        case NODE_FILE: snprintf(buf, bufsz, "FILE"); break;
        case NODE_CLASS: snprintf(buf, bufsz, "CLASS:%s", node->sval); break;
        case NODE_CLASS_MAIN: snprintf(buf, bufsz, "CLASS MAIN"); 
        case NODE_METHOD: snprintf(buf, bufsz, "METHOD::%s", node->sval); break;
        case NODE_PARAM: snprintf(buf, bufsz, "PARAM::%s", node->sval); break;
        case NODE_VAR_DECL: snprintf(buf, bufsz, "VAR_DECL:%s", node->sval); break;
        case NODE_BLOCK: snprintf(buf, bufsz, "BLOCK"); break;

        case NODE_TYPE_INT: snprintf(buf, bufsz, "TYPE:int"); break;
        case NODE_TYPE_BOOL: snprintf(buf, bufsz, "TYPE:boolean"); break;
        case NODE_TYPE_STRING: snprintf(buf, bufsz, "TYPE:String"); break;
        case NODE_TYPE_VOID: snprintf(buf, bufsz, "TYPE:void"); break;
        case NODE_TYPE_CLASS: snprintf(buf, bufsz, "TYPE:%s", node->sval ? node->sval : "?"); break;

        case NODE_IF: snprintf(buf, bufsz, "IF"); break;
        case NODE_FOR: snprintf(buf, bufsz, "FOR"); break;
        case NODE_RETURN: snprintf(buf, bufsz, "RETURN"); break;
        case NODE_EXPR_STMT: snprintf(buf, bufsz, "EXPR_STMT"); break;
        case NODE_ASSIGN: snprintf(buf, bufsz, "ASSIGN"); break;
        case NODE_BIN_OP: snprintf(buf, bufsz, "%s", get_ope_name(node->op)); break;
        case NODE_UNARY_OP: snprintf(buf, bufsz, "%s", get_ope_name(node->op)); break;
        case NODE_CAST: snprintf(buf, bufsz, "CAST"); break;

        case NODE_NEW: snprintf(buf, bufsz, "NEW:%s", node->sval ? node->sval : "?"); break;
        case NODE_METHOD_CALL: snprintf(buf, bufsz, "CALL:%s", node->sval ? node->sval : "?"); break;
        case NODE_FIELD_ACCESS: snprintf(buf, bufsz, "FIELD:%s", node->sval ? node->sval : "?"); break;
        case NODE_ARRAY_ACCESS: snprintf(buf, bufsz, "ARRAY_ACCESS"); break;

        case NODE_ID: snprintf(buf, bufsz, "%s", node->sval ? node->sval : "ID"); break;
        case NODE_LITERAL_INT: snprintf(buf, bufsz, "INT(%d)", node->ival); break;
        case NODE_LITERAL_STR: snprintf(buf, bufsz, "STR:\"%s\"", node->sval ? node->sval : ""); break;
        case NODE_TRUE: snprintf(buf, bufsz, "true"); break;
        case NODE_FALSE: snprintf(buf, bufsz, "false"); break;
        case NODE_NULL: snprintf(buf, bufsz, "null"); break;
        case NODE_THIS: snprintf(buf, bufsz, "this"); break;
        default: snprintf(buf, bufsz, "NODE_%d", node->type); break;
    }
}

// Recursive tree printer using box-drawing characters.
static void print_tree_recursive(const Node* node, const char *prefix, bool isLast) {
    if (node == NULL) return;

    char label[256];
    node_label(node, label, sizeof(label));

    // Print the current node line
    printf("%s%s%s\n", prefix, (isLast ? "└─ " : "├─ "), label);

    // Build new prefix for children
    char newPrefix[1024];
    if (isLast) {
        snprintf(newPrefix, sizeof(newPrefix), "%s   ", prefix);
    } else {
        snprintf(newPrefix, sizeof(newPrefix), "%s│  ", prefix);
    }
    // Collect children in order (flatten child[] and their next chains)
    const Node* children[64];
    int childCount = 0;
    for (int i = 0; i < 4; i++) {
        const Node* cur = node->child[i];
        while (cur != NULL) {
            if (childCount < (int)(sizeof(children)/sizeof(children[0]))) {
                children[childCount++] = cur;
            }
            cur = cur->next;
        }
    }

    // Recurse on children
    for (int i = 0; i < childCount; i++) {
        bool lastChild = (i == childCount - 1);
        print_tree_recursive(children[i], newPrefix, lastChild);
    }
}

// Public API: keep the same signature as before. This prints one or more top-level nodes
// as separate tree roots.
void print_ast(Node* node, int level) {
    (void)level; // kept for compatibility
    if (node == NULL) return;

    // Print each sibling at top level as a separate root
    Node* cur = node;
    while (cur != NULL) {
        bool last = (cur->next == NULL);
        print_tree_recursive(cur, "", last);
        cur = cur->next;
    }
}