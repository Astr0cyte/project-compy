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

*/ 

#include "parser.h"
#include "ast.h"



int parse(FILE *input) {
    (void)input;   // not used yet; stops an "unused parameter" warning
    return 0;      // stub: pretends parsing succeeded
}

