#include "./include/headers.h"

void OutFiles(char *out_raw, char *out_dir, int dump_count);
void OpenReport(char *out_dir);

int main()
{
    srand((unsigned)time(NULL));
    
    char *out_dir_name = MkNowTimeName();
    char *input_txt = GetFileName(".\\in_files\\");
    char *out_dir_path = MkDir(".\\out_files\\", out_dir_name);
    
    char *out_log = MkDir(out_dir_path, "\\logs");
    char *out_raw = MkDir(out_dir_path, "\\raw");
    
    Tree_math_t *tree_math = Read_MathTree_FromFile(input_txt);

    int dump_count = 0;
    
    char *file_name_dot_0 = MkFileNameByKeys(out_raw, dump_count, ".dot");
    MkDotFileMathTree(file_name_dot_0, tree_math);
    CompileDotFile(file_name_dot_0, MkFileNameByKeys(out_raw, dump_count, ".svg"));
    dump_count++;

    while(true)
    {
        Action action = ParserAction();
        switch(action)
        {
            case action_diff:
                {
                Tree_math_t *tree_old = tree_math;
                tree_math = DiffTree(tree_math, out_raw, out_log, dump_count);
                DeleteMathNodeAsRoot(tree_old);
                char *file_name_dot = MkFileNameByKeys(out_raw, dump_count, ".dot");
                MkDotFileMathTree(file_name_dot, tree_math);
                CompileDotFile(file_name_dot, MkFileNameByKeys(out_raw, dump_count, ".svg"));
                free(file_name_dot);
                dump_count++;
                }
                break;

            case action_simpl:
                {
                    SimplifyMathTree(tree_math, out_raw, out_log, dump_count);
                    char *file_name_dot = MkFileNameByKeys(out_raw, dump_count, ".dot");
                    MkDotFileMathTree(file_name_dot, tree_math);
                    CompileDotFile(file_name_dot, MkFileNameByKeys(out_raw, dump_count, ".svg"));
                    free(file_name_dot);
                    dump_count++;
                }
                break;

            case action_calc:
                {
                double *vars = InputVar(tree_math);
                char *file_name_dot = MkFileNameByKeys(out_raw, dump_count, ".dot");
                double res = CalculateTreeMath(tree_math, vars, out_raw, dump_count);
                if(my_isnan(res))
                    dump_count++;
                    
                else
                    printf(_GREEN "result = %lg\n" _RESET, res);
                free(file_name_dot);
                }
                break;

            case action_open:
                OutFiles(out_raw, out_dir_path, dump_count);
                OpenReport(out_dir_path);
                break;

            default:
                printf(_RED "Invalid action\n" _RESET);
                break;
        }
    }
}

void OutFiles(char *out_raw, char *out_dir, int dump_count)
{
    yaissert(out_raw);
    yaissert(out_dir);

    char *file_name = MkFullFileName(out_dir, "report.html");
    FILE *file = safe_fopen(file_name, "w");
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

    for(int i = 0; i < dump_count; i++)
    {
        char *tex_name = MkFileNameByKeys("./raw", i, ".pdf"); 
        char *dot_name = MkFileNameByKeys("./raw", i, ".svg"); 

        if(i != 0)
        {
            fprintf(file, "<p>%s</p>\n", "Сделаем преобразования");
            fprintf(file,   "<iframe src=\"%s\"></iframe>\n\n\n", tex_name);
        }


        fprintf(file, "<p>%s</p>\n", "А вот и дерево выражения");
        fprintf(file,   "<img src=\"%s\">\n\n\n\n", dot_name);
    }

    fprintf(file,   "</body>\n"
                    "</html>\n");
    fclose(file);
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