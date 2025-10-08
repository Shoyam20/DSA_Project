//This is the main fucntion.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "StackFunc.c"
#include "MainFunc.c"
#include "stack.h"
#include "queue.h"
#include "QueueFunc.c"
#include "semicolon.c"
#include "Braces.c"
#include "variable.c"

int main()
{
    struct queue *q = create();
    int keywordcount = 42;
    char *keywords[] = {"auto", "break", "case", "char", "const", "continue", "default", "do",
                        "double", "else", "enum", "extern", "float", "for", "goto", "if",
                        "inline", "int", "long", "register", "restrict", "return", "short",
                        "signed", "sizeof", "static", "struct", "switch", "typedef", "union",
                        "unsigned", "void", "volatile", "while", "_Bool", "_Complex", "_Imaginary", "printf", "scanf", "strlen", "strcpy", "strcat", "strcmp"};
    struct stack *bracestack = initialize();
    FILE *fp = fopen("input.c", "r");
    char line[500];
    int l = 0;

    if (!fp)
    {
        printf("File not found\n");
        return 0;
    }

    while (fgets(line, sizeof(line), fp))
    {
        l++;
        //Removing space
        removespace(line);
        //Skips the header files.
        if(strncmp(line,"#include",8)==0){
            continue;
        }
        
        // Remove comments 
        removeComments(line);

        //Braces check

        braces(line,l,q,bracestack);

        //Semicolon check
        semicolon(line,l,q);

        // VARIABLE CHECK 
        variable(line,l,q,keywordcount,keywords);
        
    }

    //  REMAINING OPEN BRACES 
    checkremain(bracestack,q);

    printf("The list of Error is given below:-\n\n");
    print(q);

    fclose(fp);
    return 0;
}