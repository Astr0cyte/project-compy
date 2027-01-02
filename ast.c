#include <string.h>
#include <stdlib.h>
#include "ast.h" // Structs for each node type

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

Function *createFunctionNode(Identifier *id, Statement *body) {
    Function *function = malloc(sizeof(Function));
    function->id = id;
    function->body = body;
    return function;
}

Program *createProgramNode(Function *function) {
    Program *prog = malloc(sizeof(Program));
    prog->function = function;
    return prog;
}

