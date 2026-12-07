#include "lexer.h"
#include <stdio.h>

int validate_file(const char *filename)
{
    FILE *fp = fopen(filename, "r");

    if (fp == NULL)
    {
        fprintf(stderr, "ERROR: Cannot open '%s' for reading.\n", filename);
        return FAILURE;
    }

    if (fclose(fp) != 0)
    {
        fprintf(stderr, "ERROR: Failed while closing '%s'.\n", filename);
        return FAILURE;
    }

    return SUCCESS;
}
