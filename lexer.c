//IN: lexemes (c code; '.i')
//OUT: tokens & success/failure error codes.

#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "lexer.h"
#define BUFFER_SIZE 1024 // Array is statically sized for now. Dynamic sizing will come later.
#define CONTAINER_SIZE 32

typedef enum {
    TOK_INT_KEYWORD,
    TOK_VOID_KEYWORD,
    TOK_RETURN_KEYWORD,
    TOK_OPEN_PARENTH,
    TOK_CLOSE_PARENTH,
    TOK_OPEN_BRACE,
    TOK_CLOSE_BRACE,
    TOK_SEMICOLON,
    TOK_CONSTANT,
    TOK_IDENTIFIER,
    TOK_EOB
}TokenType;

typedef struct {
    TokenType type;
    char *lexeme;
    int line;
}Token;

// file has been opened in main and has been passed in
Token *lex(FILE *input) {
   
    int ch;
    int idx = 0;
    // Token tokenBuffer[BUFFER_SIZE]; ---token buffer doesnt persist outside of function. Needs malloc here. 
    Token *tokenBuffer = malloc(BUFFER_SIZE * sizeof(Token));
    if(tokenBuffer == NULL) { 
        printf("Could not allocate memory on heap.\n"); 
        free(tokenBuffer);
        return NULL; 
    }

    char lexemeContainer[CONTAINER_SIZE]; // this can be a char because it is used in a safe place after 'EOF' is checked.
    int lexemeSize = 0; // starts at size 1: contains '\0' to start with.

    while ((ch = fgetc(input)) != EOF) {
        
        if(isspace(ch)) {
            idx++;

        } else {
            if(ch == '(') {
                tokenBuffer[idx].type = TOK_OPEN_PARENTH;
                fprintf(stderr, "[%d, OP] \n", ch); // printf debugging statements
                idx++;

            } else if (ch == ')') {
                tokenBuffer[idx].type = TOK_CLOSE_PARENTH;
                fprintf(stderr, "[%d, CP] \n", ch);
                idx++;

            } else if (ch == '{') {
                tokenBuffer[idx].type = TOK_OPEN_BRACE;
                fprintf(stderr, "[%d, OB] \n", ch);
                idx++;

            } else if (ch == '}') {
                tokenBuffer[idx].type = TOK_CLOSE_BRACE;
                fprintf(stderr, "[%d, CB] \n", ch);
                idx++;

            } else if (ch == ';') {
                tokenBuffer[idx].type = TOK_SEMICOLON;
                fprintf(stderr, "[%d, SC] \n", ch);
                idx++;

            } else { 

                // At this point, 'ch' is either: 
                    // 1. An identifier/keyword
                    // 2. A constant
                    // 3. An invalid character
                    // By examining ch - it could be 1 character long or 6 - we can determine the "family" of tokens that it belongs to.

                // Constant family
                if(isdigit(ch)) { 
                    lexemeContainer[lexemeSize] = ch;
                    lexemeSize++;

                    while(((ch = fgetc(input)) != EOF) &&
                          (!(isspace(ch))) &&
                          (isdigit(ch))) {

                        lexemeContainer[lexemeSize] = ch;
                        lexemeSize++;
                    }

                    // Word boundary check - specifically checking for identifier/keyword family because that would imply an illegal expression.
                    if(isalpha(ch) || (ch == '_')) {
                        printf("Invalid expression: Digits followed by alphanumeric characters disallowed.\n");
                        free(tokenBuffer);
                        return NULL;
                    }

                } else if(isalnum(ch)) {
                    lexemeContainer[lexemeSize] = ch;
                    lexemeSize++;

                    while(((ch = fgetc(input)) != EOF) &&
                          (!(isspace(ch))) &&
                          (isalnum(ch))) { 

                        lexemeContainer[lexemeSize] = ch;
                        lexemeSize++;
                    }

                } else { // Catch invalid character earlier.
                    printf("Invalid characters detected. Characters must be in ASCII format.\n");
                    free(tokenBuffer);
                    return NULL;
                }

                ungetc(ch, input); // to prevent consuming potential next candidate character (such as semicolon).
                lexemeContainer[lexemeSize] = '\0'; // null byte is 

                if(strcmp(lexemeContainer, "int") == 0) {
                    tokenBuffer[idx].type = TOK_INT_KEYWORD;
                    fprintf(stderr, "[%s, INT] \n", lexemeContainer);
                    idx++;
                    lexemeSize = 0;
                    // no need to reset array - adding '\0' will always happen at the end of the string I am examining which means nothing gets read past \0 and it is dead memory that gets cleaned up at function return.

                } else if (strcmp(lexemeContainer, "void") == 0) {
                    tokenBuffer[idx].type = TOK_VOID_KEYWORD;
                    fprintf(stderr, "[%s, VOI] \n", lexemeContainer);
                    idx++;
                    lexemeSize = 0;

                } else if (strcmp(lexemeContainer, "return") == 0) {
                    tokenBuffer[idx].type = TOK_RETURN_KEYWORD;
                    fprintf(stderr, "[%s, RET] \n", lexemeContainer);
                    idx++;
                    lexemeSize = 0;

                } else if(isdigit(lexemeContainer[0])) {
                    tokenBuffer[idx].type = TOK_CONSTANT; 
                    fprintf(stderr, "[%s, CON] \n", lexemeContainer);
                    tokenBuffer[idx].lexeme = malloc(lexemeSize * sizeof(char)); // reserving space for lexeme pointer.
                    memcpy(tokenBuffer[idx].lexeme, lexemeContainer, lexemeSize); // copy constant over to payload.
                    idx++;
                    lexemeSize = 0;

                } else if(isascii(lexemeContainer[0])) { 
                    tokenBuffer[idx].type = TOK_IDENTIFIER;
                    fprintf(stderr, "[%s, ID] \n", lexemeContainer);
                    tokenBuffer[idx].lexeme = malloc(lexemeSize * sizeof(char)); // TODO: memory leak - memory never gets reallocated
                    memcpy(tokenBuffer[idx].lexeme, lexemeContainer, lexemeSize);
                    idx++;
                    lexemeSize = 0;
                } 
            }
        } // end outer if/else chain
    } // end outer while loop
    tokenBuffer[idx].type = TOK_EOB; // idx was incremented after last token was added, so it is safe to add to [idx].
    printf(stderr, "[EOB] \n");

    return tokenBuffer;
}

