#include "./include/headers.h"

int main()
{
    srand((unsigned)time(NULL));
    
    char *out_dir_name = MkNowTimeName();
    char *input_txt = GetFileName(".\\in_files\\");
    char *out_dir_path = MkDir(".\\out_files\\", out_dir_name);
    
    char *out_log = MkDir(out_dir_path, "\\logs");
    char *out_raw = MkDir(out_dir_path, "\\raw");

    Loop(input_txt, out_raw, out_log, out_dir_path);

}