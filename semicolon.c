// This function checks the required statement ending with or wihtout ";"
#include<stdio.h>
#include"queue.h"

void semicolon(char *line,int l,struct queue *q)
{
    int llen = strlen(line);
        if (line[llen - 1] == '\n')
            line[--llen] = '\0';
        if (!(line[llen - 1] == '{' || line[llen - 1] == ':' || line[llen - 1] == '}' || line[llen - 1] == ')'|| line[0]=='#'))
        {
            if (line[llen - 1] != ';' )
            {
                char err[200];
                sprintf(err, "Missing ';' at line %d: %s\n", l, line);
                enque(q, err);
            }
        }
}