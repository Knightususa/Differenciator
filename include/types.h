#ifndef TYPES_H
#define TYPES_H

#include <stddef.h> 

#define OP_LIST(X_MACRO)\
    X_MACRO(add, +)\
    X_MACRO(sub, -)\
    X_MACRO(mul, *)\
    X_MACRO(div, /)\
    X_MACRO(pow, ^)\
    X_MACRO(log, log)\
    X_MACRO(ln, ln)\
    X_MACRO(sin, sin)\
    X_MACRO(cos, cos)

#define STR(x) #x

enum Value_types
{
    num,
    var,
    op
};


enum Operations
{
    #define X_MACRO(name, text_form) op_##name,
    OP_LIST(X_MACRO)
    #undef X_MACRO

    op_count,
};

union Value_t
{
    uint64_t raw;
    Operations op;
    int var;
    double num;
};

struct Tree_math_t
{
    Value_types type;
    Value_t val;
    Tree_math_t *left;
    Tree_math_t *right;
};

#endif