#include "ast_to_dot.h"
#include "symbols.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char* get_op_name(int op) {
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

/* Escape string content for DOT labels (quotes, backslashes, newlines, etc.) */
static void escape_dot(const char* src, char* dst, size_t dstsz) {
    size_t j = 0;
    for (size_t i = 0; src && src[i] != '\0' && j + 1 < dstsz; ++i) {
        unsigned char c = (unsigned char)src[i];
        if (c == '\\') {
            if (j + 2 < dstsz) { dst[j++] = '\\'; dst[j++] = '\\'; }
        } else if (c == '\"') {
            if (j + 2 < dstsz) { dst[j++] = '\\'; dst[j++] = '"'; }
        } else if (c == '\n') {
            if (j + 2 < dstsz) { dst[j++] = '\\'; dst[j++] = 'n'; }
        } else if (c == '\r') {
            if (j + 2 < dstsz) { dst[j++] = '\\'; dst[j++] = 'r'; }
        } else if (c == '\t') {
            if (j + 2 < dstsz) { dst[j++] = '\\'; dst[j++] = 't'; }
        } else {
            dst[j++] = c;
        }
    }
    dst[j] = '\0';
}

static void write_node_label(FILE* f, const Node* n, int id) {
    char label[512];

    switch (n->type) {
        case NODE_FILE: strcpy(label, "FILE"); break;
        case NODE_CLASS: sprintf(label, "CLASS::%s",n->sval); break;
        case NODE_CLASS_MAIN:strcpy(label, "CLASS MAIN"); break;
        case NODE_METHOD: sprintf(label, "METHOD::%s", n->sval); break;
        case NODE_PARAM: sprintf(label, "PARAM::%s", n->sval); break;
        case NODE_VAR_DECL: sprintf(label, "VAR_DECL::%s",n->sval); break;
        case NODE_BLOCK: strcpy(label, "BLOCK"); break;

        case NODE_TYPE_INT:strcpy(label, "TYPE:int");break;
        case NODE_TYPE_BOOL:strcpy(label, "TYPE:boolean");break;
        case NODE_TYPE_STRING:strcpy(label, "TYPE:String");break;
        case NODE_TYPE_VOID:strcpy(label, "TYPE:void");break;
        case NODE_TYPE_CLASS:
            sprintf(label, "TYPE:%s", n->sval ? n->sval : "?");
            break;
        case NODE_IF: strcpy(label, "IF"); break;
        case NODE_FOR: strcpy(label, "FOR"); break;
        case NODE_RETURN: strcpy(label, "RETURN"); break;
        case NODE_EXPR_STMT: strcpy(label, "EXPR_STMT"); break;
        case NODE_ASSIGN: strcpy(label, "ASSIGN"); break;
        case NODE_BIN_OP:
            sprintf(label, "%s", get_op_name(n->op));
            break;
        case NODE_UNARY_OP:
            sprintf(label, "%s", get_op_name(n->op));
            break;
        case NODE_CAST: strcpy(label, "CAST"); break;
        case NODE_NEW:
            sprintf(label, "NEW:%s", n->sval ? n->sval : "?");
            break;
        case NODE_METHOD_CALL:
            sprintf(label, "CALL:%s", n->sval ? n->sval : "?");
            break;
        case NODE_FIELD_ACCESS:
            sprintf(label, "FIELD:%s", n->sval ? n->sval : "?");
            break;
        case NODE_ARRAY_ACCESS: strcpy(label, "ARRAY_ACCESS"); break;
        
        case NODE_ID:
            sprintf(label, "%s", n->sval ? n->sval : "ID");
            break;
        case NODE_LITERAL_INT:
            sprintf(label, "INT(%d)", n->ival);
            break;
        case NODE_LITERAL_STR: {
            char esc[480];
            escape_dot(n->sval ? n->sval : "", esc, sizeof(esc));
            /* use single quotes around string content to avoid needing to escape double-quotes */
            snprintf(label, sizeof(label), "STR:'%s'", esc);
            break;
        }
        case NODE_TRUE: strcpy(label, "true"); break;
        case NODE_FALSE: strcpy(label, "false"); break;
        case NODE_NULL: strcpy(label, "null"); break;
        case NODE_THIS: strcpy(label, "this"); break;
        
        default:
            sprintf(label, "NODE_%d", n->type);
            break;
    }

    fprintf(f,
        "  node%d [label=\"%s\", shape=box, style=filled, fillcolor=lightgray];\n",
        id, label
    );
}

/**
 * Make :
 *   nodeX → nodeY
 * Return the id of the current node.
 */
static int dump_rec(FILE* f, const Node* n, int* counter) {
    int my_id = (*counter)++;

    write_node_label(f, n, my_id);

    for (int k = 0; k < 4; k++) {
        const Node* child = n->child[k];
        while (child) {
            int child_id = dump_rec(f, child, counter);
            fprintf(f, "  node%d -> node%d;\n", my_id, child_id);
            child = child->next;
        }
    }

    return my_id;
}

void ast_to_dot(const Node* root, const char* filename) {
    FILE* f = fopen(filename, "w");
    if (!f) {
        perror("ast_to_dot fopen");
        return;
    }

    fprintf(f, "digraph AST {\n");
    fprintf(f, "  rankdir=TB;\n");
    fprintf(f, "  node [fontname=\"Arial\"];\n");

    int counter = 0;
    const Node* cur = root;
    while (cur) {
        dump_rec(f, cur, &counter);
        cur = cur->next;
    }

    fprintf(f, "}\n");
    fclose(f);
}
