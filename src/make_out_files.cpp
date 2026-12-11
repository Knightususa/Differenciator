#include "../include/make_out_files.h"


char *GetFileName(const char *in_dir_path)
{
    while(true)
    {
        char *file_name = (char *)safe_calloc(str_max_len + strlen(".txt") + strlen(in_dir_path), sizeof(char));
        strcpy(file_name, in_dir_path);
        while(true)
        {
            printf("Enter tree name\n");
            int inputN = scanf("%100s", file_name + strlen(in_dir_path));
            if(inputN == 1)
                break;
            printf(_RED "Invalid input\n" _RESET);
        }
        char *ext = strstr(file_name, ".txt");
        if(ext == NULL)
        {
            size_t len = strlen(file_name);
            strcpy(file_name + len, ".txt");
        }
        $(file_name);
        FILE *file = fopen(file_name, "r");
        if(file == NULL)
        {
            printf(_RED "File with this name doesn't exist\n" _RESET);
            fclose(file);
            free(file_name);
        }
        else
            return file_name;       
    }
}


char *MkNowTimeName()
{
    char *buffer = (char *)safe_calloc(30, sizeof(char));
    time_t now = time(NULL);
    struct tm *t = localtime(&now);

    // Формат: ГГГГ-ММ-ДД_ЧЧ-ММ-СС
    strftime(buffer, 30, "%Y-%m-%d_%H-%M-%S", t);
    // printf("Now time: %s\n\n\n\n\n\n\n\n", buffer);

    return buffer;
}

char *MkDir(const char *dir_path, const char *dir_name)
{
    yaissert(dir_path);
    yaissert(dir_name);

    char command[512];

    char *nameOut = (char *)safe_calloc(strlen(dir_path) + strlen(dir_name) + 1, sizeof(char));
    strcpy(nameOut, dir_path);
    strcat(nameOut, dir_name);
    strcat(nameOut, "\0");

    int len = snprintf(command, sizeof(command),
        "mkdir %s", nameOut);

    if (len < 0 || (size_t)len >= sizeof(command))
        yaiwarning(0, "Invalid len of command");

    int result = system(command);

    if (result != 0)
        yaiwarning(0, "MkDir error!\n");
    
    return nameOut;
}

char *MkFullFileName(const char* file_path, const char* file_name)
{
    yaissert(file_path);
    yaissert(file_name);

    char *nameOut = (char *)safe_calloc(strlen(file_path) + strlen("\\") + strlen(file_name) + 1, sizeof(char));
    strcpy(nameOut, file_path);
    strcat(nameOut, "\\");
    strcat(nameOut, file_name);
    strcat(nameOut, "\0");
    return nameOut;
}