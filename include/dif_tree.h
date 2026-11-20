#ifndef DIF_TREE_H
#define DIF_TREE_H


#include "./types.h"
#include "../tree_lib/tree_header.h"
 

#define _NUM(x) NewNode(num, x, NULL, NULL)

#define _LN(tree1)         Tree1ArgFunc(tree1, op_ln)

#define _ADD(tree1, tree2) Tree2ArgFunc(tree1, tree2, op_add)
#define _MUL(tree1, tree2) Tree2ArgFunc(tree1, tree2, op_mul)
#define _SUB(tree1, tree2) Tree2ArgFunc(tree1, tree2, op_sub)
#define _DIV(tree1, tree2) Tree2ArgFunc(tree1, tree2, op_div)
#define _POW(tree1, tree2) Tree2ArgFunc(tree1, tree2, op_pow)
#define _LOG(tree1, tree2) Tree2ArgFunc(tree1, tree2, op_log)


#define _CL tree->left
#define _CR tree->right
#define _DL DiffTree(tree->left)
#define _DR DiffTree(tree->right)


Tree_dif_t *Read_DifTree_FromFile(char *file_name);
Tree_dif_t *ParserTree_to_DifTree(Tree_t *tree);
Tree_dif_t *NewNode(Value_types type, size_t value, Tree_dif_t *left, Tree_dif_t *right);
Tree_dif_t *DiffTree(Tree_dif_t *tree);
Tree_dif_t *CopyDifTree(Tree_dif_t *tree);
Tree_dif_t *Tree1ArgFunc(Tree_dif_t *tree1, Operations operation);
Tree_dif_t *Tree2ArgFunc(Tree_dif_t *tree1, Tree_dif_t *tree2, Operations operation);

#endif 