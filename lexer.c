//IN: lexemes (c code; '.i')
//OUT: tokens & success/failure error codes.

#include "lexer.h"
#define BUFFER_SIZE 100

typedef enum {
    TOK_INT_KEYWORD,
    TOK_VOID_KEYWORD,
    TOK_RETURN_KEYWORD,
    TOK_OPEN_PARENTH,
    TOK_CLOSE_PARENTH,
    TOK_OPEN_BRACE,
    TOK_CLOSE_BRACE,
    TOK_SEMICOLON,
    TOK_IDENTIFIER,
    TOK_CONSTANT
}TokenType;

typedef struct {
    TokenType type;
    char *lexeme;
    int line;
}Token;

// file has been opened in main and has been passed in
int lex(FILE *input) {
   
    int ch;
    int idx = 0;
    Token tk[BUFFER_SIZE];

    while ((ch = fgetc(input)) != EOF) {
        //If input starts with whitespace, trim it.
        // Else: handle stuff. How? "Finding longest match".

        // No match? error.
        // Match: convert matching substring into a token!
        // Remove that matching substring from the start of input. (remove from file?)

        if(ch == ' ') {
            continue; // What does it mean to "trim" whitespace? I have interpreted it as "skip over" that character.
        } else {
            // handle cases.
        }
    }

    return 0;
}
