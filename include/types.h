#ifndef TYPES_H
#define TYPES_H

#include <stddef.h> 

enum Value_types
{
    num,
    var,
    op
};

enum Operations
{
    op_add,
    op_sub,
    op_mul,
    op_div,
    op_pow,
    op_log,
    op_ln
};

union Value_t
{
    size_t raw;
    Operations op;
    int var;
    double num;
};

struct Tree_dif_t
{
    Value_types type;
    Value_t val;
    Tree_dif_t *left;
    Tree_dif_t *right;
};

#endif