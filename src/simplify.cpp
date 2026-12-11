#include "../include/simplify.h"
#include "../include/latex_func.h"

#define L_0 IsEqualNum(tree->left, 0)
#define L_1 IsEqualNum(tree->left, 1)
#define R_0 IsEqualNum(tree->right, 0)
#define R_1 IsEqualNum(tree->right, 1)
#define R_NUM IsNum(tree->right)
#define L_NUM IsNum(tree->left)


Tree_math_t *SimplifyMathTree(Tree_math_t *tree, char *out_raw, int name_key)
{
    int name_key_internal = 0;
    SimplRule simpl_rule = rule_none;
    bool isEdit = false;
    do
    {
        isEdit = false;
        tree = SimplifyMathTree_internal(tree, tree, &isEdit, out_raw, name_key, &name_key_internal, &simpl_rule);
    }while(isEdit);
    return tree;
}

Tree_math_t *SimplifyMathTree_internal(Tree_math_t *tree, Tree_math_t *tree_root, bool *isEdit, char *out_raw, int name_key, int *name_key_internal, SimplRule *simpl_rule)
{
    yaissert(simpl_rule);
    yaissert(out_raw);
    yaissert(name_key_internal);
    yaissert(tree_root);
    yaissert(isEdit);
    if(tree == NULL)
        return NULL;

    $(GetTextFormOp(tree->val.op));
        
    *simpl_rule = rule_none;

    Tree_math_t *old_tree = tree;

    if(tree->type == op)
    {
        switch(tree->val.op)
        {
            case op_add:
                tree = SimplifyAdd(tree, isEdit, simpl_rule);
                break;

            case op_sub:
                tree = SimplifySub(tree, isEdit, simpl_rule);
                break;

            case op_mul:
                tree = SimplifyMul(tree, isEdit, simpl_rule);
                break;

            case op_div:
                tree = SimplifyDiv(tree, isEdit, simpl_rule);
                break;
            
            default:
                printf("Invalid operation in Simplify %s\n", GetTextFormOp(tree->val.op));
                break;
        }
    }

    if(old_tree == tree_root)
        tree_root = tree;

    if(*simpl_rule != rule_none)
    {
        GenerateTexFile(out_raw, name_key, name_key_internal, tree_root, simpl_rule);
    }

    _CL = SimplifyMathTree_internal(_CL, tree_root,  isEdit, out_raw, name_key, name_key_internal, simpl_rule);
    
    if(*simpl_rule != rule_none)
    {
        GenerateTexFile(out_raw, name_key, name_key_internal, tree_root, simpl_rule);
    }

    _CR = SimplifyMathTree_internal(_CR, tree_root, isEdit, out_raw, name_key, name_key_internal, simpl_rule);                                              

    if(*simpl_rule != rule_none)
    {
        GenerateTexFile(out_raw, name_key, name_key_internal, tree_root, simpl_rule);
    }

    return tree;
}

void GenerateTexFile(char *out_raw, int name_key, int *name_key_internal, Tree_math_t *tree, SimplRule *simpl_rule)
{
    yaissert(out_raw);
    yaissert(name_key_internal);
    yaissert(tree);
    yaissert(simpl_rule);

    char *file_name = MkFileNameByKeys(out_raw, name_key, *name_key_internal);
    *name_key_internal += 1;

    $(file_name);

    MkTexFileTree(file_name, tree, GenerateSimplPhrase(*simpl_rule));
    *simpl_rule = rule_none;
}

char *MkFileNameByKeys(char *out_raw, int name_key, int name_key_internal)
{
    yaissert(out_raw);

    char buf1[8] = {};
    snprintf(buf1, sizeof(buf1), "%d", name_key);

    char buf2[8] = {};
    snprintf(buf2, sizeof(buf2), "%d", name_key_internal);

    char *file_name = (char *)safe_calloc(strlen(out_raw) + strlen(buf1) + strlen(buf2) + strlen("\\_.tex") + 1, sizeof(char));
    strcpy(file_name, out_raw);
    strcat(file_name, "\\");
    strcat(file_name, buf1);
    strcat(file_name, "_");
    strcat(file_name, buf2);
    strcat(file_name, ".tex");

    return file_name;
}


