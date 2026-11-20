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

    bool b1 = tree->left == NULL && tree->right == NULL;

    if(!b1)
        WriteNodeToFile(pfile, tree->left);
    if(tree->value != NULL)
        fprintf(pfile, "%s", tree->value);
    if(!b1)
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

    if(*stringText[0] == '(')
    {
        *stringText += 1;
        printf("%s\n\n", *stringText);

        Tree_t *tree = CreateTree(NULL);
        tree->parent = parent;

        Tree_t *left = ReadNodeFromFile(tree, stringText);
        if(*stringText[0] == ')')
        {
            *stringText += 1;
            free(tree);
            return left;
        }
        
        tree->value = ReadStrInBrk(stringText);

        Tree_t *right = ReadNodeFromFile(tree, stringText);
        *stringText += 1;

        tree->right = right;
        tree->left = left;

        return tree;
    }
    else
    {
        char *text_in_brk = ReadStrInBrk(stringText);
        Tree_t *tree = CreateTree(text_in_brk);
        tree->parent = parent;
        return tree;
    }
}


char *ReadStrInBrk(char **stringText)
{
    char *text = (char *)safe_calloc(str_max_len, sizeof(char));
    int nscan = 0;
    sscanf((*stringText), "%[^()\r]%n", text, &nscan);

    if(nscan <= 0)
        return NULL;

    *stringText += nscan;
    return text;
}
