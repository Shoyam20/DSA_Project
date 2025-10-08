//This function is check the variables,keywords,datatypes etc.
#include <stdio.h>
#include "queue.h"
#include "variable.h"


void variable(char *line, int l, struct queue *q, int keywordcount, char *keywords[])
{
    char tline[500];
    char err[200];
    strcpy(tline, line);
    removespace(tline);

    if (datatype(tline))
    {
        char *token = strtok(tline, " ,;{}()/*-+=");
        char type[20];
        strcpy(type, token);

        while ((token = strtok(NULL, " ,;{}()/*-+=")) != NULL)
        {
            if (strlen(token) > 0 && identifier(token))
            {
                addvar(type, token, l, q);
            }
        }
    }
    else
    {
        int len = strlen(tline);
        char token[50];
        int idx = 0;
        int flag1 = 0;

        for (int i = 0; i <= len; i++)
        {
            if (tline[i] == '"' && (i == 0 || tline[i - 1] != '\\'))
            {
                flag1 = !flag1;
            }
            if ((checknum(tline[i]) || tline[i] == '_') && !flag1)
                token[idx++] = tline[i];
            else if (idx > 0)
            {
                token[idx] = '\0';
                idx = 0;

                if (!keyword(token, keywordcount, keywords))
                {
                    int isNumber = 1;
                    for (int j = 0; token[j]; j++)
                    {
                        if (!checkdigit(token[j]))
                        {
                            isNumber = 0;
                            break;
                        }
                    }
                    if (!isNumber)
                    {
                        if (!identifier(token))
                        {
                            sprintf(err, "Invalid identifier: %s at line %d\n", token, l);
                            enque(q, err);
                        }
                        else if (!present(token))
                        {
                            sprintf(err, "Undeclared variable: %s at line %d\n", token, l);
                            enque(q, err);
                        }
                    }
                }
            }
        }
    }
}