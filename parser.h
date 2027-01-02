#ifndef PARSER_H
#define PARSER_H
#include "lexer.h"
#include "ast.h"

Program *parse(Token *tokenBuffer);   // declaration: "lex exists, takes a FILE *, returns int"

void free_program(Program *prog);

#endif