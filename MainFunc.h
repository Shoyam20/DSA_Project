#ifndef MAINFUNC_H
#define MAINFUNC_H

int checknum(char );

int checkdigit(char );

int identifier(char *);

int keyword(char *, int , char *[]);

int datatype(char *);

void removespace(char *);

void removeComments(char *);

int addvar(char *, char *, int , struct queue *);

int present(char *);

#endif