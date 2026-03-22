#ifndef SIMPLESHELL_H
#define SIMPLE_H
#define MAX_BUFFER 1024

struct Redirection{

    int INPUT_REDIRECTION_FLAG;
    int OUTPUT_REDIRECTION_FLAG;
    int APPEND_REDIRECTION_FLAG;

    int INPUT_OPERAND_POSITION;
    int OUTPUT_OPERAND_POSITION;

    char INPUT_OPERAND[MAX_BUFFER];
    char OUTPUT_OPERAND[MAX_BUFFER];
    char APPEND_OPERAND[MAX_BUFFER];

};

typedef struct Redirection Redirection;

#endif
typedef void (*CommandFunction)(int *numOfTokens, char **pointerToArgs, Redirection redirection);

void runCommand(CommandFunction cmdFunc, Redirection redirection, char**args, int *numOfTokens, int commandIsExternal);
void changeShellEnviron(char *arg);
void PrintEnvironStr();
void PrintCurrDir();
void ChangeDirTo(char* arg);
void createTokens(char *strToReadFrom, char**args, int*numOfTokens);
char *joinToken(char *strcatBuffer, int x, char **pointerToArgs, int readingFromFile);
void returnCommandToDisplayHelpManual(char *command);
void displayTooManyArgsError();
void displayPrompt();
Redirection takeOutRedirectionFromTokensAndInitialize(char **args, int *numOfTokens);
void checkForCommandAndRun(char **pointerToArgs, int *numOfTokens, Redirection redirection);
void if_flag_on_redirect_stdout_to_file_for_write(Redirection redirection, char **pointerToArgs);
void if_flag_on_redirect_stdin_from_file(Redirection redirection, char **pointerToArgs);
void createArgsForExternalCommand(char **args, char **pointerToArgs, int *numOfTokens, Redirection redirection);

