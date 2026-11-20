#include "./tree_lib/tree_header.h"
#include "./include/graphviz_func.h"
#include "./include/dif_tree.h"

int main()
{
    char file_name[] = "tree.txt";
    char file_name1[] = "tree1.txt";
    char file_name2[] = "tree1.dot";

    Tree_dif_t *tree_dif = Read_DifTree_FromFile(file_name);
    MkDotFileTree(file_name2, tree_dif);
}