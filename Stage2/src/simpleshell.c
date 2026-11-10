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
    char line[MAX_BUFFER];  
    // Initilization
    FILE *input = stdin;  // Default the file pointer to standard input
    set_shell_env(argv[0]); // Change shell environment variable to full path of the executable shell program.
    
    if(argv[1]){ 
        input = fopen(argv[1], "r"); 

        if(!input){  // check if file was valid
            printf("ERROR : File %s is invalid\n", argv[1]);
            exit(1);}
    }
    
    while(!feof(input)){
        if (input == stdin)
        {
            display_prompt();
        }

        if(fgets(line, MAX_BUFFER, input))
        {
            char *args[MAX_ARGS] = {NULL}; 
              
            if (strcmp(line, "\n") != 0) // Checks if you have something written down rather than just pressing enter.
            {
            int count = 0;
            int *arg_count = &count;
            int error = 0;
     
            tokenize(line, args, arg_count); // tokens are stored in args, arg_count keeps track of the number of tokens created.
            Redirection redirection = parse_redirection(args, arg_count, &error);   // create Redirection object. Also clears out the tokens created for these operators and operands.             
            if(!error){
               dispatch_command(args, arg_count, redirection);
            }
            else{
                printf("ERROR: Provide an operand for redirection operators. Refer to the user manual for help.\n");
            }
            
           
            }
        }
    
    }
}
