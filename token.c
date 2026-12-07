#include "token.h"
#include <stdio.h>

const char *get_token_name(TokenType type)
{
    switch (type)
    {
        case KEYWORD: return "KEYWORD";
        case IDENTIFIER: return "IDENTIFIER";
        case INTEGER_CONSTANT: return "INTEGER_CONSTANT";
        case FLOAT_CONSTANT: return "FLOAT_CONSTANT";
        case CHARACTER_CONSTANT: return "CHARACTER_CONSTANT";
        case STRING_LITERAL: return "STRING_LITERAL";
        case ARITHMETIC_OPERATOR: return "ARITHMETIC_OPERATOR";
        case RELATIONAL_OPERATOR: return "RELATIONAL_OPERATOR";
        case LOGICAL_OPERATOR: return "LOGICAL_OPERATOR";
        case ASSIGNMENT_OPERATOR: return "ASSIGNMENT_OPERATOR";
        case INCREMENT_DECREMENT_OPERATOR: return "INCREMENT_DECREMENT_OPERATOR";
        case BITWISE_OPERATOR: return "BITWISE_OPERATOR";
        case SPECIAL_SYMBOL: return "SPECIAL_SYMBOL";
        case PREPROCESSOR_DIRECTIVE: return "PREPROCESSOR_DIRECTIVE";
        case COMMENT: return "COMMENT";
        case UNKNOWN_TOKEN: return "UNKNOWN_TOKEN";
        default: return "INVALID_TOKEN_TYPE";
    }
}

void display_token_header(void)
{
    printf("+------------------------------+--------------------------------+------------+\n");
    printf("| %-28s | %-30s | %-10s |\n", "LEXEME", "TOKEN TYPE", "LINE");
    printf("+------------------------------+--------------------------------+------------+\n");
}

static int table_started = 0;

void display_token(Token token)
{
    if (!table_started)
    {
        display_token_header();
        table_started = 1;
    }

    printf("| %-28.28s | %-30s | %-10d |\n",
           token.lexeme, get_token_name(token.type), token.line_number);
}

void display_token_footer(void)
{
    if (table_started)
    {
        printf("+------------------------------+--------------------------------+------------+\n");
    }
}