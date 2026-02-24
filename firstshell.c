#include <stdio.h>
#include <string.h>
#include <stdlib.h>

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
