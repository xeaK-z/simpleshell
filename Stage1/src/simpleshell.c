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
    char buffer[1024];  // CHECK BACK 
    char * prompt = "==>";
    FILE *pFile = stdin; 
    printf("this a test ok: %s\n", argv[0]);
    
    
    //initalization
    char fullpath[1024];
    realpath(argv[0], fullpath);
    printf("fullpath: %s\n", fullpath);
    setenv("SHELL", fullpath, 1);
    
    if(argv[1]){
        pFile = fopen(argv[1], "r");
    }
    
    while(!feof(pFile)){
        if (pFile == stdin)
        {
            fputs(prompt, stdout);
        }

        if(fgets(buffer, 1024, pFile))
        {
            char *args[MAX_ARGS]; // need a better name
            pointerToArgs = args;
            
            char *test = strdup(buffer);
            if (strcmp(buffer, "\n") != 0) // if you haven't wrote anything and just pressed enter.
            {
                            
            printf("%s", test);
            printf("you type in %s\n", test);
          //  char *token = strtok(buffer, SEPARATOR);
            
            int x = 0;
            int *numOfTokens = &x;

            createTokens(buffer, args, numOfTokens); // tokens are stored in args
          //  args[x] = token;
          /*
            while(token != NULL)
            {
                x = x + 1;
                printf("token is %s\n", token);
                token = strtok(NULL, SEPARATOR);
                args[x] = token;
                
            }
                */

            if(strcmp(pointerToArgs[0], "quit") == 0)
            {
                exit(0);
            }

            else if (strcmp(pointerToArgs[0], "help") == 0)
            {
                char *path = getenv("SHELL");
                char command[1024];
                sprintf(command, "cd $(dirname '%s') && cat ../manual/readme.txt | more", path);
                system(command);
            }

            else if (strcmp(pointerToArgs[0], "clr") == 0)
                {
                    system("clear");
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
                char buffer[100];
                sprintf(buffer, "ls -al %s", pointerToArgs[1]);
                system(buffer);
            }

            else if(strcmp(pointerToArgs[0], "cd") == 0)
            {
                if (pointerToArgs[1]){
                    ChangeDirTo(pointerToArgs[1]);
                }
                else{
                    PrintCurrDir();
                }
            }

            else if(strcmp(pointerToArgs[0], "environ") == 0)
            {
                PrintEnvironStr();                            
            }

            else if (strcmp(pointerToArgs[0], "pause") == 0)
            {
                printf("THE SHELL IS PAUSED\n");
                getchar(); 
                
            }
            }
        }
    
    }


}




