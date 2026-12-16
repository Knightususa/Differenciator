#include "../include/parser.h"

Action ParserAction()
{
    while(true)
    {
        printf(_YELLOW "Enter what to do\n");
        printf("Enter <diff> to diff current equ\n");
        printf("Enter <simpl> to simplify current equ\n");
        printf("Enter <calc> to calculate current equ\n");
        printf("Enter <open> to open report\n");
        printf("Enter <close> to close programm\n" _RESET);

        char file_name[100] = {}; 
        scanf("%100s", file_name);

        if(strcmp(file_name, "diff") == 0)
            return action_diff;

        if(strcmp(file_name, "simpl") == 0)
            return action_simpl;

        if(strcmp(file_name, "calc") == 0)
            return action_calc;

        if(strcmp(file_name, "open") == 0)
            return action_open;

        if(strcmp(file_name, "close") == 0)
            return action_close;
        printf(_RED "\n-------------\nInvalid input\n-------------\n" _RESET);
    }
}

double *InputVar(Tree_math_t *tree, char **all_var_text_in)
{
    yaissert(all_var_text_in);

    double *vars = (double *)safe_calloc(Number_Letters, sizeof(double));
    for(int i = 0; i < Number_Letters; i++)
    vars[i] = NAN;
    
    bool *nedded_vars = GetAllVarInMathTree(tree);
    printf(_YELLOW "Enter value for neaded vars\n" _RESET);

    char *all_var_text = (char *)safe_calloc(512, sizeof(char));
    for(int i = 0; i < Number_Letters; i++)
    {
        if(nedded_vars[i])
        {
            vars[i] = GetVarValue(i);

            char str_num[32] = {};
            snprintf(str_num, sizeof(str_num), "%lg", vars[i]);
            char var_name[2] = {(char)('a' + i), '\0'};

            strcat(all_var_text, var_name);
            strcat(all_var_text, " = ");
            strcat(all_var_text, str_num);
            strcat(all_var_text, "\n");
        }
    }
    *all_var_text_in = all_var_text;
    return vars;
}

double GetVarValue(int var)
{
    double val = NAN;
    while(true)
    {
        printf(_YELLOW "%c = " _RESET, 'a' + var);
        int inputN = scanf("%lg", &val);
        if(inputN == 1)
            break;
        printf(_RED "\nIncorrect input, enter double value\n" _RESET);
        ClearBuf();
    }
    ClearBuf();
    printf("\n");
    return val;
}

void ClearBuf()
{
    int temp_c = getchar();
    while(temp_c != '\n')
        temp_c = getchar();
    putchar(temp_c);
}