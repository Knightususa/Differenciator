#ifndef GRAPHVIZ_FUNC_H
#define GRAPHVIZ_FUNC_H

#include <math.h>
#include "../tree_lib/tree_header.h"
#include "./math_tree.h"

void MkDotFileMathTree(char *file_name, const Tree_math_t *tree);
void MkDotFileStrTree(char *file_name, const Tree_t *tree);
void WriteGraphSettings(FILE *file);

void WriteMathTree(FILE *file, const Tree_math_t *tree);
void WriteMathNodes(FILE *file, const Tree_math_t *tree);
void WriteMathTreeChain(FILE *file, const Tree_math_t *tree);

void WriteStrTree(FILE *file, const Tree_t *tree);
void WriteStrNodes(FILE *file, const Tree_t *tree);
void WriteStrTreeChain(FILE *file, const Tree_t *tree);


const char *GetOpName(Operations op);

void CompileDotFile(char *inputFile, char *outputFile);
void MkHTMLFileList(char *htmlFileName, char *imageFileName);

#endif
//end ifndef GRAPHVIZ_FUNC_H