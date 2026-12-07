#include "lexer.h"
#include "token.h"
#include "colors.h"
#include <ctype.h>
#include <stdio.h>
#include <string.h>

static const char *const keywords[] = {
    "auto", "break", "case", "char", "const", "continue", "default",
    "do", "double", "else", "enum", "extern", "float", "for", "goto",
    "if", "inline", "int", "long", "register", "restrict", "return",
    "short", "signed", "sizeof", "static", "struct", "switch", "typedef",
    "union", "unsigned", "void", "volatile", "while", "_Alignas",
    "_Alignof", "_Atomic", "_Bool", "_Complex", "_Generic", "_Imaginary",
    "_Noreturn", "_Static_assert", "_Thread_local"
};

typedef struct
{
    const char *text;
    TokenType type;
} Operator;

static const Operator operators[] = {
    {">>=", ASSIGNMENT_OPERATOR}, {"<<=", ASSIGNMENT_OPERATOR},
    {"++", INCREMENT_DECREMENT_OPERATOR}, {"--", INCREMENT_DECREMENT_OPERATOR},
    {"->", SPECIAL_SYMBOL}, {"+=", ASSIGNMENT_OPERATOR}, {"-=", ASSIGNMENT_OPERATOR},
    {"*=", ASSIGNMENT_OPERATOR}, {"/=", ASSIGNMENT_OPERATOR}, {"%=", ASSIGNMENT_OPERATOR},
    {"==", RELATIONAL_OPERATOR}, {"!=", RELATIONAL_OPERATOR}, {"<=", RELATIONAL_OPERATOR},
    {">=", RELATIONAL_OPERATOR}, {"&&", LOGICAL_OPERATOR}, {"||", LOGICAL_OPERATOR},
    {"<<", BITWISE_OPERATOR}, {">>", BITWISE_OPERATOR}, {"&=", ASSIGNMENT_OPERATOR},
    {"|=", ASSIGNMENT_OPERATOR}, {"^=", ASSIGNMENT_OPERATOR}, {"##", SPECIAL_SYMBOL},
    {"+", ARITHMETIC_OPERATOR}, {"-", ARITHMETIC_OPERATOR}, {"*", ARITHMETIC_OPERATOR},
    {"/", ARITHMETIC_OPERATOR}, {"%", ARITHMETIC_OPERATOR}, {"=", ASSIGNMENT_OPERATOR},
    {"<", RELATIONAL_OPERATOR}, {">", RELATIONAL_OPERATOR}, {"!", LOGICAL_OPERATOR},
    {"&", BITWISE_OPERATOR}, {"|", BITWISE_OPERATOR}, {"^", BITWISE_OPERATOR},
    {"~", BITWISE_OPERATOR}
};

static int is_keyword(const char *word)
{
    size_t i;
    for (i = 0; i < sizeof(keywords) / sizeof(keywords[0]); i++)
        if (strcmp(word, keywords[i]) == 0)
            return 1;
    return 0;
}

static int emit_token(const char *text, TokenType type, int line)
{
    Token token;
    size_t length = strlen(text);

    if (length >= sizeof(token.lexeme))
    {
        fprintf(stderr, "ERROR: Token too long at line %d.\n", line);
        return FAILURE;
    }

    memcpy(token.lexeme, text, length + 1);
    token.type = type;
    token.line_number = line;
    display_token(token);
    return SUCCESS;
}

