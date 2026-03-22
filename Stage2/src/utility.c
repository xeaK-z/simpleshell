#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include "simpleshell.h"
#include <sys/wait.h>

#define SEPARATOR " \n\t"
#define MAX_BUFFER 1024
#define MAX_ARGS 64

extern char ** environ;

char *joinToken(char *strcatBuffer, int x, char **pointerToArgs, int readingFromFile)
{
    int i;
    if(readingFromFile == 1)
    {
        i = 0;
    }
    else{
        i = 1;
    }
    for(; i < x; ++i)
{
        strcat(strcatBuffer, pointerToArgs[i]);
        strcat(strcatBuffer, " ");
}
    return strcatBuffer;

}   

Redirection initializeRedirection(char **args, int *numOfTokens){
    Redirection redirection;
         
    redirection.INPUT_REDIRECTION_FLAG = 0;
    redirection.OUTPUT_REDIRECTION_FLAG = 0;
    
    for(int z = 0; z < *numOfTokens; ++z){
    if(strcmp(args[z], "<") == 0){
        redirection.INPUT_REDIRECTION_FLAG = 1;
        redirection.INPUT_OPERAND_POSITION = z+1;
    }
    else if (strcmp(args[z], ">") == 0){
        redirection.OUTPUT_REDIRECTION_FLAG = 1;
        redirection.OUTPUT_OPERAND_POSITION = z+1;
    }
    }

    return redirection;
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

void IfFlagOnChangeSTDOutToFile(Redirection redirection, char **pointerToArgs){
    if (redirection.OUTPUT_REDIRECTION_FLAG == 1)
    {
        freopen(pointerToArgs[redirection.OUTPUT_OPERAND_POSITION], "w", stdout);
    }
}

void IfFlagOnChangeSTDInToFile(Redirection redirection, char **pointerToArgs){
    if (redirection.INPUT_REDIRECTION_FLAG == 1){
        freopen(pointerToArgs[redirection.INPUT_OPERAND_POSITION], "r", stdin);
    }
}

void executeInternalCommand(char **pointerToArgs, int *numOfTokens, Redirection redirection)
{   
    
    if(strcmp(pointerToArgs[0], "quit") == 0)
            {
                if(!pointerToArgs[1]){ exit(0); }
                else{ displayTooManyArgsError(); }
            }

            else if (strcmp(pointerToArgs[0], "help") == 0)
            {  
                if(redirection.INPUT_REDIRECTION_FLAG == 1 || redirection.OUTPUT_REDIRECTION_FLAG == 1){

                    pid_t pid = fork();

                    if (pid == 0){ // child process              
                    IfFlagOnChangeSTDOutToFile(redirection, pointerToArgs);
                    char command[MAX_BUFFER];
                    returnCommandToDisplayHelpManual(command);                
                    system(command);
                    exit(0);
                                   
                   }
                

                    else if (pid > 1){ // parent process
                        waitpid(pid ,NULL, 0);
            
                    }
                }

                else if(!pointerToArgs[1]){
                char command[MAX_BUFFER];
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
                int readingFromFile = 0 ;

                if (redirection.INPUT_REDIRECTION_FLAG == 1 || redirection.OUTPUT_REDIRECTION_FLAG == 1){
                    // New solution
                    
                    pid_t pid = fork();

                    if (pid == 0){ // child process
                        char buffer[MAX_BUFFER];
                        char *tokens[MAX_ARGS] = {NULL}; 
                        int x = 0;
                        int *numOfT = &x;

                        if (redirection.INPUT_REDIRECTION_FLAG == 1){
                            freopen(pointerToArgs[redirection.INPUT_OPERAND_POSITION], "r", stdin);
                            readingFromFile = 1;

                            while(!feof(stdin)){
                            if(fgets(buffer, MAX_BUFFER, stdin)){
                                createTokens(buffer, tokens, numOfT);
                            }

                        }
                        }
                        IfFlagOnChangeSTDOutToFile(redirection, pointerToArgs);
                        
                        char strCatBuffer2[MAX_BUFFER] = "";
                        if (redirection.INPUT_REDIRECTION_FLAG == 1)
                        {
                            
                            joinToken(strCatBuffer2, *numOfT, tokens, readingFromFile);
                            
                        }
                        else{
                            joinToken(strCatBuffer2, *numOfTokens, pointerToArgs, readingFromFile);
                        }
                        
                        printf("%s\n", strCatBuffer2);
                        exit(0);
                        

                    }

                    else if (pid > 1){ // parent process
                        if (strcmp(pointerToArgs[*numOfTokens - 1], "&") != 0)
                    {
                        waitpid(pid ,NULL, 0);
                    }    
                    }
                }
                else{
                if(pointerToArgs[1])
                {
                    readingFromFile = 0;
                    char strcatBuffer[MAX_BUFFER] = "";
                    joinToken(strcatBuffer, *numOfTokens, pointerToArgs, readingFromFile); // Joint tokens are stored in strcatBuffer
                    
                    printf("%s\n", strcatBuffer);
                }
                }
            }

            else if (strcmp(pointerToArgs[0], "dir") == 0)
            {   
                if (pointerToArgs[2]){
                    displayTooManyArgsError();
                }
                else if (pointerToArgs[1])
                {
                    char cmd[MAX_BUFFER];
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
            else{ // Command is external
                   
                pid_t pid = fork();

                if (pid == 0){ // child process
                    IfFlagOnChangeSTDInToFile(redirection, pointerToArgs);                 
                    IfFlagOnChangeSTDOutToFile(redirection, pointerToArgs);
                    char *args[MAX_ARGS] = {NULL};
                    createArgsForExternalCommand(args, pointerToArgs, numOfTokens, redirection);
                  
                    execvp(pointerToArgs[0], args);
                    printf("%s is an invalid command. \n", pointerToArgs[0]);
                    exit(1);
                                  
                }

                else if (pid > 1){ // parent process
                    int lastToken = *numOfTokens - 1;
                    if (strcmp(pointerToArgs[lastToken], "&") != 0)
                {
                    waitpid(pid ,NULL, 0);
                }      
                else{
                    sleep(1);
                }


                }
                
                
            }
}

void createArgsForExternalCommand(char **args, char **pointerToArgs, int *numOfTokens, Redirection redirection){
    args[0] = pointerToArgs[0];
    int y = 1;
    for(int x = 1; x < *numOfTokens; x++)
    {
        int currentElementIsNotAnOperatorOrOperand = strcmp(pointerToArgs[x], "<") != 0 && strcmp(pointerToArgs[x], ">") != 0 && strcmp(pointerToArgs[x], "&") != 0 && x != redirection.INPUT_OPERAND_POSITION && x != redirection.OUTPUT_OPERAND_POSITION;

        if(currentElementIsNotAnOperatorOrOperand){
            args[y] = pointerToArgs[x];
            y = y + 1;
        }
    }
    args[y + 1] = NULL;
    
}

