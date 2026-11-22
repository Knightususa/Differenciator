#ifndef GRAPHVIZ_FUNC_H
#define GRAPHVIZ_FUNC_H

#include <math.h>
#include "../tree_lib/tree_header.h"
#include "./dif_tree.h"

void MkDotFileTree(char *file_name, const Tree_math_t *tree);
void WriteGraphSettings(FILE *file);
void WriteTree(FILE *file, const Tree_math_t *tree);
void WriteNodes(FILE *file, const Tree_math_t *tree);
void WriteTreeChain(FILE *file, const Tree_math_t *tree);
const char *GetOpName(Operations op);

void CompileDotFile(char *inputFile, char *outputFile);
void MkHTMLFileList(char *htmlFileName, char *imageFileName);

#endif
//end ifndef GRAPHVIZ_FUNC_H