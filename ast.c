/*
AST: how to *write* the consumed tokens into a structure to pass onto the code generator
Notation for AST - ASDL: 

program = Program(fsunction_definition)
function_definition = Function(identifier name, statement body)
statement = Return(exp)
exp = Constant(int)

*/
typedef struct  { char *name; } Identifier;
typedef struct  { int number; } Int;
typedef struct  { Int *value; } Expression;
typedef struct  { Expression *exp; } Statement;
typedef struct  { Identifier *name; Statement *body; } Function;
typedef struct  { Function *function; } Program;

