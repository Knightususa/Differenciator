#include "../include/math_tree.h"
#include "../include/types.h"

//----------------------------------------------------------
#ifndef CREATE_TABLE_OF_HASHES
#define CREATE_TABLE_OF_HASHES

#define X_MACRO(name, text_form, tex_form, argc)\
    {.hash = MakeHashOfStr(STR(text_form)), .op = op_##name},
const HashOp HashesOp[op_count] = 
{
    OP_LIST(X_MACRO)
};
#undef X_MACRO

#endif
//----------------------------------------------------------

Tree_math_t *Read_MathTree_FromFile(char *file_name)
{
    yaissert(file_name);

    Tree_t *tree = ReadTreeFromFile(file_name);
    Tree_math_t *tree_dif = ParserTree_to_MathTree(tree);
    DeleteNodeAsRoot(tree);
    return tree_dif;
}

Tree_math_t *ParserTree_to_MathTree(Tree_t *tree)
{
    if(tree == NULL)
        return NULL;

    Value_types type;
    Value_t value;
    value.raw = 0;

    ParserTree_str(tree->value, &type, &value);
    Tree_math_t *tree_dif = NewNode(type, value.raw, NULL, NULL);

    Tree_math_t *left = ParserTree_to_MathTree(tree->left);
    Tree_math_t *right = ParserTree_to_MathTree(tree->right);
        
    tree_dif->left = left;
    tree_dif->right = right;
    return tree_dif;
}

void ParserTree_str(char *str, Value_types *type, Value_t *value)
{
    yaissert(str);
    yaissert(type);
    yaissert(value);

    Operations operation;
    if(GetOpId(str, &operation))
    {
        *type = op;
        value->op = operation;
    }

    else if('0' <= str[0] && str[0] <= '9')
    {
        *type = num;
        value->num = atoi(str);
    }
    
    else
    {
        *type = var;
        value->var = (str[0] - 'a');
    }
}

bool GetOpId(char *str, Operations *operation)
{
    yaissert(str);
    yaissert(operation);

    uint64_t hash = MakeHashOfStr(str);
    for(int i = 0; i < op_count; i++)
    {
        if(hash == HashesOp[i].hash)
        {
            *operation = HashesOp[i].op;
            return true;
        }
    }
    return false;
}

uint64_t MakeHashOfStr(const char *str)
{
    yaissert(str);

    size_t len = 8;
    size_t str_len = strlen(str);
    if(str_len < 8)
        len = str_len;
    
    uint64_t hash = 0;
    for(size_t i = 0; i < len; i++)
        hash |= (str[i] << i);
    // printf("str = %s\nhash = %lli\n", str, hash);
    return hash;
}

void WriteMathTreeToFile(char *file_name, Tree_math_t *tree)
{
    yaissert(file_name);
    yaissert(tree);
    FILE *pfile = safe_fopen(file_name, "w");

    WriteMathNodeToFile(pfile, tree);
    fclose(pfile);
}

void WriteMathNodeToFile(FILE *pfile, Tree_math_t *tree)
{
    yaissert(pfile);
    yaissert(tree);
    fprintf(pfile, "(");

    if(tree->left != NULL)
        WriteMathNodeToFile(pfile, tree->left);

    switch(tree->type)
    {
        case num:
            fprintf(pfile, "%lg", tree->val.num);
            break;

        case var:
            fprintf(pfile, "%c", 'a' + tree->val.var);
            break;

        case op:
        {
            const char *op_name = GetTextFormOp(tree->val.op);
            fprintf(pfile, "%s", op_name);
            break;
        }

        default:
            printf("Invalid type <%i>\n", tree->type);
            break;
    }

    if(tree->right != NULL)
        WriteMathNodeToFile(pfile, tree->right);
            
    fprintf(pfile, ")");
}

const char *GetTextFormOp(Operations operation)
{
    switch(operation)
    {
        #define X_MACRO(name, text_form, tex_form, argc)\
        case op_##name:\
            return STR(text_form);

        OP_LIST(X_MACRO)
        #undef X_MACRO

        default:
            printf("Invalid operation %i\n", operation);
            return NULL;
    }
}

Tree_math_t *NewNode(Value_types type, uint64_t value, Tree_math_t *left, Tree_math_t *right)
{
    Tree_math_t *tree = (Tree_math_t *)safe_calloc(1, sizeof(Tree_math_t));
    tree->type = type;
    tree->val.raw = value;
    tree->left = left;
    tree->right = right;
    return tree;
}

uint64_t Double_to_int(double d)
{
    uint64_t b;
    memcpy(&b, &d, sizeof(b));
    return b;
}

Tree_math_t *DiffTree(Tree_math_t *tree)
{
    yaissert(tree);

    Tree_math_t *tree_new = DiffTree_internal(tree);
    DeleteMathNodeAsRoot(tree);

    return tree_new;
}

Tree_math_t *DiffTree_internal(Tree_math_t *tree)
{
    yaissert(tree);
    //ADD LOG FILE IF DONT HAVE ENOUGH ARG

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

Tree_math_t *CopyMathTree(Tree_math_t *tree)
{
    if(tree == NULL)
        return NULL;

    Tree_math_t *tree_copy = NewNode(tree->type, tree->val.raw, NULL, NULL);
    Tree_math_t *left = CopyMathTree(tree->left);
    Tree_math_t *right = CopyMathTree(tree->right);
    tree_copy->left = left;
    tree_copy->right = right;
    return tree_copy;
}

Tree_math_t *Tree1ArgFunc(Tree_math_t *tree1, Operations operation)
{
    yaissert(tree1);

    Tree_math_t *tree1_copy = CopyMathTree(tree1);

    Tree_math_t *tree = NewNode(op, operation, NULL, tree1_copy);
    return tree;
}


Tree_math_t *Tree2ArgFunc(Tree_math_t *tree1, Tree_math_t *tree2, Operations operation)
{
    yaissert(tree1);
    yaissert(tree2);

    Tree_math_t *tree1_copy = CopyMathTree(tree1);
    Tree_math_t *tree2_copy = CopyMathTree(tree2);

    Tree_math_t *tree = NewNode(op, operation, tree1_copy, tree2_copy);
    return tree;
}

void DeleteMathNodeAsRoot(Tree_math_t *node)
{
    yaissert(node);

    if(node->left != NULL)
        DeleteMathNodeAsRoot(node->left);

    if(node->right != NULL)
        DeleteMathNodeAsRoot(node->right);

    free(node);
}