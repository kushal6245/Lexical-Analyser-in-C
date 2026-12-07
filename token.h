#ifndef TOKEN_H
#define TOKEN_H

#define TOKEN_LEXEME_SIZE 256

typedef enum
{
    KEYWORD,
    IDENTIFIER,
    INTEGER_CONSTANT,
    FLOAT_CONSTANT,
    CHARACTER_CONSTANT,
    STRING_LITERAL,
    ARITHMETIC_OPERATOR,
    RELATIONAL_OPERATOR,
    LOGICAL_OPERATOR,
    ASSIGNMENT_OPERATOR,
    INCREMENT_DECREMENT_OPERATOR,
    BITWISE_OPERATOR,
    SPECIAL_SYMBOL,
    PREPROCESSOR_DIRECTIVE,
    COMMENT,
    UNKNOWN_TOKEN
} TokenType;

typedef struct
{
    char lexeme[TOKEN_LEXEME_SIZE];
    TokenType type;
    int line_number;
} Token;

const char *get_token_name(TokenType type);
void display_token_header(void);
void display_token(Token token);
void display_token_footer(void);

#endif
