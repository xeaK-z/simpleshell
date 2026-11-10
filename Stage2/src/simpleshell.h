#ifndef SIMPLESHELL_H
#define SIMPLESHELL_H

#include <stdbool.h>

#define MAX_BUFFER 1024
#define MAX_ARGS   64

typedef struct Redirection {
    bool has_input;
    bool has_output;
    bool has_append;
    char input_file[MAX_BUFFER];
    char output_file[MAX_BUFFER];
    char append_file[MAX_BUFFER];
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
