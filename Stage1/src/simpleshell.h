void changeShellEnviron(char *arg);
void PrintEnvironStr();
void PrintCurrDir();
void ChangeDirTo(char* arg);
void createTokens(char *strToReadFrom, char**args, int*numOfTokens);
char *joinToken(char *strcatBuffer, int x, char **pointerToArgs);
void returnCommandToDisplayHelpManual(char *command);
void displayTooManyArgsError();
void displayPrompt();