static int read_word_or_number(FILE *fp, int first, int *line)
{
    char buffer[TOKEN_LEXEME_SIZE];
    size_t i = 0;
    int ch;
    int numeric = isdigit((unsigned char)first);
    int has_dot = 0;
    int has_exponent = 0;
    int previous = first;
    int valid_number = 1;

    buffer[i++] = (char)first;
    while ((ch = fgetc(fp)) != EOF)
    {
        if (isalnum((unsigned char)ch) || ch == '_')
        {
            if (i + 1 >= sizeof(buffer))
            {
                fprintf(stderr, "ERROR: Token too long at line %d.\n", *line);
                return FAILURE;
            }
            buffer[i++] = (char)ch;
            if (numeric && (ch == 'e' || ch == 'E')) has_exponent = 1;
            previous = ch;
        }
        else if (numeric && ch == '.' && !has_dot && !has_exponent)
        {
            if (i + 1 >= sizeof(buffer)) return FAILURE;
            buffer[i++] = (char)ch;
            has_dot = 1;
            previous = ch;
        }
        else if (numeric && (ch == '+' || ch == '-') && (previous == 'e' || previous == 'E'))
        {
            if (i + 1 >= sizeof(buffer)) return FAILURE;
            buffer[i++] = (char)ch;
            previous = ch;
        }
        else
        {
            if (ungetc(ch, fp) == EOF) return FAILURE;
            break;
        }
    }
    buffer[i] = '\0';

    if (numeric)
    {
        size_t j;
        int mantissa_digits = 0;
        int exponent_digits = 0;
        int in_exponent = 0;
        for (j = 0; j < i; j++)
        {
            unsigned char c = (unsigned char)buffer[j];
            if (isdigit(c))
            {
                if (in_exponent) exponent_digits++;
                else mantissa_digits++;
            }
            else if (buffer[j] == 'e' || buffer[j] == 'E')
            {
                if (in_exponent || !has_exponent) valid_number = 0;
                in_exponent = 1;
            }
            else if (buffer[j] == '+' || buffer[j] == '-')
            {
                if (j == 0 || (buffer[j - 1] != 'e' && buffer[j - 1] != 'E')) valid_number = 0;
            }
            else if (buffer[j] == '.')
            {
                if (!has_dot) valid_number = 0;
            }
            else
                valid_number = 0;
        }
        if (mantissa_digits == 0 || (has_exponent && exponent_digits == 0)) valid_number = 0;
        return emit_token(buffer, valid_number ? ((has_dot || has_exponent) ? FLOAT_CONSTANT : INTEGER_CONSTANT) : UNKNOWN_TOKEN, *line);
    }

    return emit_token(buffer, is_keyword(buffer) ? KEYWORD : IDENTIFIER, *line);
}

static int read_quoted(FILE *fp, int quote, int start_line, TokenType type, int *line)
{
    char buffer[TOKEN_LEXEME_SIZE];
    size_t i = 0;
    int ch;
    int closed = 0;

    buffer[i++] = (char)quote;
    while ((ch = fgetc(fp)) != EOF)
    {
        if (i + 1 >= sizeof(buffer))
        {
            fprintf(stderr, "ERROR: Quoted token too long at line %d.\n", start_line);
            return FAILURE;
        }
        buffer[i++] = (char)ch;
        if (ch == '\\')
        {
            ch = fgetc(fp);
            if (ch == EOF) break;
            if (i + 1 >= sizeof(buffer)) return FAILURE;
            buffer[i++] = (char)ch;
        }
        else if (ch == quote)
        {
            closed = 1;
            break;
        }
        else if (ch == '\n')
        {
            (*line)++;
            break;
        }
    }
    buffer[i] = '\0';
    if (!closed)
    {
        fprintf(stderr, "ERROR: Unterminated %s starting at line %d.\n",
                type == STRING_LITERAL ? "string literal" : "character constant", start_line);
        emit_token(buffer, UNKNOWN_TOKEN, start_line);
        return FAILURE;
    }
    return emit_token(buffer, type, start_line);
}

static int read_comment(FILE *fp, int second, int start_line, int *line)
{
    char buffer[TOKEN_LEXEME_SIZE];
    size_t i = 0;
    int ch;
    int truncated = 0;

    buffer[i++] = '/';
    buffer[i++] = (char)second;
    if (second == '/')
    {
        while ((ch = fgetc(fp)) != EOF && ch != '\n')
        {
            if (i + 1 < sizeof(buffer)) buffer[i++] = (char)ch;
            else truncated = 1;
        }
        if (ch == '\n' && ungetc(ch, fp) == EOF) return FAILURE;
    }
    else
    {
        int previous = 0;
        int closed = 0;
        while ((ch = fgetc(fp)) != EOF)
        {
            if (i + 1 < sizeof(buffer)) buffer[i++] = (char)ch;
            else truncated = 1;
            if (ch == '\n') (*line)++;
            if (previous == '*' && ch == '/') { closed = 1; break; }
            previous = ch;
        }
        if (!closed)
        {
            buffer[i] = '\0';
            fprintf(stderr, "ERROR: Unterminated block comment at line %d.\n", start_line);
            emit_token(buffer, UNKNOWN_TOKEN, start_line);
            return FAILURE;
        }
    }
    buffer[i] = '\0';
    if (truncated)
    {
        fprintf(stderr, "ERROR: Comment exceeds the maximum display length at line %d.\n", start_line);
        return FAILURE;
    }
    return emit_token(buffer, COMMENT, start_line);
}

