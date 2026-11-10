#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "simpleshell.h"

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
            if (strcmp(line, "\n") != 0) // Checks if you have something written down rather than just pressing enter.
            {
            Command cmd = {0};
     
            tokenize(line, cmd.args, &cmd.arg_count); // tokens are stored in cmd.args, cmd.arg_count keeps track of the number of tokens created.
            if(parse_redirection(&cmd)){   // fills in cmd.redirection. Also clears out the tokens created for these operators and operands.
               dispatch_command(&cmd);
            }
            else{
                printf("ERROR: Provide an operand for redirection operators. Refer to the user manual for help.\n");
            }
            
           
            }
        }
    
    }
}
