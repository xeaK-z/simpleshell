#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

#define SEPARATOR " \n\t"
#define MAX_ARGS 64

extern char ** environ;

int main(int argc, char*argv[])
{
   // printf("%s\n", argv[1]);
   // printf("%s\n", argv[2]);
    char **pointerToArgs;
    char buffer[1024];  // CHECK BACK 
    char * prompt = "==>";
    FILE *pFile = stdin;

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
            printf("you type in %s\n", test);
            char *token = strtok(buffer, SEPARATOR);
            int x = 0;
            args[x] = token;
           // printf("THIS JUST A TEST OK: %s\n", *pointerToArgs++);

            while(token != NULL)
            {
                x = x + 1;
                printf("token is %s\n", token);
                token = strtok(NULL, SEPARATOR);
                args[x] = token;
                
            }
           // for(int x = 0; x < sizeof(pointerToArgs) / sizeof(pointerToArgs[0]); ++x)
            //{
             //   printf("%s\n", pointerToArgs[x]);
          // }
            if(strcmp(pointerToArgs[0], "quit") == 0)
            {
                exit(0);
            }

            else if (strcmp(pointerToArgs[0], "clr") == 0)
                {
                    system("clear");
                }
    

            else if(strcmp(pointerToArgs[0], "echo") == 0 ){
                if(pointerToArgs[1])
                {
                    char strcatBuffer[100] = "";
                    for(int i = 1; i < x; ++i)
                {
                        strcat(strcatBuffer, pointerToArgs[i]);
                        strcat(strcatBuffer, " ");
                }   
                    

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
                char currentDir[1024];
                if (pointerToArgs[1]){
                    if(chdir(pointerToArgs[1]) == 0)
                    {
                        
                        printf("success\n");
                        getcwd(currentDir, sizeof(currentDir));
                        setenv("PWD", currentDir, 1);
                        printf("Current Directory: %s\n", currentDir);
                    }
                    else{
                        printf("failure\n");
                    }
                }
                else{
                getcwd(currentDir, sizeof(currentDir));
                printf("Current Directory: %s\n", currentDir);
                }
            }

            else if(strcmp(pointerToArgs[0], "environ") == 0)
            {
                int i;
                for (i = 0; environ[i] != NULL; i++)
                    printf("%s\n",environ[i]);
                
            }

            else if (strcmp(pointerToArgs[0], "pause") == 0)
            {
                printf("THE SHELL IS PAUSED\n");
                getchar();
                
            }
        }

    
    }


}
