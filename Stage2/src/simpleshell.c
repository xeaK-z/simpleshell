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
            // Init
            int INPUT_REDIRECTION = 0;
            int OUTPUT_REDIRECTION = 0;
            int INPUT_OPERAND_POSITION;
            int OUTPUT_OPERAND_POSITION;

            char *args[MAX_ARGS] = {NULL}; 
            pointerToArgs = args;
              
            if (strcmp(buffer, "\n") != 0) // Checks if you have something written down rather than just pressing enter.
            {
            int x = 0;
            int *numOfTokens = &x;

            createTokens(buffer, args, numOfTokens); // tokens are stored in args, numOfTokens keeps track of the number of tokens created.
            
            for(int z = 0; z < *numOfTokens; ++z){
                if(strcmp(args[z], "<") == 0){
                   // printf("found a <\n");
                    INPUT_REDIRECTION = 1;
                    INPUT_OPERAND_POSITION = z+1;
                }
                else if (strcmp(args[z], ">") == 0){
                //    printf("found a <\n");
                    OUTPUT_REDIRECTION = 1;
                    OUTPUT_OPERAND_POSITION = z + 1;
                }
            }

            printf("OUTPUT REDIRECTION IS %d\n", OUTPUT_REDIRECTION);
            executeInternalCommand(pointerToArgs, numOfTokens, INPUT_REDIRECTION, INPUT_OPERAND_POSITION, OUTPUT_REDIRECTION, OUTPUT_OPERAND_POSITION);
           
            }
        }
    
    }
}
