#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define SEPARATOR " \n"

int main(int argc, char*argv[])
{
   // printf("%s\n", argv[1]);
   // printf("%s\n", argv[2]); 
    char buffer[1024];  // CHECK BACK 
    char * prompt = "==>";

    while(!feof(stdin)){
        fputs(prompt, stdout);

        if(fgets(buffer, 1024, stdin))
        {
            char *test = strdup(buffer);
            printf("you type in %s\n", test);
            char *token = strtok(buffer, SEPARATOR);
            
        
            printf("token is %s\n", token);
            if(strcmp(token, "quit") == 0)
            {
                exit(0);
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
