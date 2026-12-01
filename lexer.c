//IN: lexemes (c code; '.i')
//OUT: tokens & success/failure error codes.

#include "lexer.h"
#define MAX_DATA_SIZE 1000

// file has been opened in main and has been passed in
int lex(FILE *input) {
    int ch;
    int count = 0;

    while ((ch = fgetc(input)) != EOF) { // THIS WORKS!
        count++;
    }

    printf("Total number of characters: %d\n", count);
    return 0;
}
