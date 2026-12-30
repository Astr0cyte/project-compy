/* 
IN: tokens
OUT: abstract syntax tree

CST: how to *read/consume* the tokens.
Notation for CST - BNF/EBNF: 

<program> ::= <function>
<function> ::= "int" <identifier> "(" "void" ")" "{" <statement> "}"
<statement> ::= "return" <exp> ";"
<exp> ::= <int>
<identifier> ::= ? An identifier token ?
<int> ::= ? A constant token ?


AST: how to *write* the consumed tokens into a structure to pass onto the code generator
Notation for AST - ASDL: 

program = Program(function_definition)
function_definition = Function(identifier name, statement body)
statement = Return(exp)
exp = Constant(int)


*/ 

#include "parser.h"
#include "lexer.h"
#include "ast.h"

// Recursive descent parsing!

// Parsing function 1: Program
void parse_program(int *cursor) {
    // call parse_function
}
// 2: Function
void parse_function(int *cursor) {
    // call parse_statement
    // one leaf node is attached to this one.
}
// 3: Statement
void parse_statement(int *cursor) {
    // call parse_expression
}
// 4: Expression
void parse_expression(int *cursor) {
    // two leaf nodes are attached to this one.
}

int parse(Token *tokenBuffer) {

    Program *programNode = malloc(sizeof(Program)); // recursive, so will contain the size of entire AST.
    int cursor = 0;

    parse_program(&cursor);

    return 0;      // stub: pretends parsing succeeded
}

