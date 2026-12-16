#include "../include/loop.h"

void Loop(char *input_txt, char *out_raw, char *out_log, char *out_dir_path)
{
    Tree_math_t *tree_math = Read_MathTree_FromFile(input_txt);

    int dump_count = 0;
    
    char *file_name_dot_0 = MkFileNameByKeys(out_raw, dump_count, ".dot");
    MkDotFileMathTree(file_name_dot_0, tree_math);
    CompileDotFile(file_name_dot_0, MkFileNameByKeys(out_raw, dump_count, ".svg"));
    dump_count++;

    subtitles sub = InitSub();
    while(true)
    {
        Action action = ParserAction();
        switch(action)
        {
            case action_diff:
                ActionDiff(&tree_math, out_raw, out_log, &dump_count);
                break;
    
            case action_simpl:
                ActionSimpl(&tree_math, out_raw, out_log, &dump_count);
                break;
    
            case action_calc:
                ActionCalc(&tree_math, out_raw, &dump_count, &sub);
                break;
    
            case action_open:
                OutFiles(out_raw, out_dir_path, dump_count, &sub);
                OpenReport(out_dir_path);
                break;
    
            case action_close:
                return;
            
            default:
                printf(_RED "Invalid action\n" _RESET);
                break;
        }
    }
}

void ActionDiff(Tree_math_t **tree_math, char *out_raw, char *out_log, int *dump_count)
{
    Tree_math_t *tree_old = *tree_math;
    *tree_math = DiffTree(*tree_math, out_raw, out_log, *dump_count);
    DeleteMathNodeAsRoot(tree_old);
    char *file_name_dot = MkFileNameByKeys(out_raw, *dump_count, ".dot");
    MkDotFileMathTree(file_name_dot, *tree_math);
    CompileDotFile(file_name_dot, MkFileNameByKeys(out_raw, *dump_count, ".svg"));
    free(file_name_dot);
    *dump_count += 1;
}

void ActionSimpl(Tree_math_t **tree_math, char *out_raw, char *out_log, int *dump_count)
{
    SimplifyMathTree(*tree_math, out_raw, out_log, *dump_count);
    char *file_name_dot = MkFileNameByKeys(out_raw, *dump_count, ".dot");
    MkDotFileMathTree(file_name_dot, *tree_math);
    CompileDotFile(file_name_dot, MkFileNameByKeys(out_raw, *dump_count, ".svg"));
    free(file_name_dot);
    *dump_count += 1;
}

void ActionCalc(Tree_math_t **tree_math, char *out_raw, int *dump_count, subtitles *sub)
{
    char *all_var_text = NULL;
    double *vars = InputVar(*tree_math, &all_var_text);
    char *file_name_dot = MkFileNameByKeys(out_raw, *dump_count, ".dot");
    double res = CalculateTreeMath(*tree_math, vars, out_raw, *dump_count);

    AddSub(sub, "Calculate with these var\n", *dump_count - 1, place_after);
    AddSub(sub, all_var_text, *dump_count - 1, place_after);    

    if(my_isnan(res))
    {
        AddSub(sub, "Can't calc", *dump_count - 1, place_after);
        *dump_count += 1;
    }
        
    else
    {
        char *text = (char *)safe_calloc(256, sizeof(char));
        snprintf(text, 256, "result = %lg", res);
        printf(_GREEN "%s\n" _RESET, text);

        AddSub(sub, text, *dump_count - 1, place_after);
    }
    free(file_name_dot);
}

subtitles InitSub()
{
    subtitle *sub_0 = (subtitle *)safe_calloc(1, sizeof(subtitle));
    sub_0->dump_number = -1;
    sub_0->text = NULL;
    subtitles sub = {.val = sub_0, .size = 1, .n = 0};
    return sub;
}

void AddSub(subtitles *sub, const char *text, int dump_number, place_subtitle place)
{
    if(sub->n >= sub->size)
    {
        sub->size = sub->size * 2;
        subtitle *sub_new = (subtitle *)realloc(sub->val, sub->size * sizeof(subtitle));
        yaissert(sub_new);
        sub->val = sub_new;
    } 
    sub->val[sub->n].dump_number = dump_number;
    sub->val[sub->n].place = place;
    sub->val[sub->n].text = text;
    sub->n += 1;
}

void OutFiles(char *out_raw, char *out_dir, int dump_count, subtitles *sub)
{
    yaissert(out_raw);
    yaissert(out_dir);

    char *file_name = MkFullFileName(out_dir, "report.html");
    FILE *file = safe_fopen(file_name, "w");
    WriteHtmlHead(file);

    int nsub = 0;
    for(int i = 0; i < dump_count; i++)
    {
        char *tex_name = MkFileNameByKeys("./raw", i, ".pdf"); 
        char *dot_name = MkFileNameByKeys("./raw", i, ".svg"); 

        while(IsSubHere(sub, i, nsub, place_before))
            fprintf(file, "%s\n", sub->val[nsub++].text);

        if(i != 0)
        {
            fprintf(file, "<p>%s</p>\n", "Сделаем преобразования");
            fprintf(file,   "<iframe src=\"%s\"></iframe>\n\n\n", tex_name);
        }

        while(IsSubHere(sub, i, nsub, place_between))
            fprintf(file, "%s\n", sub->val[nsub++].text);

        fprintf(file, "<p>%s</p>\n", "А вот и дерево выражения");
        fprintf(file,   "<img src=\"%s\">\n\n\n\n", dot_name);

        while(IsSubHere(sub, i, nsub, place_after))
            fprintf(file, "%s\n", sub->val[nsub++].text);
    }

    fprintf(file,   "</body>\n"
                    "</html>\n");
    fclose(file);
}

void WriteHtmlHead(FILE *file)
{
    yaissert(file);
    fprintf(file,   "<!DOCTYPE html>\n"
                    "<html>\n"
                    "<head>\n"
                    "<meta charset=\"utf-8\">\n"
                    "<title>Отчёт</title>\n"
                    "<style>\n"
                    "    iframe  { width: 100%; height: 600px; border: none; }"
                    "    img     { width: 100%; height: auto; }"
                    "</style>\n"
                    "</head>\n"
                    "<body>\n");
}

bool IsSubHere(subtitles *sub, int i, int nsub, place_subtitle place)
{
    return (nsub < sub->size) && (sub->val[nsub].dump_number == i) && (sub->val[nsub].place == place);
}

void OpenReport(char *out_dir)
{
    yaissert(out_dir);

    char *file_name = MkFullFileName(out_dir, "report.html");
    FILE *file = fopen(file_name, "r");
    if(file == NULL)
        printf(_RED "report.html doesn't exist\n" _RESET);
    else
    {
        fclose(file);
        char command[512];

        int len = snprintf(command, sizeof(command),
            "%s", file_name);

        if (len < 0 || (size_t)len >= sizeof(command))
            yaiwarning(0, "Invalid len of command");

        int result = system(command);

        if (result != 0)
            yaiwarning(0, "Error while try to open report.html!\n");
    }
}