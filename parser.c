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

// Recursive descent parsing.
// INVARIANT: A parent node that has at least ONE child that is a leaf node must extract and save raw payload data from the token buffer.

// 1: 
Program *parse_program(Token *tokenBuffer, int *cursor) {
    if(tokenBuffer[*cursor].type != TOK_INT_KEYWORD){
        printf("Parsing error: int keyword expected but not present.");
        return;
    }
    *cursor++;

    Program *prog = createProgramNode(parse_function(tokenBuffer, &cursor)); // recurse + constructor call in one line.
    return prog;
}
// 2: 
Statement *parse_function(Token *tokenBuffer, int *cursor) {
    if(tokenBuffer[*cursor].type != TOK_IDENTIFIER) {
        printf("Parsing error: identifier expected but not present.");
        return;
    }
    char *id_name = tokenBuffer[*cursor].lexeme;
    *cursor++;

    if(tokenBuffer[*cursor].type != TOK_OPEN_PARENTH) {
        printf("Parsing error: '(' expected but not present.");
        return;    
    }
    *cursor++;

    if(tokenBuffer[*cursor].type != TOK_VOID_KEYWORD) {
        printf("Parsing error: 'void' keyword expected but not present.");
        return;
    }
    *cursor++;

    if(tokenBuffer[*cursor].type != TOK_CLOSE_PARENTH) {
        printf("Parsing error: ')' expected but not present.");
        return;
    }
    *cursor++;

    if(tokenBuffer[*cursor].type != TOK_OPEN_BRACE) {
        printf("Parsing error: '}' expected but not present.");
        return;    
    }
    *cursor++;
    
    Identifier *id = createIdentifierNode(id_name);
    Function *func = createFunctionNode(id, parse_statement(tokenBuffer, &cursor));
    return func;
}
// 3:
Statement *parse_statement(Token *tokenBuffer, int *cursor) {
    if(tokenBuffer[*cursor].type != TOK_RETURN_KEYWORD){
        printf("Parsing error: return statement expected but not present.");
        return;
    }
    *cursor++;

    Statement *stat = createStatementNode(parse_expression(tokenBuffer, &cursor));
    return stat;
}
// 4: 
Expression *parse_expression(Token *tokenBuffer, int *cursor) {
    if(tokenBuffer[*cursor].type != TOK_CONSTANT){ // constant = Int struct which holds int.
        printf("Parsing error: constant expected but not present.");
        return;
    }
    char const_val = tokenBuffer[*cursor].lexeme;
    *cursor++;

    if(tokenBuffer[*cursor].type != TOK_SEMICOLON){
        printf("Parsing error: ';' expected but not present.");
        return;
    }
    *cursor++;

    if(tokenBuffer[*cursor].type != TOK_CLOSE_BRACE){
        printf("Parsing error: '}' expected but not present.");
        return;
    }

    Int *num = createIntNode(const_val);
    Expression *exp = createExpressionNode(num);
    return exp;
}

int parse(Token *tokenBuffer) {

    int cursor = 0;

    Program *head = parse_program(tokenBuffer, &cursor);

    return 0;      // stub: pretends parsing succeeded
}

