#include "../include/simplify.h"
#include "../include/latex_func.h"

#define L_0 IsEqualNum(tree->left, 0)
#define L_1 IsEqualNum(tree->left, 1)
#define R_0 IsEqualNum(tree->right, 0)
#define R_1 IsEqualNum(tree->right, 1)
#define R_NUM IsNum(tree->right)
#define L_NUM IsNum(tree->left)


void SimplifyMathTree(Tree_math_t *tree, char *out_raw, char *out_log, int dump_count)
{
    yaissert(tree);
    yaissert(out_raw);
    yaissert(out_log);

    flags flag = {.isEdit = false, .simpl_rule = rule_none};
    char *file_name = MkFileNameByKeys(out_raw, dump_count, ".tex");
    $(file_name);
    FILE *file = StartTexFile(file_name);
    AddToTexFile(file, NULL, "Упростим выражение\n");

    do
    {
        flag.isEdit = false;
        SimplifyMathTree_internal(tree, tree, &flag, file);
    }while(flag.isEdit);
    EndTexFile(file);
    CompileTexFile(file_name, out_raw, out_log);
}

void SimplifyMathTree_internal(Tree_math_t *tree, Tree_math_t *tree_root, flags *flag, FILE *file)
{
    yaissert(tree_root);
    yaissert(flag);
    yaissert(file);
    if(tree == NULL)
        return;
        
    flag->simpl_rule = rule_none;
    if(tree->type == op)
    {
        switch(tree->val.op)
        {
            case op_add:
                SimplifyAdd(tree, flag);
                break;

            case op_sub:
                SimplifySub(tree, flag);
                break;

            case op_mul:
                SimplifyMul(tree, flag);
                break;

            case op_div:
                SimplifyDiv(tree, flag);
                break;

            case op_pow:
                SimplifyPow(tree, flag);
                break;

            case op_log:
                SimplifyLog(tree, flag);
                break;

            case op_ln:
                SimplifyLn(tree, flag);
                break;

            case op_sin:
                SimplifySin(tree, flag);
                break;

            case op_cos:
                SimplifyCos(tree, flag);
                break;
            
            default:
                printf("Invalid operation in Simplify %s\n", GetTextFormOp(tree->val.op));
                break;
        }
    }
    GeneratePhraseToTexFile(tree_root, file, flag);

    SimplifyMathTree_internal(_CL, tree_root, flag, file);    
    GeneratePhraseToTexFile(tree_root, file, flag);

    SimplifyMathTree_internal(_CR, tree_root, flag, file);                                              
    GeneratePhraseToTexFile(tree_root, file, flag);
}

void GeneratePhraseToTexFile(Tree_math_t *tree_root, FILE *file, flags *flag)
{
    if(flag->simpl_rule != rule_none)
    {
        AddToTexFile(file, tree_root, GenerateSimplPhrase(flag->simpl_rule));
        flag->simpl_rule = rule_none;
    }
}


void SimplifyAdd(Tree_math_t *tree, flags *flag)
{
    yaissert(tree);
    yaissert(flag);
    
    if(L_0)
    {
        flag->isEdit = true;
        PullOut_childVal_toParent(tree, _CR);
        flag->simpl_rule = rule_add_zero;
    }

    else if(R_0)
    {
        flag->isEdit = true;
        PullOut_childVal_toParent(tree, _CL);
        flag->simpl_rule = rule_add_zero;
    }

    else if(L_NUM && R_NUM)
    {
        double res = tree->left->val.num;
        res += tree->right->val.num;

        tree->left->val.num += tree->right->val.num;
        PullOut_childVal_toParent(tree, _CL);
        flag->isEdit = true;
        flag->simpl_rule = rule_add_const;
    }
}

void SimplifySub(Tree_math_t *tree, flags *flag)
{
    yaissert(tree);
    yaissert(flag);

    if(L_0)
    {
        tree->type = op;
        tree->val.op = op_mul;
        tree->left->val.num = -1;
        flag->isEdit = true;
        flag->simpl_rule = rule_zero_sub;
    }

    else if(R_0)
    {
        PullOut_childVal_toParent(tree, _CL);
        flag->isEdit = true;
        flag->simpl_rule = rule_sub_zero;
    }

    else if(L_NUM && R_NUM)
    {       
        tree->left->val.num -= tree->right->val.num;
        PullOut_childVal_toParent(tree, _CL);
        flag->isEdit = true;
        flag->simpl_rule = rule_sub_const;
    }
}

