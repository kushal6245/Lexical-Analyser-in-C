#ifndef LEXER_H
#define LEXER_H

#include <stdio.h>

#define SUCCESS 0
#define FAILURE 1

int read_validate(int argc, char *argv[]);
int validate_file(const char *filename);
int lexer(FILE *fp);

#endif
