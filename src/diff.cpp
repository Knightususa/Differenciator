#include "../include/diff.h"

Tree_math_t *DiffTree(Tree_math_t *tree, char *out_raw, int dump_count)
{
    yaissert(tree);

    char *file_name = MkFileNameByKeys(out_raw, dump_count);
    FILE *file = StartTexFile(file_name);
    Tree_math_t *tree_new = DiffTree_internal(tree, file);
    EndTexFile(file);
    return tree_new;
}

Tree_math_t *DiffTree_internal(Tree_math_t *tree, FILE *file)
{
    yaissert(tree);
    //ADD LOG FILE IF DONT HAVE ENOUGH ARG

    AddToTexFile(file, tree, GenerateDiffPhrase(tree->type, tree->val.op));
    switch(tree->type)
    {
        case num:
            return _NUM(0.0);

        case var:
        return _NUM(1.0);
        
        case op:
            switch(tree->val.op)
            {
                case op_add:    return _ADD(_DL, _DR);
                case op_sub:    return _SUB(_DL, _DR);
                case op_mul:    return _ADD(_MUL(_DL, _CR), _MUL(_CL, _DR));
                case op_div:    return _DIV(_SUB(_MUL(_DL, _CR), _MUL(_CL, _DR)), _POW(_CR, _NUM(2.0)));
                case op_pow:    return _MUL(_POW(_CL, _CR), _ADD(_MUL(_DR, _LN(_CL)), _MUL(_CR, _DIV(_DL, _CL))));
                case op_log:    return _DIV(_DR, _MUL(_LN(_CL), _CR));
                case op_ln:     return _MUL(_DIV(_NUM(1.0), _CR), _DR);
                case op_sin:    return _MUL(_COS(_CR), _DR);
                case op_cos:    return _MUL(_MUL(_SIN(_CR), _DR), _NUM(-1));
                default:
                    printf("Invalid operation %i\n", tree->val.op);
                    return NULL;
            }
        
        default:
            printf("Invalid type\n");
            return NULL;
    }
}

