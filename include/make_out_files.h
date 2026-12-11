#ifndef MAKE_OUT_FILES_H
#define MAKE_OUT_FILES_H

#include "time.h"
#include "./math_tree.h"

char *GetFileName(const char *in_dir_path);
char *MkNowTimeName();
char *MkDir(const char *dir_path, const char *dir_name);
char *MkFullFileName(const char* file_path, const char* file_name);

#endif