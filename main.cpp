#include "./include/headers.h"

int main()
{
    char file_name[] = "tree_input.txt";
    char file_name1[] = "tree_input.dot";
    char file_name4[] = "tree_output.txt";

    char file_name2[] = "tree_dif.txt";
    char file_name3[] = "tree_dif.dot";

    Tree_math_t *tree_math = Read_MathTree_FromFile(file_name);
    WriteMathTreeToFile(file_name4, tree_math);
    MkDotFileTree(file_name1, tree_math);

    Tree_math_t *tree_dif = DiffTree(tree_math);
    WriteMathTreeToFile(file_name2, tree_dif);
    MkDotFileTree(file_name3, tree_dif);


    char file_simpl[] = "tree_dif_simpl.txt";
    char file_simpl_dot[] = "tree_dif_simpl.dot";
    Tree_math_t *tree_dif_simpl = SimplifyMathTree(tree_dif);
    WriteMathTreeToFile(file_simpl, tree_dif_simpl);
    MkDotFileTree(file_simpl_dot, tree_dif_simpl);

}