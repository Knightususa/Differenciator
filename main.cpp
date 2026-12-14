#include "./include/headers.h"


int main()
{
    srand((unsigned)time(NULL));
    
    char *out_dir_name = MkNowTimeName();
    char *input_txt = GetFileName(".\\in_files\\");
    char *out_dir_path = MkDir(".\\out_files\\", out_dir_name);
    
    char *out_log = MkDir(out_dir_path, "\\logs");
    char *out_raw = MkDir(out_dir_path, "\\raw");
    
    char *input_str_dot  = MkFullFileName(out_raw, "input_str.dot");
    char *input_math_dot = MkFullFileName(out_raw, "input_math.dot");
    
    Tree_t *tree = ReadTreeFromFile(input_txt);
    MkDotFileStrTree(input_str_dot, tree);
    Tree_math_t *tree_math = Read_MathTree_FromFile(input_txt);
    MkDotFileMathTree(input_math_dot, tree_math);
    
    int dump_count = 0;
    Tree_math_t *tree_dif = DiffTree(tree_math, out_raw, dump_count);
    dump_count++;
    SimplifyMathTree(tree_dif, out_raw, dump_count);
    CompileTexFile("0.tex", out_raw, out_log);
    CompileTexFile("1.tex", out_raw, out_log);


    // WriteMathTreeToFile(output_txt, tree_dif);
    // MkDotFileMathTree(output_dot, tree_dif);
    // MkTexFileTree(output_tex, tree_dif);
}
