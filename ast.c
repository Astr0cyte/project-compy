/*
AST: how to *write* the consumed tokens into a structure to pass onto the code generator
Notation for AST - ASDL: 

program = Program(fsunction_definition)
function_definition = Function(identifier name, statement body)
statement = Return(exp)
exp = Constant(int)

*/
#include <string.h>
#include <stdlib.h>
#include "ast.h"

typedef struct  { char *name; int length; } Identifier;
typedef struct  { int number; } Int;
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

