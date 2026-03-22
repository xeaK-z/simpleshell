#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

#include "simpleshell.h"

#define MAX_BUFFER 1024
#define SEPARATOR " \n\t"
#define MAX_ARGS 64

extern char ** environ;

int main(int argc, char*argv[])
{
    char **pointerToArgs;
    char buffer[MAX_BUFFER];  
    // Initilization
    FILE *pFile = stdin;  // Default the file pointer to standard input
    changeShellEnviron(argv[0]); // Change shell environment variable to full path of the executable shell program.
    
    if(argv[1]){ 
        pFile = fopen(argv[1], "r"); 

        if(!pFile){  // check if file was valid
            printf("ERROR : File %s is invalid\n", argv[1]);
            exit(1);}
    }
    
    while(!feof(pFile)){
        if (pFile == stdin)
        {
            displayPrompt();
        }

        if(fgets(buffer, MAX_BUFFER, pFile))
        {
            char *args[MAX_ARGS] = {NULL}; 
            pointerToArgs = args;
              
            if (strcmp(buffer, "\n") != 0) // Checks if you have something written down rather than just pressing enter.
            {
            int x = 0;
            int *numOfTokens = &x;

            createTokens(buffer, args, numOfTokens); // tokens are stored in args, numOfTokens keeps track of the number of tokens created.
            Redirection redirection = initializeRedirection(args, numOfTokens);   // create Redirection object.
            
            if(redirection.INPUT_REDIRECTION_FLAG){
                args[redirection.INPUT_OPERAND_POSITION - 1] = NULL;
                args[redirection.INPUT_OPERAND_POSITION] = NULL;
                *numOfTokens -= 2;
            }
            if(redirection.OUTPUT_REDIRECTION_FLAG){
                args[redirection.OUTPUT_OPERAND_POSITION - 1] = NULL;
                args[redirection.OUTPUT_OPERAND_POSITION] = NULL;
                *numOfTokens -= 2;
            }
                
            for(int z = 0; z < *numOfTokens; z++)
            {
                printf("after prune arg is: %s\n", args[z]);
            }
                
            checkForCommandAndRun(pointerToArgs, numOfTokens, redirection);
           
            }
        }
    
    }
}
