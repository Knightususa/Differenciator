#ifndef DIFF_H
#define DIFF_H

#include "./math_tree.h"
#include "./latex_func.h"
#include "./phrases.h"

Tree_math_t *DiffTree(Tree_math_t *tree, char *out_raw, char *out_log, int dump_count);
Tree_math_t *DiffTree_internal(Tree_math_t *tree, Tree_math_t *tree_root, FILE *file);

#endif