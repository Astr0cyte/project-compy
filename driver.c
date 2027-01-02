// a command line program that accepts a path to a C source file as its only argument.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "lexer.h" // Holds token declaration for token buffer to be passed from lexer into driver.
#include "ast.h"
#include "parser.h"
//#include "codegen.h"

char* genFileName(const char *passedFilename, char select) {

    const char *dot = strrchr(passedFilename, '.'); 
    size_t characters = dot - passedFilename; 

    switch(select) {

        case 1: { // preprocessed file name
            char *processedFilename = (char *) malloc(characters + 3);
            memcpy(processedFilename, passedFilename, characters);

            // Add preprocessed file extension & null byte.
            processedFilename[characters] = '.';
            processedFilename[characters + 1] = 'i';
            processedFilename[characters + 2] = '\0';

            return processedFilename;
        }

        case 2: { // assembly file name
            char *processedFilename = (char *) malloc(characters + 3);
            memcpy(processedFilename, passedFilename, characters);

            // Add assembly file extension & null byte.
            processedFilename[characters] = '.'; // Needs to be added to HIGHER memory, so '+' is required.
            processedFilename[characters + 1] = 's';
            processedFilename[characters + 2] = '\0';

            return processedFilename;
        }

        case 3: { // executable file name
            char *processedFilename = (char *) malloc(characters + 1);
            memcpy(processedFilename, passedFilename, characters);

            // Add null byte.
            processedFilename[characters] = '\0';

            return processedFilename;
        }
    }
    return NULL;
}

int runPreProcessor(const char *passedInFilename, const char *passedOutFilename) {
    if(!passedInFilename || !passedOutFilename) {
        return -1;
    }

    int total_len = snprintf(NULL, 0, "gcc -E -P %s -o %s", passedInFilename, passedOutFilename); // calculating overall length for the buffer.
    char command[total_len + 1];

    snprintf(command, sizeof(command), "gcc -E -P %s -o %s", passedInFilename, passedOutFilename);

    return system(command);
}

int main(int argc, char *argv[]) {

    // CURRENT ASSUMPTION: [0] = command, [1] = filename param, [2] = first flag.
    if (argc < 2 || argc > 3) {
        fprintf(stderr, "Usage: %s, <file_name>\n", argv[0]);
        return 1;
    } 
    
    // argv is an array of addresses.
    // declaration and execution. "Declaration with an initialiser".
    // Execution: writing the address stored in argv[1] into the 8-byte pointer variable.
    const char *filename = argv[1];  // Not an ordinary char. This is a char pointer!
    const char *firstflag = argv[2]; 

    // Building filenames: case 1 = preprocessed, 2 = assembly, 3 = executable.
    const char *preprocessedFilename = genFileName(filename, 1); // The function first needs the address, then dereferences ONCE IT HAS IT.
    const char *assemblyFilename = genFileName(filename, 2);
    const char *executableFilename = genFileName(filename, 3); 

    int returnCode = runPreProcessor(filename, preprocessedFilename); // returns exit codes for main to use.
    // TODO: add reaction to returned result: 
        // check the exit status of the preprocessor process, then open the generated intermediate file as a byte stream for your lexer.
    if(returnCode != 0) {
        perror("system() failed to execute.");
        return 1;
    } 

    FILE *file = fopen(preprocessedFilename, "rb");
    if (!file) {
        perror("Could not open preprocessed file");
        return 1;
    }

    // handle lexing
    Token *tokenBuffer = lex(file);
    fclose(file);
    if (tokenBuffer == NULL) { // Is the dereference required here? NO
        fprintf(stderr, "Lexing failed\n");
        return 1;
    }
    // if --lex is the flag, exit early.
    if (firstflag != NULL && strcmp(firstflag, "--lex") == 0) {
        free(tokenBuffer);
        return 0;
    }
    
    // handle parsing
    Program *parseResult = parse(tokenBuffer); 
    if(parseResult == NULL) { // Is the dereference required here? NO
        fprintf(stderr, "Parsing failed\n");
        free(tokenBuffer);
        return 1;
    }
    // if --parse is the flag, exit early.
    if (firstflag != NULL && strcmp(firstflag, "--parse") == 0) {
        free_program(parseResult);
        free(tokenBuffer);
        return 0;
    }

    /*
    // handle codegen
    int codegenResult = cgen(parseResult); // returns int right now but will return something else once codegen is built.
    if(codegenResult == NULL) {
        fprintf(stderr, "Codegen failed\n");
        return 1; 
    }
    // if --codegen is the flag, exit early.
    if (firstflag != NULL && strcmp(firstflag, "--codegen") == 0) {
        return 0;
    }
    free(tokenBuffer);
    */
    return 0;
    // pass off to code emission -> assembling -> linking -> cleanup!
    // TODO: create a memory freeing cleanup function here - mark-sweep? Could I code a garbage collector? Is that too much?
    
}



