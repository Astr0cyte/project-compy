// a command line program that accepts a path to a C source file as its only argument.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

char* genFileName(const char *passedFilename, char select) {
    char *container = passedFilename; 

    char *dot = strrchr(passedFilename, '.'); 
    size_t characters = dot - passedFilename; 

    switch(select) {

        case 1: { // preprocessed file name
            char *processedFilename = (char *) malloc(characters + 3);
            memcpy(processedFilename, passedFilename, characters);

            // Add preprocessed file extension & null byte.
            processedFilename[characters + 1] = '.';
            processedFilename[characters + 2] = 'i';
            processedFilename[characters + 3] = '\0';

            return processedFilename;
        }

        case 2: { // assembly file name
            char *processedFilename = (char *) malloc(characters + 3);
            memcpy(processedFilename, passedFilename, characters);

            // Add assembly file extension & null byte.
            processedFilename[characters + 1] = '.'; // Needs to be added to HIGHER memory, so '+' is required.
            processedFilename[characters + 2] = 's';
            processedFilename[characters + 3] = '\0';

            return processedFilename;
        }

        case 3: { // executable file name
            char *processedFilename = (char *) malloc(characters + 1);
            memcpy(processedFilename, passedFilename, characters);

            // Add null byte.
            processedFilename[characters + 1] = '\0';

            return processedFilename;
        }

    }
}

int runPreProcessor(const char *passedInFilename, const char *passedOutFilename) {
    if(!passedInFilename || !passedOutFilename) {
        return -1;
    }

    int total_len = snprintf(NULL, 0, "gcc -E -P %s -o %s", passedInFilename, passedOutFilename); // calculating overall length for the buffer.
    char command[total_len + 1]; // add room for null byte.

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

    // Handle building all filenames from outset
    const char *preprocessedFilename = genFileName(filename, 1); // The function first needs the address, then dereferences ONCE IT HAS IT.
    const char *assemblyFilename = genFileName(filename, 2);
    const char *executableFilename = genFileName(filename, 3); 

    int returnCode = runPreProcessor(filename, preprocessedFilename); // returns exit codes for main to use.
    // TODO: add reaction to returned result.

    // handle compilation steps
    if(strcmp(*firstflag, "--lex") == 0) {
        // handle --lex
    } else if (strcmp(*firstflag, "--parse") == 0){
        // handle --parse
    } else if (strcmp(*firstflag, "--codegen") == 0) {
        // handle --codegen
    } else {

    }
}