Tree_math_t *SimplifyAdd(Tree_math_t *tree, bool *isEdit, SimplRule *simpl_rule)
{
    yaissert(isEdit);
    Tree_math_t *tree_new = NULL;
    if(L_0)
    {
        *isEdit = true;
        tree_new = CopyMathTree(_CR);
        *simpl_rule = rule_add_zero;
    }

    else if(R_0)
    {
        tree_new = CopyMathTree(_CL);
        *isEdit = true;
        *simpl_rule = rule_add_zero;
    }

    else if(L_NUM && R_NUM)
    {
        double res = tree->left->val.num;
        res += tree->right->val.num;

        tree_new = _NUM(res);
        *isEdit = true;
        *simpl_rule = rule_add_const;
    }

    else
        tree_new = CopyMathTree(tree);

    DeleteMathNodeAsRoot(tree);
    return tree_new;
}

Tree_math_t *SimplifySub(Tree_math_t *tree, bool *isEdit, SimplRule *simpl_rule)
{
    yaissert(isEdit);
    Tree_math_t *tree_new = NULL;
    if(L_0)
    {
        tree_new = _MUL(CopyMathTree(_CR), _NUM(-1.0));
        *isEdit = true;
        *simpl_rule = rule_zero_sub;
    }

    else if(R_0)
    {
        tree_new = CopyMathTree(_CL);
        *isEdit = true;
        *simpl_rule = rule_sub_zero;
    }

    else if(L_NUM && R_NUM)
    {
        double res = tree->left->val.num;
        res -= tree->right->val.num;
            
        tree_new = _NUM(res);
        *isEdit = true;
        *simpl_rule = rule_sub_const;
    }

    else
        tree_new = CopyMathTree(tree);

    DeleteMathNodeAsRoot(tree);
    return tree_new;
}

Tree_math_t *SimplifyMul(Tree_math_t *tree, bool *isEdit, SimplRule *simpl_rule)
{
    yaissert(isEdit);
    Tree_math_t *tree_new = NULL;

    if(L_1)
    {
        tree_new = CopyMathTree(_CR);
        *isEdit = true;
        *simpl_rule = rule_mul_one;
    }

    else if(R_1)
    {
        tree_new = CopyMathTree(_CL);
        *isEdit = true;
        *simpl_rule = rule_mul_one;
    }
    
    else if(L_0 || R_0)
    {
        tree_new = _NUM(0.0);
        *isEdit = true; 
        *simpl_rule = rule_mul_zero;
    }

    else if(L_NUM && R_NUM)
    {
        tree_new = _NUM(tree->left->val.num * tree->right->val.num);
        *isEdit = true;
        *simpl_rule = rule_mul_const;
    }

    else
        tree_new = CopyMathTree(tree);

    DeleteMathNodeAsRoot(tree);
    return tree_new;
}

Tree_math_t *SimplifyDiv(Tree_math_t *tree, bool *isEdit, SimplRule *simpl_rule)
{
    yaissert(isEdit);

    Tree_math_t *tree_new = NULL;
    if(L_0 && !R_0)
    {
        tree_new = _NUM(0);
        *isEdit = true;
        *simpl_rule = rule_zero_div;
    }

    else if(L_NUM && R_NUM && !R_0)
    {
        tree_new = _NUM(tree->left->val.num / tree->right->val.num);
        *isEdit = true;
        *simpl_rule = rule_div_const;
    }

    else if(R_1)
    {
        tree_new = CopyMathTree(_CL);
        *isEdit = true;
        *simpl_rule = rule_div_one;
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
    if(fabs(x1 - x2) < EPSILON)
        return true;
    return false;
}


#undef R_1
#undef L_0
#undef L_1
#undef R_0
#undef R_NUM
#undef L_NUM