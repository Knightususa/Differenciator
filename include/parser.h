#ifndef PARSER_H
#define PARSER_H

#include "../include/math_tree.h"

enum Action
{
    action_diff = 0,
    action_simpl,
    action_calc,
    action_open,
    action_close
};

Action ParserAction();

double *InputVar(Tree_math_t *tree, char **all_var_text_in = NULL);
double GetVarValue(int var);

void ClearBuf();

#endif