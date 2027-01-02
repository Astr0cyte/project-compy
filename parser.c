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
#include <stdlib.h>
#include "parser.h"
#include "lexer.h"
#include "ast.h"

// Prototypes
void free_program(Program *prog);
void free_function(Function *function);
void free_statement(Statement *statement);
void free_expression(Expression *exp);

Program *parse_program(Token *tokenBuffer, int *cursor);
Function *parse_function(Token *tokenBuffer, int *cursor);
Statement *parse_statement(Token *tokenBuffer, int *cursor);
Expression *parse_expression(Token *tokenBuffer, int *cursor);

void print_program(Program *prog);
void print_function(Function *func);
void print_statement(Statement *stat);
void print_expression(Expression *exp);

// Early recursive freeing functions
void free_program(Program *prog) {
    free_function(prog->function); // Remember: '->' dereferences prog and retrieves the address of function
    free(prog);
    return;
}

void free_function(Function *func) {
    free_statement(func->body);
    free(func->id);
    free(func);
    return;
}

void free_statement(Statement *stat) {
    free_expression(stat->exp);
    free(stat);
    return;
}

void free_expression(Expression *exp) {
    free(exp->value);
    free(exp);
    return;
}

// Recursive descent parsing.
// INVARIANT: A parent node that has at least ONE child that is a leaf node must extract and save raw payload 
// data from the token buffer (for creating a node).

// 1: 
Program *parse_program(Token *tokenBuffer, int *cursor) {
    if(tokenBuffer[*cursor].type != TOK_INT_KEYWORD){
        printf("Parsing error: int keyword expected but not present.\n");
        return NULL;
    }
    *cursor += 1; // The local copy of cursor is now a pointer variable.

    Program *prog = createProgramNode(parse_function(tokenBuffer, cursor)); // recurse + constructor call in one line.
    
    // Post-recursion check.
    if(tokenBuffer[*cursor].type != TOK_EOB) {
        printf("Parsing error: 'EOB' expected but not present.\n");
        free_program(prog); // call to recursive memory free-ing function.
        return NULL;
    }

    return prog;                                                            
}

// 2: 
Function *parse_function(Token *tokenBuffer, int *cursor) {
    if(tokenBuffer[*cursor].type != TOK_IDENTIFIER) {
        printf("Parsing error: identifier expected but not present.\n");
        return NULL;
    }
    char *id_name = tokenBuffer[*cursor].lexeme;
    *cursor += 1;

    if(tokenBuffer[*cursor].type != TOK_OPEN_PARENTH) {
        printf("Parsing error: '(' expected but not present.\n");
        return NULL;    
    }
    *cursor += 1;

    if(tokenBuffer[*cursor].type != TOK_VOID_KEYWORD) {
        printf("Parsing error: 'void' keyword expected but not present.\n");
        return NULL;
    }
    *cursor += 1;

    if(tokenBuffer[*cursor].type != TOK_CLOSE_PARENTH) {
        printf("Parsing error: ')' expected but not present.\n");
        return NULL;
    }
    *cursor += 1;

    if(tokenBuffer[*cursor].type != TOK_OPEN_BRACE) {
        printf("Parsing error: '{' expected but not present.\n");
        return NULL;    
    }
    *cursor += 1;
    
    Identifier *id = createIdentifierNode(id_name);
    Function *func = createFunctionNode(id, parse_statement(tokenBuffer, cursor));

    // Post-recursion check.
    if(tokenBuffer[*cursor].type != TOK_CLOSE_BRACE){
        printf("Parsing error: '}' expected but not present.\n");
        free_function(func);
        return NULL;
    }
    *cursor += 1;

    return func;
}

// 3:
Statement *parse_statement(Token *tokenBuffer, int *cursor) {
    if(tokenBuffer[*cursor].type != TOK_RETURN_KEYWORD){
        printf("Parsing error: return statement expected but not present.\n");
        return NULL;
    }
    *cursor += 1;

    Statement *stat = createStatementNode(parse_expression(tokenBuffer, cursor));
    
    // Post-recursion check.
    if(tokenBuffer[*cursor].type != TOK_SEMICOLON){
        printf("Parsing error: ';' expected but not present.\n");
        free_statement(stat);
        return NULL;
    }
    *cursor += 1;

    return stat;
}

// 4: 
Expression *parse_expression(Token *tokenBuffer, int *cursor) {
    if(tokenBuffer[*cursor].type != TOK_CONSTANT){ // constant = Int struct which holds int.
        printf("Parsing error: constant expected but not present.\n");
        return NULL;
    }
    // Consume constant value
    char *endptr;
    long const_val;
    // Converting to long for strtol, then back to int after.
    const_val = strtol(tokenBuffer[*cursor].lexeme, &endptr, 10);
    *cursor += 1;

    Int *num = createIntNode((int)const_val); // type casted back to int because my compiler does not support 64-bit.
    Expression *exp = createExpressionNode(num);
    return exp;
}

// Printing functions
void print_program(Program *prog) {
    if(prog == NULL) {
        return;
    }
    printf("Program -> Function\n");
    return print_function(prog->function);
}

void print_function(Function *func) {
    printf("Function -L> Identifier: %s\nFunction -R> Statement\n", func->id->name);
    return print_statement(func->body);
}

void print_statement(Statement *stat) {
    printf("Statement -> Expression\n");
    return print_expression(stat->exp);
}

void print_expression(Expression *exp) {
    printf("Expression -> Int: %d\n", exp->value->number);
    return;
}

Program *parse(Token *tokenBuffer) {

    int cursor = 0;
    Program *head = parse_program(tokenBuffer, &cursor);

    print_program(head);

    return head; // return the address to the Program node (root) of AST.
}

