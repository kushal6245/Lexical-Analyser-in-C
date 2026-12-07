#include "lexer.h"
#include <stdio.h>
#include <string.h>

int read_validate(int argc, char *argv[])
{
    const char *dot;

    if (argc != 2)
    {
        fprintf(stderr, "Usage: %s <source-file.c>\n", argv[0]);
        return FAILURE;
    }

    dot = strrchr(argv[1], '.');
    if (dot == NULL || strcmp(dot, ".c") != 0)
    {
        fprintf(stderr, "ERROR: Source filename must have a .c extension.\n");
        return FAILURE;
    }

    return SUCCESS;
}
