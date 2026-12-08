#include "./include/headers.h"
#include "time.h"

char *MkNowTimeName();
char *MkDir(const char *dir_path, const char *dir_name);
char *MkFullFileName(const char* file_path, const char* file_name);

int main()
{
    const char in_dir_path[] = ".\\in_files";
    const char out_dir_path[] = ".\\out_files";
    char *out_dir_name = MkNowTimeName();
    char *out_dir_path_full = MkDir(out_dir_path, out_dir_name);

    char *file_input_txt = MkFullFileName(in_dir_path, "tree_input.txt");

    char *file_output_dot = MkFullFileName(out_dir_path_full, "tree_output.dot");
    char *file_output_tex = MkFullFileName(out_dir_path_full, "tree_output.tex");
    char *file_output_txt = MkFullFileName(out_dir_path_full, "tree_output.txt");
    char *file_input_dot_1 = MkFullFileName(out_dir_path_full, "tree_input1.dot");
    char *file_input_dot_2 = MkFullFileName(out_dir_path_full, "tree_input2.dot");

    $(file_input_txt);
    $(out_dir_path);
    $(out_dir_path_full);
    $(file_output_dot);
    $(file_output_tex);
    $(file_output_txt);
    Tree_math_t *tree_math = Read_MathTree_FromFile(file_input_txt);
    // WriteMathTreeToFile(file_name4, tree_math);
    MkDotFileStrTree(file_input_dot_1, ReadTreeFromFile(file_input_txt));
    MkDotFileMathTree(file_input_dot_2, tree_math);

    Tree_math_t *tree_dif = DiffTree(tree_math);
    Tree_math_t *tree_dif_simpl = SimplifyMathTree(tree_dif);

    WriteMathTreeToFile(file_output_txt, tree_dif_simpl);
    MkDotFileMathTree(file_output_dot, tree_dif_simpl);
    MkTexFileTree(file_output_tex, tree_dif_simpl);
    CompileTexFile(file_output_tex, out_dir_path_full);

}


char *MkNowTimeName()
{
    char *buffer = (char *)safe_calloc(30, sizeof(char));
    time_t now = time(NULL);
    struct tm *t = localtime(&now);

    // Формат: ГГГГ-ММ-ДД_ЧЧ-ММ-СС
    strftime(buffer, 30, "%Y-%m-%d_%H-%M-%S", t);
    // printf("Now time: %s\n\n\n\n\n\n\n\n", buffer);

    return buffer;
}

char *MkDir(const char *dir_path, const char *dir_name)
{
    yaissert(dir_path);
    yaissert(dir_name);

    char command[512];

    char *nameOut = (char *)safe_calloc(strlen(dir_path) + strlen("\\") + strlen(dir_name) + 1, sizeof(char));
    strcpy(nameOut, dir_path);
    strcat(nameOut, "\\");
    strcat(nameOut, dir_name);
    strcat(nameOut, "\0");

    int len = snprintf(command, sizeof(command),
        "mkdir %s", nameOut);

    if (len < 0 || (size_t)len >= sizeof(command))
        yaiwarning(0, "Invalid len of command");

    int result = system(command);

    if (result != 0)
        yaiwarning(0, "MkDir error!\n");
    
    return nameOut;
}

char *MkFullFileName(const char* file_path, const char* file_name)
{
    yaissert(file_path);
    yaissert(file_name);

    char *nameOut = (char *)safe_calloc(strlen(file_path) + strlen("\\") + strlen(file_name) + 1, sizeof(char));
    strcpy(nameOut, file_path);
    strcat(nameOut, "\\");
    strcat(nameOut, file_name);
    strcat(nameOut, "\0");
    return nameOut;
}