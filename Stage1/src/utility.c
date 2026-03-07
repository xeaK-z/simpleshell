#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include "simpleshell.h"


extern char ** environ;

void PrintEnvironStr(){
    int i;
        for (i = 0; environ[i] != NULL; i++)
            printf("%s\n", environ[i]);
}

void ChangeDirTo(char*arg)
{
    char currentDir[1024];
    if(chdir(arg) == 0)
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
