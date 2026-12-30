#include <string.h>
#include <stdlib.h>
#include "ast.h"

typedef struct  { char *name; int length; } Identifier; // leaf node
typedef struct  { int number; } Int; // leaf node
typedef struct  { Int *value; } Expression;
typedef struct  { Expression *exp; } Statement;
typedef struct  { Identifier *name; Statement *body; } Function;
typedef struct  { Function *function; } Program;

Identifier *createIdentifierNode(char *name) {
    Identifier *id = malloc(sizeof(Identifier));
    id->name = name;
    id->length = strlen(name);
    return id;
}

Int *createIntNode(int number) {
    Int *value = malloc(sizeof(Int));
    value->number = number;
    return value;
}

Expression *createExpressionNode(Int *value) {
    Expression *exp = malloc(sizeof(Expression));
    exp->value = value;
    return exp;
}

Statement *createStatementNode(Expression *exp) {
    Statement *body = malloc(sizeof(Statement));
    body->exp = exp;
    return body;
}

Function *createFunctionNode(Identifier *name, Statement *body) {
    Function *function = malloc(sizeof(Function));
    function->name = name;
    function->body = body;
    return function;
}

Program *createProgramNode(Function *function) {
    Program *prog = malloc(sizeof(Program));
    prog->function = function;
    return prog;
}

//TODO: add a cleanup function which frees allocated memory.