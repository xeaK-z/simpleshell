#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

#include "simpleshell.h"
#define SEPARATOR " \n\t"
#define MAX_ARGS 64

extern char ** environ;

int main(int argc, char*argv[])
{
    char **pointerToArgs;
    char buffer[1024];  
    char prompt[1200];
    char currentDir[1024];
    
    // Initilization
    FILE *pFile = stdin;  // Default the file pointer to standard input
    changeShellEnviron(argv[0]); // Change shell environment variable to full path of the executable shell program.
    
    if(argv[1]){ 
        pFile = fopen(argv[1], "r"); 

        if(!pFile){ 
            printf("ERROR : File %s is invalid\n", argv[1]);
            exit(1);}
    }
    
    while(!feof(pFile)){
        if (pFile == stdin)
        {
            getcwd(currentDir, sizeof(currentDir));
            sprintf(prompt, "%s ==>", currentDir);
            fputs(prompt, stdout);
        }

        if(fgets(buffer, 1024, pFile))
        {
            char *args[MAX_ARGS] = {NULL}; 
            pointerToArgs = args;
              
            if (strcmp(buffer, "\n") != 0) // if you haven't wrote anything and just pressed enter.
            {
                            
            int x = 0;
            int *numOfTokens = &x;

            createTokens(buffer, args, numOfTokens); // tokens are stored in args, numOfTokens keeps track of the number of tokens created.
           
            // Check for internal commands
            if(strcmp(pointerToArgs[0], "quit") == 0)
            {
                if(!pointerToArgs[1]){ exit(0); }
                else{ displayTooManyArgsError(); }
            }

            else if (strcmp(pointerToArgs[0], "help") == 0)
            {
                if(!pointerToArgs[1]){
                char command[1024];
                returnCommandToDisplayHelpManual(command);                
                system(command);
                }
                else{ displayTooManyArgsError(); }
            }

            else if (strcmp(pointerToArgs[0], "clr") == 0)
                {   
                    if (!pointerToArgs[1])
                    { system("clear"); }
                    else{ displayTooManyArgsError(); }                    
                }
    
            else if(strcmp(pointerToArgs[0], "echo") == 0 ){
                if(pointerToArgs[1])
                {
                    char strcatBuffer[100] = "";
                    joinToken(strcatBuffer, *numOfTokens, pointerToArgs); // Joint tokens are stored in strcatBuffer
                    
                    printf("%s\n", strcatBuffer);
                }

            }

            else if (strcmp(pointerToArgs[0], "dir") == 0)
            {   
                if (pointerToArgs[2]){
                    displayTooManyArgsError();
                }
                else if (pointerToArgs[1])
                {
                    char cmd[100];
                    sprintf(cmd, "ls -al %s", pointerToArgs[1]);  // Here create the bash command to be used for listing files of a directory
                    system(cmd);
                }
                else{
                    system("ls -al");
                }
                
            }

            else if(strcmp(pointerToArgs[0], "cd") == 0)
            {
                if (pointerToArgs[2]){
                    displayTooManyArgsError();
                }      
                
                else if (pointerToArgs[1]){
                    ChangeDirTo(pointerToArgs[1]);
                }
                
                else{
                    PrintCurrDir();
                }
            }

            else if(strcmp(pointerToArgs[0], "environ") == 0)
            {
                if(!pointerToArgs[1]){ PrintEnvironStr(); }
                else{ displayTooManyArgsError(); }                        
            }

            else if (strcmp(pointerToArgs[0], "pause") == 0)
            {
                if(!pointerToArgs[1]) {
                getpass("Press enter to continue...");
                 }
                else{ displayTooManyArgsError(); }
                
            }
            else{ // Command is invalid
                printf("%s is not a valid command. Type help to check the user manual.\n", pointerToArgs[0]);
            }
            }
        }
    
    }
}

