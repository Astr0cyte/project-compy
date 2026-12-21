#ifndef PARSER_H
#define PARSER_H
#include "ast.h"

#include <stdio.h>      // needed for the FILE type

int parse(FILE *input);   // declaration: "lex exists, takes a FILE *, returns int"

#endif