#ifndef LEXER_H
#define LEXER_H

#include <stdio.h>      // needed for the FILE type

typedef enum {
    TOK_INT_KEYWORD,
    TOK_VOID_KEYWORD,
    TOK_RETURN_KEYWORD,
    TOK_OPEN_PARENTH,
    TOK_CLOSE_PARENTH,
    TOK_OPEN_BRACE,
    TOK_CLOSE_BRACE,
    TOK_SEMICOLON,
    TOK_CONSTANT,
    TOK_IDENTIFIER,
    TOK_EOB
}TokenType;

typedef struct {
    TokenType type;
    char *lexeme;
    int line;
}Token;

Token *lex(FILE *input);   // declaration: "lex exists, takes a FILE *, returns int"

#endif