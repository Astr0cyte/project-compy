#ifndef AST_H
#define AST_H

typedef struct  { char *name; int length; } Identifier;
typedef struct  { int number; } Int;
typedef struct  { Int *value; } Expression;
typedef struct  { Expression *exp; } Statement;
typedef struct  { Identifier *name; Statement *body; } Function;
typedef struct  { Function *function; } Program;

Identifier *createIdentifierNode(char *name);
Int *createIntNode(int number);
Expression *createExpressionNode(Int *value);
Statement *createStatementNode(Expression *exp);
Function *createFunctionNode(Identifier *name, Statement *body);
Program *createProgramNode(Function *function);

#endif