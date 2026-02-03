#ifndef AST_TO_DOT_H
#define AST_TO_DOT_H

#include "ast.h"

/**
 * Create a .dot file representing the AST.
 * Usage (with Graphviz):
 *     dot -Tpng ast.dot -o ast.png
 */
void ast_to_dot(const Node* root, const char* filename);

#endif
