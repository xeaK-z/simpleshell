#ifndef SIMPLESHELL_H
#define SIMPLE_H

struct Redirection{

    int INPUT_REDIRECTION_FLAG;
    int OUTPUT_REDIRECTION_FLAG;
    int INPUT_OPERAND_POSITION;
    int OUTPUT_OPERAND_POSITION;

};

typedef struct Redirection Redirection;

#endif

void changeShellEnviron(char *arg);
void PrintEnvironStr();
void PrintCurrDir();
void ChangeDirTo(char* arg);
void createTokens(char *strToReadFrom, char**args, int*numOfTokens);
char *joinToken(char *strcatBuffer, int x, char **pointerToArgs, int readingFromFile);
void returnCommandToDisplayHelpManual(char *command);
void displayTooManyArgsError();
void displayPrompt();
Redirection initializeRedirection(char **args, int *numOfTokens);
void executeInternalCommand(char **pointerToArgs, int *numOfTokens, Redirection redirection);
void IfFlagOnChangeSTDOutToFile(Redirection redirection, char **pointerToArgs);
void IfFlagOnChangeSTDInToFile(Redirection redirection, char **pointerToArgs);
void createArgsForExternalCommand(char **args, char **pointerToArgs, int *numOfTokens, Redirection redirection);

