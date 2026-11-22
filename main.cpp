#include "./tree_lib/tree_header.h"
#include "./include/graphviz_func.h"
#include "./include/dif_tree.h"

int main()
{
    char file_name[] = "tree.txt";
    char file_name1[] = "tree1.txt";
    char file_name2[] = "tree1.dot";
    char file_name3[] = "tree_dif.dot";

    Tree_math_t *tree_math = Read_MathTree_FromFile(file_name);
    MkDotFileTree(file_name2, tree_math);
    Tree_math_t *tree_dif = DiffTree(tree_math);
    MkDotFileTree(file_name3, tree_dif);
}