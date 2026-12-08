#ifndef TYPES_H
#define TYPES_H

#include <stddef.h> 

  //X_MACRO(name,   text_form,  tex_form,     argc)
#define OP_LIST(X_MACRO)\
    X_MACRO(add,        +,          +,          2)\
    X_MACRO(sub,        -,          -,          2)\
    X_MACRO(mul,        *,          cdot,       2)\
    X_MACRO(div,        /,          over,       2)\
    X_MACRO(pow,        ^,          ^,          2)\
    X_MACRO(log,        log,        log,        2)\
    X_MACRO(ln,         ln,         ln,         1)\
    X_MACRO(sin,        sin,        sin,        1)\
    X_MACRO(cos,        cos,        cos,        1)
//Edit array iskl / of latex
#define STR(x) #x

enum Value_types
{
    num,
    var,
    op
};


enum Operations
{
    #define X_MACRO(name, text_form, tex_form, argc) op_##name,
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