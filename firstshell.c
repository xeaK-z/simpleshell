#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

#define SEPARATOR " \n"
#define MAX_ARGS 64

extern char ** environ;

int main(int argc, char*argv[])
{
   // printf("%s\n", argv[1]);
   // printf("%s\n", argv[2]);
    char **pointerToArgs;
    char buffer[1024];  // CHECK BACK 
    char * prompt = "==>";

    while(!feof(stdin)){
        if(argv[1]){
            char *args[MAX_ARGS];
            pointerToArgs = args;
            printf("i see you input a batch file in nice.\n");
            FILE *pFile = fopen(argv[1], "r");
            
            while(fgets(buffer, 100, pFile)){
                int x = 0;
                char *token = strtok(buffer, SEPARATOR);
                args[x] = token;
            
                while(token != NULL)
            {
                x = x + 1;
                printf("token is %s\n", token);
                token = strtok(NULL, SEPARATOR);
                args[x] = token;
                
            }

            if(strcmp(pointerToArgs[0], "environ") == 0)
            {
                int i;
                for (i = 0; environ[i] != NULL; i++)
                    printf("%s\n",environ[i]);
                
            }

            }
                    
            exit(0);
        }

        fputs(prompt, stdout);

        /*
        int i;
        for (i = 0; environ[i] != NULL; i++)
            printf("%s\n",environ[i]);
            */
    
        if(fgets(buffer, 1024, stdin))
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
              //  printf("%s\n", pointerToArgs[x]);
           // }
            if(strcmp(pointerToArgs[0], "quit") == 0)
            {
                exit(0);
            }

            else if(strcmp(pointerToArgs[0], "cd") == 0)
            {
                if (pointerToArgs[1]){
                    if(chdir(pointerToArgs[1]) == 0)
                    {
                        printf("success\n");
                    }
                    else{
                        printf("failure\n");
                    }
                }
                else{
                printf("Current Directory: %s\n", getenv("PWD"));
                }
            }

            else if(strcmp(pointerToArgs[0], "environ") == 0)
            {
                int i;
                for (i = 0; environ[i] != NULL; i++)
                    printf("%s\n",environ[i]);
                
            }
        }

    
    }

/*
    if (strcmp(argv[1], "clr") == 0)
    {
        system("clear");
    }
    printf("hello\n");
    */
}
