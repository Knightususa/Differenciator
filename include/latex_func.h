#ifndef LATEX_FUNC_H
#define LATEX_FUNC_H

#include "./math_tree.h"

void MkTexFileTree(char *file_name, const Tree_math_t *tree, const char *title = NULL);
FILE *StartTexFile(char *file_name);
void AddToTexFile(FILE *file, const Tree_math_t *tree, const char *title);
void EndTexFile(FILE *file);

void WriteMathNodeToTexFile(FILE *pfile, const Tree_math_t *tree);
void CompileTexFile(const char *file_full_path, const char *out_dir_full_path, const char *out_logs_dir);
const char *GetTexFormOp(Operations operation);

void WriteOp(FILE *pfile, const Tree_math_t *tree, Operations oper, int argc);

#endif 