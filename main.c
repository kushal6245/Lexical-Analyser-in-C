#include "lexer.h"
#include "token.h"
#include "colors.h"
#include <stdio.h>

int main(int argc, char *argv[])
{
    FILE *fp;
    int status;

    if (read_validate(argc, argv) == FAILURE)
        return FAILURE;

    if (validate_file(argv[1]) == FAILURE)
        return FAILURE;

    fp = fopen(argv[1], "r");
    if (fp == NULL)
    {
        fprintf(stderr, RED "ERROR: Unable to open '%s'.\n" RESET, argv[1]);
        return FAILURE;
    }

    printf(BOLD CYAN "\n========== LEXICAL ANALYSER ==========\n" RESET);
    printf("Source file: %s\n\n", argv[1]);


    status = lexer(fp);

    if (fclose(fp) != 0)
    {
        fprintf(stderr, RED "ERROR: Failed to close source file.\n" RESET);
        return FAILURE;
    }

    if (status == SUCCESS)
        printf(GREEN "\nLexical analysis completed successfully.\n\n" RESET);
    else
        fprintf(stderr, RED "\nLexical analysis completed with errors.\n\n" RESET);

    return status;
}
