#ifndef AST_H
#define AST_H

typedef struct  { char *name; int length; } Identifier; // leaf node
typedef struct  { int number; } Int; // leaf node
typedef struct  { Int *value; } Expression;
typedef struct  { Expression *exp; } Statement;
typedef struct  { Identifier *id; Statement *body; } Function;
typedef struct  { Function *function; } Program;

Identifier *createIdentifierNode(char *name);
Int *createIntNode(int number);
Expression *createExpressionNode(Int *value);
Statement *createStatementNode(Expression *exp);
Function *createFunctionNode(Identifier *id, Statement *body);
Program *createProgramNode(Function *function);

#endif