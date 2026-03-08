#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include "simpleshell.h"

#define SEPARATOR " \n\t"

extern char ** environ;

char *joinToken(char *strcatBuffer, int x, char **pointerToArgs)
{
    for(int i = 1; i < x; ++i)
{
        strcat(strcatBuffer, pointerToArgs[i]);
        strcat(strcatBuffer, " ");
}
    return strcatBuffer;

}   

void PrintEnvironStr(){
    int i;
        for (i = 0; environ[i] != NULL; i++)
            printf("%s\n", environ[i]);
}

void PrintCurrDir()
{
    char currentDir[1024];
    getcwd(currentDir, sizeof(currentDir));
    printf("Current Directory: %s\n", currentDir);
}

void ChangeDirTo(char*arg)
{
    char currentDir[1024];
    if(chdir(arg) == 0)
    {        
        getcwd(currentDir, sizeof(currentDir));
        setenv("PWD", currentDir, 1);
    }
    else{
        printf("The directory '%s' does not exist!\n", arg);
    }
}

void createTokens(char *strToReadFrom, char**args, int*numOfTokens){
    char *token = strtok(strToReadFrom, SEPARATOR);
    int x = 0;
    args[x] = token;

    while(token != NULL)
    {
        x = x + 1;
        token = strtok(NULL, SEPARATOR);
        args[x] = token;
        
    }

    *numOfTokens = x;
}

void changeShellEnviron(char *arg)
{
    char fullpath[1024];
    realpath(arg, fullpath); // get the absolute full path of arg and store into fullpath
    setenv("SHELL", fullpath, 1);
}

void returnCommandToDisplayHelpManual(char *command)
{
    char *path = getenv("SHELL");
    sprintf(command, "cd $(dirname '%s') && cat ../manual/readme.txt | more", path);
}

void displayTooManyArgsError()
{
    printf("ERROR : too many arguments given\n");
}

void displayPrompt()
{
    char prompt[1030];
    char currentDir[1024];
    getcwd(currentDir, sizeof(currentDir));
    sprintf(prompt, "%s ==>", currentDir);
    fputs(prompt, stdout);
}