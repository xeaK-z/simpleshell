#ifndef SIMPLESHELL_H
#define SIMPLESHELL_H

#include <stdbool.h>

#define MAX_BUFFER 1024
#define MAX_ARGS   64

/* Redirect targets. Each is NULL when that redirect is absent; otherwise it
   points into the input line, so a Command must not outlive that line. */
typedef struct Redirection {
    const char *input_file;    /* < file  */
    const char *output_file;   /* > file  */
    const char *append_file;   /* >> file */
} Redirection;

typedef struct Command {
    char       *args[MAX_ARGS];   /* the words of the line, NULL-terminated */
    int         arg_count;
    Redirection redirection;
} Command;

void set_shell_env(const char *program_path);
void display_prompt(void);
void tokenize(char *line, char **args, int *arg_count);
bool parse_redirection(Command *cmd);
void dispatch_command(const Command *cmd);

#endif /* SIMPLESHELL_H */
