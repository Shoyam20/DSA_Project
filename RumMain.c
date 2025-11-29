#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "StackFunc.h"
#include "MainFunc.h"
#include "stack.h"
#include "queue.h"
#include "QueueFunc.h"
#include "semicolon.h"
#include "Braces.h"
#include "variable.h"
#include "functionstore.h"
#include "function1.h"

struct func f[NUMS];

int funcCount = 0;
int main(int argc, char *argv[])// To input the file name / file directly from the command line
{
    struct queue *q = create();
    int keywordcount = 42;
    char *keywords[] = {"auto", "break", "case", "char", "const", "continue", "default", "do",
                        "double", "else", "enum", "extern", "float", "for", "goto", "if",
                        "inline", "int", "long", "register", "restrict", "return", "short",
                        "signed", "sizeof", "static", "struct", "switch", "typedef", "union",
                        "unsigned", "void", "volatile", "while", "_Bool", "_Complex", "_Imaginary", "printf", "scanf", "strlen", "strcpy", "strcat", "strcmp"};// store the keyword (not default)
    struct stack *bracestack = initialize();
    char filename[500] = "input.c";
    if (argc > 1)
    {
        strcpy(filename, argv[1]);
    }
    FILE *fp = fopen(filename, "r");
    char line[500];
    int l = 0;
    int inMain = 0;

    if (!fp)
    {
        printf("File not found\n");
        return 0;
    }

    while (fgets(line, sizeof(line), fp))
    {
        l++;
         // remove spacing in the line
        removespace(line);

        // remove comments
        removeComments(line);

        //Remove the blank lines
        if (line[0] == '\0' || line[0] == '\n')
        {
            continue;
        }
        if (strncmp(line, "#include", 8) == 0)
        {
            continue;
        }
        //Checks the braces (),[],{}
        braces(line, l, q, bracestack);

        //Checks for the semicolon ;
        semicolon(line, l, q);

        //Checks for the variables
        variable(line, l, q, keywordcount, keywords);

        //Checks for the Fucntions
        checkFunctions(line, l, f, q, &inMain);
    }
    //Checking the stack for the extra braces
    checkremain(bracestack, q);

    printf("The list of Error is given below:-\n\n");
    print(q);

    fclose(fp);
    return 0;
}
