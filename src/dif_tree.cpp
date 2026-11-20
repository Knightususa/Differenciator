#include "../include/dif_tree.h"
#include "../include/types.h"

Tree_dif_t *Read_DifTree_FromFile(char *file_name)
{
    yaissert(file_name);

    Tree_t *tree = ReadTreeFromFile(file_name);
    Tree_dif_t *tree_dif = ParserTree_to_DifTree(tree);
    return tree_dif;
}

Tree_dif_t *ParserTree_to_DifTree(Tree_t *tree)
{
    yaissert(tree);

    Value_types type;
    Value_t value;
    value.raw = 0;
    char first_char = *(tree->value);

    switch(first_char)
    {
        case '+':
            value.op = op_add;
            type = op;
            break;

        case '-':
            value.op = op_sub;
            type = op;
            break;
            
        case '*':
            value.op = op_mul;
            type = op;
            break;
            
        case '/':
            value.op = op_div;
            type = op;
            break;
            
        case '^':
            value.op = op_pow;
            type = op;
            break;
            
        default:
            if('0' <= first_char && first_char <= '9')
            {
                type = num;
                value.num = atoi(tree->value);
            }
            else
            {
                type = var;
                value.var = (first_char - 'a');
            }
    }
    Tree_dif_t *tree_dif = NewNode(type, value.raw, NULL, NULL);

    Tree_dif_t *left  = NULL;
    Tree_dif_t *right = NULL;
    if(tree->left != NULL)
        left = ParserTree_to_DifTree(tree->left);

    if(tree->right != NULL)
        right = ParserTree_to_DifTree(tree->right);
        
    tree_dif->left = left;
    tree_dif->right = right;
    return tree_dif;
}

Tree_dif_t *NewNode(Value_types type, size_t value, Tree_dif_t *left, Tree_dif_t *right)
{
    Tree_dif_t *tree = (Tree_dif_t *)safe_calloc(1, sizeof(Tree_dif_t));
    tree->type = type;
    tree->val.raw = value;
    tree->left = left;
    tree->right = right;
    return tree;
}

Tree_dif_t *DiffTree(Tree_dif_t *tree)
{
    yaissert(tree);

    switch(tree->type)
    {
        case num:
            return _NUM(0);

        case var:
            return _NUM(1);

        case op:
            switch(tree->val.op)
            {
                case op_add:    return _ADD(_DL, _DR);
                case op_sub:    return _SUB(_DL, _DR);
                case op_mul:    return _ADD(_MUL(_DL, _CR), _MUL(_CL, _DR));
                case op_div:    return _DIV(_SUB(_MUL(_DL, _CR), _MUL(_CL, _DR)), _POW(_CR, _NUM(2)));
                case op_pow:    return _MUL(_POW(_CL, _CR), _ADD(_MUL(_DR, _LN(_CL)), _MUL(_CR, _DIV(_DL, _CL))));
            }
        
        default:
            return NULL;
    }
}

Tree_dif_t *CopyDifTree(Tree_dif_t *tree)
{
    if(tree == NULL)
        return NULL;

    Tree_dif_t *tree_copy = NewNode(tree->type, tree->val.raw, NULL, NULL);
    Tree_dif_t *left = CopyDifTree(tree->left);
    Tree_dif_t *right = CopyDifTree(tree->right);
    tree_copy->left = left;
    tree_copy->right = right;
    return tree_copy;
}

Tree_dif_t *Tree1ArgFunc(Tree_dif_t *tree1, Operations operation)
{
    yaissert(tree1);

    Tree_dif_t *tree1_copy = CopyDifTree(tree1);

    Tree_dif_t *tree = NewNode(op, operation, NULL, tree1_copy);
    return tree;
}


Tree_dif_t *Tree2ArgFunc(Tree_dif_t *tree1, Tree_dif_t *tree2, Operations operation)
{
    yaissert(tree1);
    yaissert(tree2);

    Tree_dif_t *tree1_copy = CopyDifTree(tree1);
    Tree_dif_t *tree2_copy = CopyDifTree(tree2);

    Tree_dif_t *tree = NewNode(op, operation, tree1_copy, tree2_copy);
    return tree;
}
