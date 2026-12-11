#include "./file_tree.h"

void WriteTreeToFile(char *file_name, const Tree_t *tree)
{
    char mode[] = "w";
    FILE *pfile = safe_fopen(file_name, mode);

    WriteNodeToFile(pfile, tree);
    fclose(pfile);
}

void WriteNodeToFile(FILE *pfile, const Tree_t *tree)
{
    yaissert(pfile);
    yaissert(tree);
    fprintf(pfile, "(");

    if(tree->left != NULL)
        WriteNodeToFile(pfile, tree->left);

    if(tree->value != NULL)
        fprintf(pfile, "%s", tree->value);

    if(tree->right != NULL)
        WriteNodeToFile(pfile, tree->right);
            
    fprintf(pfile, ")");
}

Tree_t *ReadTreeFromFile(char *file_name)
{
    yaissert(file_name);

    char mode[] = "rb";
    FILE *pfile = safe_fopen(file_name, mode);

    yaissert(pfile);

    struct stat fileStat = {};
    fstat(fileno(pfile), &fileStat);
    size_t fileSize = fileStat.st_size;
    
    // printf("Size of file = " RED "%lli bytes\n\n\n" RESET, fileSize);
    char *stringText = (char *)safe_calloc((size_t)fileSize + 1, sizeof(char));
    
    size_t nReadBytes = safe_fread((void *) stringText, sizeof(char), fileSize, pfile);
    yaiwarning(nReadBytes == fileSize, "nReadBytes not equals fileSize");
    yaissert(nReadBytes == fileSize);

    char *stringTextCopy = stringText;
    Tree_t *tree = ReadNodeFromFile(NULL, &stringTextCopy);
    fclose(pfile);

    return tree;
}
Tree_t *ReadNodeFromFile(Tree_t *parent, char **stringText)
{
    yaissert(stringText);

    if (**stringText != '(')
        return NULL;
    *stringText += 1;

    Tree_t *tree = CreateTree(NULL);
    tree->parent = parent;

    Tree_t *first  = NULL;
    Tree_t *second = NULL;
    bool value_seen = false;
    bool value_before_first_child = false;

    while (**stringText && **stringText != ')')
    {
        if (**stringText == '(')
        {
            Tree_t *child = ReadNodeFromFile(tree, stringText);
            if (!first) 
            {
                first = child;
                value_before_first_child = value_seen;
            } 
            else 
                second = child;
        }
        else
        {
            char *val = ReadStrInBrk(stringText);
            if (val) 
            {
                tree->value = val;
                value_seen = true;
            } 
            else 
                break;
        }
    }

    if (**stringText == ')')
        *stringText += 1;

    if (second) 
    {
        tree->left  = first;
        tree->right = second;
    } 
    else if (first) 
    {
        if (value_before_first_child)
            tree->right = first;
        else
            tree->left  = first;
    }

    if (!tree->value && !tree->left && !tree->right) 
    {
        free(tree);
        return NULL;
    }
    return tree;
}

char *ReadStrInBrk(char **stringText)
{
    yaissert(stringText);
    if (**stringText == '(' || **stringText == ')' || **stringText == '\0')
        return NULL;

    char *text = (char *)safe_calloc(str_max_len, sizeof(char));
    int nscan = 0;
    sscanf(*stringText, "%[^()\r]%n", text, &nscan);
    if (nscan <= 0) {
        free(text);
        return NULL;
    }
    *stringText += nscan;
    return text;
}