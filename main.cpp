#include "./tree_lib/tree_header.h"

int main()
{
    char file_name[] = "tree.txt";
    char file_name1[] = "tree1.txt";
    Tree_t *tree = ReadTreeFromFile(file_name);
    WriteTreeToFile(file_name1, tree);   
}