#include "./include/headers.h"


int main()
{
    srand((unsigned)time(NULL));

    const char in_dir[] = ".\\in_files\\";
    const char out_dir[] = ".\\out_files\\";

    char *out_dir_name = MkNowTimeName();
    char *input_txt = GetFileName(in_dir);
    char *out_dir_path = MkDir(out_dir, out_dir_name);

    char *out_log = MkDir(out_dir_path, "\\logs");
    char *out_raw = MkDir(out_dir_path, "\\raw");

    char *output_dot  = MkFullFileName(out_raw, "tree_output.dot");
    char *output_tex  = MkFullFileName(out_raw, "tree_output.tex");
    char *output_txt  = MkFullFileName(out_raw, "tree_output.txt");
    char *input_dot_1 = MkFullFileName(out_raw, "tree_input1.dot");
    char *input_dot_2 = MkFullFileName(out_raw, "tree_input2.dot");

    Tree_t *tree = ReadTreeFromFile(input_txt);
    MkDotFileStrTree(input_dot_1, tree);
    Tree_math_t *tree_math = Read_MathTree_FromFile(input_txt);
    MkDotFileMathTree(input_dot_2, tree_math);

    Tree_math_t *tree_dif = DiffTree(tree_math);
    Tree_math_t *tree_dif_simpl = SimplifyMathTree(tree_dif, out_raw, 1);

    WriteMathTreeToFile(output_txt, tree_dif_simpl);
    MkDotFileMathTree(output_dot, tree_dif_simpl);
    MkTexFileTree(output_tex, tree_dif_simpl);
    CompileTexFile(output_tex, out_dir_path, out_log);
}
