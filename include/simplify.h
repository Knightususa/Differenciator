#ifndef SIMPLIFY_H
#define SIMPLIFY_H

#include <cmath>
#include "./math_tree.h"
#include "./phrases.h"

#define EPSILON 0.00001

const double chance_of_silence = 20;

Tree_math_t *SimplifyMathTree(Tree_math_t *tree, char *out_raw, int name_key);
Tree_math_t *SimplifyMathTree_internal(Tree_math_t *tree, Tree_math_t *tree_root, bool *isEdit, char *out_raw, int name_key, int *name_key_internal, SimplRule *simpl_rule);
void GenerateTexFile(char *out_raw, int name_key, int *name_key_internal, Tree_math_t *tree, SimplRule *simpl_rule);
char *MkFileNameByKeys(char *out_raw, int name_key, int name_key_internal);

Tree_math_t *SimplifyAdd(Tree_math_t *tree, bool *isEdit, SimplRule *simpl_rule);
Tree_math_t *SimplifySub(Tree_math_t *tree, bool *isEdit, SimplRule *simpl_rule);
Tree_math_t *SimplifyMul(Tree_math_t *tree, bool *isEdit, SimplRule *simpl_rule);
Tree_math_t *SimplifyDiv(Tree_math_t *tree, bool *isEdit, SimplRule *simpl_rule);

bool IsNum(Tree_math_t *tree);
bool IsEqualNum(Tree_math_t *tree, double x);
bool IsEqualDouble(double x1, double x2);

#endif 