#include "./tree_lib/tree_header.h"
#include "./include/graphviz_func.h"
#include "./include/dif_tree.h"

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
}