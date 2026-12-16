#ifndef MATH_TREE_H
#define MATH_TREE_H

#include <stdint.h>
#include <math.h>
#include "./types.h"
#include "../tree_lib/tree_header.h"


#define _NUM(x) NewNode(num, Double_to_int((double)x), NULL, NULL)

#define  _LN(tree1)        Tree1ArgFunc(tree1, op_ln)
#define _SIN(tree1)        Tree1ArgFunc(tree1, op_sin)
#define _COS(tree1)        Tree1ArgFunc(tree1, op_cos)

#define _ADD(tree1, tree2) Tree2ArgFunc(tree1, tree2, op_add)
#define _MUL(tree1, tree2) Tree2ArgFunc(tree1, tree2, op_mul)
#define _SUB(tree1, tree2) Tree2ArgFunc(tree1, tree2, op_sub)
#define _DIV(tree1, tree2) Tree2ArgFunc(tree1, tree2, op_div)
#define _POW(tree1, tree2) Tree2ArgFunc(tree1, tree2, op_pow)
#define _LOG(tree1, tree2) Tree2ArgFunc(tree1, tree2, op_log)

#define _CL tree->left
#define _CR tree->right
#define _DL DiffTree_internal(tree->left,  tree_root, file)
#define _DR DiffTree_internal(tree->right, tree_root, file)

uint64_t MakeHashOfStr(const char *str);
uint64_t Double_to_int(double d);
bool GetOpId(char *str, Operations *operation);
const char *GetTextFormOp(Operations operation);
const int Number_Letters = 26;

Tree_math_t *Read_MathTree_FromFile(char *file_name);
Tree_math_t *ParserTree_to_MathTree(Tree_t *tree);
void ParserTree_str(char *str, Value_types *type, Value_t *value);

void WriteMathTreeToFile(char *file_name, Tree_math_t *tree);
void WriteMathNodeToFile(FILE *pfile, Tree_math_t *tree);

Tree_math_t *NewNode(Value_types type, uint64_t value, Tree_math_t *left, Tree_math_t *right);
Tree_math_t *DiffTree(Tree_math_t *tree);
Tree_math_t *DiffTree_internal(Tree_math_t *tree);
Tree_math_t *CopyMathTree(const Tree_math_t *tree);
Tree_math_t *Tree1ArgFunc(Tree_math_t *tree1, Operations operation);
Tree_math_t *Tree2ArgFunc(Tree_math_t *tree1, Tree_math_t *tree2, Operations operation);
void DeleteMathNodeAsRoot(Tree_math_t *node);

bool *GetAllVarInMathTree(Tree_math_t *tree);
void GetAllVar_internal(Tree_math_t *tree, bool *all_letters);

int my_isnan(double x);

struct HashOp
{
    uint64_t hash;
    Operations op;
};

#endif