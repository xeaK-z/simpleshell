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
            int error = 0;
     
            createTokens(buffer, args, numOfTokens); // tokens are stored in args, numOfTokens keeps track of the number of tokens created.
            Redirection redirection = takeOutRedirectionFromTokensAndInitialize(args, numOfTokens, &error);   // create Redirection object. Also clears out the tokens created for these operators and operands.             
            if(!error){
               checkForCommandAndRun(pointerToArgs, numOfTokens, redirection);
            }
            else{
                printf("ERROR: Provide an operand for redirection operators. Refer to the user manual for help.\n");
            }
            
           
            }
        }
    
    }
}
