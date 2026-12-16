#include "../include/latex_func.h"

void MkTexFileTree(char *file_name, const Tree_math_t *tree, const char *title)
{
    yaissert(file_name != NULL);
    FILE *file = safe_fopen(file_name, "w");
    fprintf(file,   "\\documentclass{article}\n"
                    "\\usepackage[utf8]{inputenc}\n"
                    "\\usepackage[russian]{babel}\n"
                    "\\usepackage{amsmath, amssymb}\n"
                    "\\usepackage{geometry}\n"
                    "\\geometry{a4paper, margin=1in}\n"
                    "\\begin{document}\n");
    if(title != NULL)
        fprintf(file, "%s\\\\\n", title);
    
    fprintf(file, "$");
    WriteMathNodeToTexFile(file, tree);
    fprintf(file, "$\n");

    fprintf(file, "\\end{document}\n");
    fclose(file);
}

FILE *StartTexFile(char *file_name)
{
    yaissert(file_name != NULL);
    FILE *file = safe_fopen(file_name, "w");
    fprintf(file,   "\\documentclass{article}\n"
                    "\\usepackage[utf8]{inputenc}\n"
                    "\\usepackage[russian]{babel}\n"
                    "\\usepackage{amsmath, amssymb}\n"
                    "\\usepackage{geometry}\n"
                    "\\geometry{a4paper, margin=1in}\n"
                    "\\begin{document}\n");

    return file;
}

void AddToTexFile(FILE *file, const Tree_math_t *tree_root, const char *title, const Tree_math_t *tree_cur)
{
    yaissert(file);

    if(title != NULL)
        fprintf(file, "%s\\\\\n", title);
    
    if(tree_root != NULL)
    {
        fprintf(file, "$");
        WriteMathNodeToTexFile(file, tree_root, tree_cur);
        fprintf(file, "$\\\\\\\\\n");
    }
}

void EndTexFile(FILE *file)
{
    yaissert(file);

    fprintf(file, "\\end{document}\n");
    fclose(file);
}

void WriteMathNodeToTexFile(FILE *pfile, const Tree_math_t *tree, const Tree_math_t *tree_cur)
{
    yaissert(pfile);
    yaissert(tree);
    fprintf(pfile, "{");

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
            switch(tree->val.op)
            {
                #define X_MACRO(name, text_form, tex_form, argc)\
                case op_##name:\
                    WriteOp(pfile, tree, tree_cur, op_##name, argc);\
                    break;
                OP_LIST(X_MACRO)
                #undef X_MACRO
                
                case op_count:
                default:
                    printf("Invalid type <%i>\n", tree->type);
                    break;
            }
            break;
        }

        default:
            printf("Invalid type <%i>\n", tree->type);
            break;
    }       
    fprintf(pfile, "}");
}

void WriteMathNodeToTexFile_withBrc(FILE *pfile, const Tree_math_t *tree, const Tree_math_t *tree_cur)
{
    if(tree_cur != NULL && tree == tree_cur)
        fprintf(pfile, "(");
        
    WriteMathNodeToTexFile(pfile, tree, tree_cur);

    if(tree_cur != NULL && tree == tree_cur)
        fprintf(pfile, ")'");
}

void WriteOp(FILE *pfile, const Tree_math_t *tree, const Tree_math_t *tree_cur, Operations oper, int argc)
{
    if(argc == 1)
    {
        const char *op_name = GetTexFormOp(oper);
        fprintf(pfile, "%s", op_name);        
        if(tree->right != NULL)
            WriteMathNodeToTexFile_withBrc(pfile, tree->right, tree_cur);
    }
    
    else
    {
        
        if(tree->left != NULL)
            WriteMathNodeToTexFile_withBrc(pfile, tree->left, tree_cur);
        
        if(oper != op_add && oper !=op_sub && oper != op_pow)
            fprintf(pfile, "\\");
        const char *op_name = GetTexFormOp(oper);
        fprintf(pfile, "%s", op_name);

        if(tree->right != NULL)
            WriteMathNodeToTexFile_withBrc(pfile, tree->right, tree_cur);   
    }
}

void CompileTexFile(const char *file_full_path, const char *out_dir_full_path, const char *out_logs_dir)
{
    yaissert(out_logs_dir);
    yaissert(file_full_path);
    yaissert(out_dir_full_path);

    char command[512];

    int len = snprintf(command, sizeof(command),
        "pdflatex -quiet -output-directory=%s -aux-directory=%s -interaction=batchmode %s",
        out_dir_full_path, out_logs_dir, file_full_path);

    if (len < 0 || (size_t)len >= sizeof(command))
        yaiwarning(0, "Invalid len of command");

    int result = system(command);

    if (result != 0)
        yaiwarning(0, "Latex error!\n");
}

const char *GetTexFormOp(Operations operation)
{
    switch(operation)
    {
        #define X_MACRO(name, text_form, tex_form, argc)\
        case op_##name:\
            return STR(tex_form);

        OP_LIST(X_MACRO)
        #undef X_MACRO

        case op_count:
        default:
            printf("Invalid operation in GetTexFormOp %i\n", operation);
            return NULL;
    }
}