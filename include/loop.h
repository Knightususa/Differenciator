#ifndef LOOP_H
#define LOOP_H

#include "./headers.h"

enum place_subtitle
{
    place_before,
    place_between,
    place_after
};

struct subtitle
{
    const char *text;
    int dump_number;
    place_subtitle place;
};

struct subtitles
{
    subtitle *val;
    int size;
    int n;
};

void Loop(char *input_txt, char *out_raw, char *out_log, char *out_dir_path);
void ActionDiff(Tree_math_t **tree_math, char *out_raw, char *out_log, int *dump_count);
void ActionSimpl(Tree_math_t **tree_math, char *out_raw, char *out_log, int *dump_count);
void ActionCalc(Tree_math_t **tree_math, char *out_raw, int *dump_count, subtitles *sub);

subtitles InitSub();
void AddSub(subtitles *sub, const char *text, int dump_number, place_subtitle place);

void OutFiles(char *out_raw, char *out_dir, int dump_count, subtitles *sub);
void WriteHtmlHead(FILE *file);
void OpenReport(char *out_dir);
bool IsSubHere(subtitles *sub, int i, int nsub, place_subtitle place);


#endif