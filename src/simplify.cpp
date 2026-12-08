#include "../include/simplify.h"

#define L_0 IsEqualNum(tree->left, 0)
#define L_1 IsEqualNum(tree->left, 1)
#define R_0 IsEqualNum(tree->right, 0)
#define R_1 IsEqualNum(tree->right, 1)
#define R_NUM IsNum(tree->right)
#define L_NUM IsNum(tree->left)


Tree_math_t *SimplifyMathTree(Tree_math_t *tree)
{
    bool isEdit = false;
    do
    {
        isEdit = false;
        tree = SimplifyMathTree_internal(tree, &isEdit);
    }while(isEdit);
    return tree;
}

Tree_math_t *SimplifyMathTree_internal(Tree_math_t *tree, bool *isEdit)
{
    yaissert(isEdit);
    if(tree == NULL)
        return NULL;

    if(tree->type == op)
    {
        switch(tree->val.op)
        {
            case op_add:
            case op_sub:
                tree = SimplifyAdd_Sub(tree, isEdit);
                break;

            case op_mul:
                tree = SimplifyMul(tree, isEdit);
                break;

            case op_div:
                tree = SimplifyDiv(tree, isEdit);
                break;
            
            default:
                printf("Invalid operation in Simplify %i\n", tree->val.op);
                break;
        }
    }
    _CL = SimplifyMathTree_internal(_CL,  isEdit);
    _CR = SimplifyMathTree_internal(_CR, isEdit);
    return tree;
}

Tree_math_t *SimplifyAdd_Sub(Tree_math_t *tree, bool *isEdit)
{
    yaissert(isEdit);
    Tree_math_t *tree_new = NULL;
    if(L_0)
    {
        tree_new = CopyMathTree(_CR);
        *isEdit = true;
    }

    else if(R_0)
    {
        tree_new = CopyMathTree(_CL);
        *isEdit = true;
    }

    else if(L_NUM && R_NUM)
    {
        double res = tree->left->val.num;
        if(tree->val.op == op_add)
            res += tree->right->val.num;
        else 
            res -= tree->right->val.num;
            
        tree_new = _NUM(res);
        *isEdit = true;
    }

    else
        tree_new = CopyMathTree(tree);

    DeleteMathNodeAsRoot(tree);
    return tree_new;
}

Tree_math_t *SimplifyMul(Tree_math_t *tree, bool *isEdit)
{
    yaissert(isEdit);
    Tree_math_t *tree_new = NULL;

    if(L_1)
    {
        tree_new = CopyMathTree(_CR);
        *isEdit = true;
    }

    else if(R_1)
    {
        tree_new = CopyMathTree(_CL);
        *isEdit = true;
    }
    
    else if(L_0 || R_0)
    {
        tree_new = _NUM(0.0);
        *isEdit = true; 
    }

    else if(L_NUM && R_NUM)
    {
        tree_new = _NUM(tree->left->val.num * tree->right->val.num);
        *isEdit = true;
    }

    else
        tree_new = CopyMathTree(tree);

    DeleteMathNodeAsRoot(tree);
    return tree_new;
}

Tree_math_t *SimplifyDiv(Tree_math_t *tree, bool *isEdit)
{
    yaissert(isEdit);

    Tree_math_t *tree_new = NULL;
    if(L_0)
    {
        tree_new = _NUM(0);
        *isEdit = true;
    }

    else if(L_NUM && R_NUM && !R_0)
    {
        tree_new = _NUM(tree->left->val.num / tree->right->val.num);
        *isEdit = true;
    }

    else
        tree_new = CopyMathTree(tree);

    DeleteMathNodeAsRoot(tree);
    return tree_new;
}

bool IsNum(Tree_math_t *tree)
{
    if(tree != NULL && tree->type == num)
        return true;
    return false;
}

bool IsEqualNum(Tree_math_t *tree, double x)
{
    if(tree != NULL && tree->type == num)
        if(IsEqualDouble(x, tree->val.num))
            return true;
    return false;
}

bool IsEqualDouble(double x1, double x2)
{
    if(abs(x1 - x2) < EPSILON)
        return true;
    return false;
}


#undef R_1
#undef L_0
#undef L_1
#undef R_0
#undef R_NUM
#undef L_NUM