void SimplifyMul(Tree_math_t *tree, flags *flag)
{
    yaissert(tree);
    yaissert(flag);

    if(L_1)
    {
        PullOut_childVal_toParent(tree, _CR);
        flag->isEdit = true;
        flag->simpl_rule = rule_mul_one;
    }

    else if(R_1)
    {
        PullOut_childVal_toParent(tree, _CL);
        flag->isEdit = true;
        flag->simpl_rule = rule_mul_one;
    }
    
    else if(L_0 || R_0)
    {
        DeleteMathNodeAsRoot(tree->left);
        DeleteMathNodeAsRoot(tree->right);
        
        tree->left = NULL;
        tree->right = NULL;

        tree->type = num;
        tree->val.num = 0;

        flag->isEdit = true; 
        flag->simpl_rule = rule_mul_zero;
    }

    else if(L_NUM && R_NUM)
    {
        tree->left->val.num *= tree->right->val.num;
        PullOut_childVal_toParent(tree, _CL);
        flag->isEdit = true;
        flag->simpl_rule = rule_mul_const;
    }
}

void SimplifyDiv(Tree_math_t *tree, flags *flag)
{
    yaissert(tree);
    yaissert(flag);

    if(L_0 && !R_0)
    {
        DeleteMathNodeAsRoot(tree->right);
        PullOut_childVal_toParent(tree, _CL);

        flag->isEdit = true;
        flag->simpl_rule = rule_zero_div;
    }

    else if(R_1)
    {
        PullOut_childVal_toParent(tree, _CL);
        flag->isEdit = true;
        flag->simpl_rule = rule_div_one;
    }

    else if(L_NUM && R_NUM && !R_0)
    {
        tree->left->val.num /= tree->right->val.num;
        PullOut_childVal_toParent(tree, _CL);
        flag->isEdit = true;
        flag->simpl_rule = rule_div_const;
    }
}

void SimplifyPow(Tree_math_t *tree, flags *flag)
{
    yaissert(tree);
    yaissert(flag);

    if(L_NUM && R_NUM)
    {
        tree->left->val.num = pow(tree->left->val.num, tree->right->val.num);
        PullOut_childVal_toParent(tree, _CL);
        flag->isEdit = true;
        flag->simpl_rule = rule_pow_const;
    }

    else if(R_1)
    {
        PullOut_childVal_toParent(tree, _CL);

        flag->isEdit = true;
        flag->simpl_rule = rule_pow_one;
    }

    else if(R_0)
    {
        tree->right->val.num = 1.0;
        DeleteMathNodeAsRoot(_CL);
        PullOut_childVal_toParent(tree, _CR);
        flag->isEdit = true;
        flag->simpl_rule = rule_pow_zero;
    }
}

void SimplifyLog(Tree_math_t *tree, flags *flag)
{
    yaissert(tree);
    yaissert(flag);

    if(L_NUM && R_NUM)
    {
        tree->left->val.num = log(tree->left->val.num)/log(tree->right->val.num);
        PullOut_childVal_toParent(tree, _CL);
        flag->isEdit = true;
        flag->simpl_rule = rule_log_const;
    }
}

void SimplifyLn(Tree_math_t *tree, flags *flag)
{
    yaissert(tree);
    yaissert(flag);

    if(R_NUM)
    {
        tree->right->val.num = log(tree->right->val.num);
        PullOut_childVal_toParent(tree, _CR);
        flag->isEdit = true;
        flag->simpl_rule = rule_ln_const;
    }

    else if(R_1)
    {
        tree->right->val.num = 0.0;
        PullOut_childVal_toParent(tree, _CR);

        flag->isEdit = true;
        flag->simpl_rule = rule_ln_one;
    }
}

void SimplifySin(Tree_math_t *tree, flags *flag)
{
    yaissert(tree);
    yaissert(flag);

    if(L_NUM && R_NUM)
    {
        tree->right->val.num = sin(tree->right->val.num);
        PullOut_childVal_toParent(tree, _CR);
        flag->isEdit = true;
        flag->simpl_rule = rule_sin_const;
    }
}

void SimplifyCos(Tree_math_t *tree, flags *flag)
{
    yaissert(tree);
    yaissert(flag);

    if(L_NUM && R_NUM)
    {
        tree->right->val.num = cos(tree->right->val.num);
        PullOut_childVal_toParent(tree, _CR);
        flag->isEdit = true;
        flag->simpl_rule = rule_cos_const;
    }
}

void PullOut_childVal_toParent(Tree_math_t *parent, Tree_math_t *child)
{
    yaissert(child);
    yaissert(parent);

    parent->type = child->type;
    parent->val.raw = child->val.raw;

    parent->left = child->left;
    parent->right = child->right;
    
    free(child);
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