static int read_preprocessor(FILE *fp, int start_line)
{
    char buffer[TOKEN_LEXEME_SIZE];
    size_t i = 0;
    int ch;

    buffer[i++] = '#';
    while ((ch = fgetc(fp)) != EOF && ch != '\n')
    {
        if (i + 1 >= sizeof(buffer))
        {
            fprintf(stderr, "ERROR: Preprocessor line too long at line %d.\n", start_line);
            return FAILURE;
        }
        buffer[i++] = (char)ch;
    }
    if (ch == '\n' && ungetc(ch, fp) == EOF) return FAILURE;
    buffer[i] = '\0';
    return emit_token(buffer, PREPROCESSOR_DIRECTIVE, start_line);
}

static int read_operator_or_symbol(FILE *fp, int first, int line)
{
    char candidate[4] = { (char)first, '\0', '\0', '\0' };
    char best[4] = { (char)first, '\0', '\0', '\0' };
    TokenType best_type = UNKNOWN_TOKEN;
    size_t i;
    int ch;
    size_t best_length = 0;

    if (strchr("(){}[];,.:?", first) != NULL)
        return emit_token(best, SPECIAL_SYMBOL, line);

    ch = fgetc(fp);
    if (ch != EOF)
    {
        candidate[1] = (char)ch;
        for (i = 0; i < sizeof(operators) / sizeof(operators[0]); i++)
        {
            if (strcmp(candidate, operators[i].text) == 0 && strlen(operators[i].text) > best_length)
            {
                strcpy(best, candidate);
                best_type = operators[i].type;
                best_length = 2;
            }
        }

        if ((first == '<' && ch == '<') || (first == '>' && ch == '>'))
        {
            int third = fgetc(fp);
            if (third == '=')
            {
                candidate[2] = '=';
                for (i = 0; i < sizeof(operators) / sizeof(operators[0]); i++)
                    if (strcmp(candidate, operators[i].text) == 0)
                    {
                        strcpy(best, candidate);
                        best_type = operators[i].type;
                        best_length = 3;
                    }
            }
            else if (third != EOF && ungetc(third, fp) == EOF) return FAILURE;
        }

        if (best_length == 0 && ungetc(ch, fp) == EOF) return FAILURE;
        else if (best_length == 1 && ungetc(ch, fp) == EOF) return FAILURE;
        else if (best_length == 2 && best[1] != (char)ch)
            return FAILURE;
        else if (best_length == 2 && ((first == '<' || first == '>') && ch == best[1]))
        {
            /* Two-character shift operator consumed; a third non-'=' char was pushed back above. */
        }
    }

    if (best_length == 0)
    {
        candidate[1] = '\0';
        for (i = 0; i < sizeof(operators) / sizeof(operators[0]); i++)
            if (strcmp(candidate, operators[i].text) == 0)
            {
                best_type = operators[i].type;
                best_length = 1;
                break;
            }
        if (best_length == 0) return emit_token(candidate, UNKNOWN_TOKEN, line);
        strcpy(best, candidate);
    }
    return emit_token(best, best_type, line);
}

int lexer(FILE *fp)
{
    int first = fgetc(fp);

    if (first == EOF)
    {
        if (ferror(fp))
        {
            printf(RED "ERROR: Unable to read source file.\n" RESET);
            return FAILURE;
        }

        printf(YELLOW "\nWARNING: Source file is empty.\n" RESET);
        printf("No tokens found.\n");

        return SUCCESS;
    }

    ungetc(first, fp);

    int ch;
    int line = 1;
    int at_line_start = 1;

    while ((ch = fgetc(fp)) != EOF)
    {
        int start_line = line;

        if (ch == '\n')
        {
            line++;
            at_line_start = 1;
            continue;
        }
        if (isspace((unsigned char)ch))
            continue;

        if (at_line_start && ch == '#')
        {
            if (read_preprocessor(fp, start_line) == FAILURE) return FAILURE;
            at_line_start = 0;
            continue;
        }
        at_line_start = 0;

        if (isalpha((unsigned char)ch) || ch == '_' || isdigit((unsigned char)ch))
        {
            if (read_word_or_number(fp, ch, &line) == FAILURE) return FAILURE;
            continue;
        }
        if (ch == '"' || ch == '\'')
        {
            TokenType type = (ch == '"') ? STRING_LITERAL : CHARACTER_CONSTANT;
            if (read_quoted(fp, ch, start_line, type, &line) == FAILURE) return FAILURE;
            continue;
        }
        if (ch == '/')
        {
            int next = fgetc(fp);
            if (next == '/' || next == '*')
            {
                if (read_comment(fp, next, start_line, &line) == FAILURE) return FAILURE;
                continue;
            }
            if (next != EOF && ungetc(next, fp) == EOF) return FAILURE;
        }
        if (read_operator_or_symbol(fp, ch, start_line) == FAILURE)
            return FAILURE;
    }

    display_token_footer();
    return SUCCESS;
}
