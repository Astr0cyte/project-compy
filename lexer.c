//IN: lexemes (c code; '.i')
//OUT: tokens & success/failure error codes.

#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "lexer.h"
#define BUFFER_SIZE 1024 // Array is statically sized for now. Dynamic sizing will come later.
#define CONTAINER 32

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
    TOK_IDENTIFIER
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
    Token tokenBuffer[BUFFER_SIZE];
    char container[CONTAINER]; // this can be a char because it is used in a safe place after 'EOF' is checked.
    int contLastByte = 1;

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

                // Constant handling first
                if(isdigit(ch)) {
                    container[contLastByte - 1] = ch;
                    contLastByte++;

                    while(((ch = fgetc(input)) != EOF) &&
                          (!(isspace(ch))) &&
                          (isdigit(ch))) {
                        container[contLastByte - 1] = ch;
                        contLastByte++;
                    }

                    // Word boundary check.
                    if(isalpha(ch) || (ch == '_')) {
                        // INVALID.
                    }

                }


                /*
                container[contLastByte - 1] = ch; // assign current character to last valid container slot
                contLastByte++; // null byte location shifts up by 1

                // search for keyword, identifiers.
                while(((ch = fgetc(input)) != EOF) && 
                        (!(isspace(ch))) && 
                        ((isalnum(ch)) || (ch == '_'))) {  // while the characters are alphanumeric or an underscore, keep reading them into conainer.
                    container[contLastByte - 1] = ch;
                    contLastByte++;
                }

                ungetc(ch, input); // to prevent consuming potential '(', ')' (etc) characters after reading them as not alphanumeric.

                container[contLastByte - 1] = '\0'; // assuming that the last valid char is at charCount - 1
                */
                if(strcmp(container, "int") == 0) {
                    tokenBuffer[idx].type = TOK_INT_KEYWORD;
                    fprintf(stderr, "[%s, INT] \n", container);
                    idx++;
                    contLastByte = 1;
                    // no need to reset array - adding '\0' will always happen at the end of the string I am examining which means nothing gets read past \0 and it is dead memory that gets cleaned up at function return.

                } else if (strcmp(container, "void") == 0) {
                    tokenBuffer[idx].type = TOK_VOID_KEYWORD;
                    fprintf(stderr, "[%s, VOI] \n", container);
                    idx++;
                    contLastByte = 1;

                } else if (strcmp(container, "return") == 0) {
                    tokenBuffer[idx].type = TOK_RETURN_KEYWORD;
                    fprintf(stderr, "[%s, RET] \n", container);
                    idx++;
                    contLastByte = 1;

                } else if(isdigit(container[0])) {
                    tokenBuffer[idx].type = TOK_CONSTANT; 
                    fprintf(stderr, "[%s, CON] \n", container);
                    tokenBuffer[idx].lexeme = malloc(contLastByte * sizeof(char)); // reserving space for lexeme pointer.
                    memcpy(tokenBuffer[idx].lexeme, container, contLastByte); // copy constant over to payload.
                    idx++;
                    contLastByte = 1;

                } else if (isascii(container[0])){ 
                    tokenBuffer[idx].type = TOK_IDENTIFIER;
                    fprintf(stderr, "[%s, ID] \n", container);
                    tokenBuffer[idx].lexeme = malloc(contLastByte * sizeof(char));
                    memcpy(tokenBuffer[idx].lexeme, container, contLastByte);
                    idx++;
                    contLastByte = 1;

                } else {
                    printf("Invalid characters detected. Characters must be in ASCII format.\n");
                    return 1;
                }
            }
        } // end outer if/else chain
    } // end outer while loop
    return 0;
}

