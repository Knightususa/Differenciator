#ifndef SIMPLIFY_H
#define SIMPLIFY_H

#include <cmath>
#include "./math_tree.h"
#include "./phrases.h"
#include "./latex_func.h"
#include "./graphviz_func.h"

#define EPSILON 0.00001

const double chance_of_silence = 20;

struct flags
{
    bool isEdit;
    SimplRule simpl_rule;
};


void SimplifyMathTree(Tree_math_t *tree, char *out_raw = NULL, char *out_log = NULL, int dump_count = 0);
void SimplifyMathTree_internal(Tree_math_t *tree, Tree_math_t *tree_root, flags *flag, FILE *file);
void GeneratePhraseToTexFile(Tree_math_t *tree_root, FILE *file, flags *flag);

void Simplify_add(Tree_math_t *tree, flags *flag);
void Simplify_sub(Tree_math_t *tree, flags *flag);
void Simplify_mul(Tree_math_t *tree, flags *flag);
void Simplify_div(Tree_math_t *tree, flags *flag);
void Simplify_pow(Tree_math_t *tree, flags *flag);
void Simplify_log(Tree_math_t *tree, flags *flag);
void Simplify_ln(Tree_math_t *tree, flags *flag);
void Simplify_sin(Tree_math_t *tree, flags *flag);
void Simplify_cos(Tree_math_t *tree, flags *flag);

void PullOut_childVal_toParent(Tree_math_t *parent, Tree_math_t *child);

bool IsNum(Tree_math_t *tree);
bool IsEqualNum(Tree_math_t *tree, double x);
bool IsEqualDouble(double x1, double x2);

double CalculateTreeMath(const Tree_math_t *tree, double *vars, char *out_raw, int dump_count);
void SubstituteVar(Tree_math_t *tree, double *vars);

#endif 