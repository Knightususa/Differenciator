#ifndef SIMPLIFY_H
#define SIMPLIFY_H

#include <cmath>
#include "./math_tree.h"

#define EPSILON 0.00001

Tree_math_t *SimplifyMathTree(Tree_math_t *tree);
Tree_math_t *SimplifyMathTree_internal(Tree_math_t *tree, bool *isEdit);

Tree_math_t *SimplifyAdd_Sub(Tree_math_t *tree, bool *isEdit);
Tree_math_t *SimplifyMul(Tree_math_t *tree, bool *isEdit);
Tree_math_t *SimplifyDiv(Tree_math_t *tree, bool *isEdit);

bool IsNum(Tree_math_t *tree);
bool IsEqualNum(Tree_math_t *tree, double x);
bool IsEqualDouble(double x1, double x2);

#endif 