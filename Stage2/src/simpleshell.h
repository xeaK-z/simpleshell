#ifndef SIMPLESHELL_H
#define SIMPLESHELL_H

#define MAX_BUFFER 1024
#define MAX_ARGS   64

typedef struct Redirection {
    int  has_input;
    int  has_output;
    int  has_append;
    char input_file[MAX_BUFFER];
    char output_file[MAX_BUFFER];
    char append_file[MAX_BUFFER];
} Redirection;

void        set_shell_env(char *program_path);
void        display_prompt(void);
void        tokenize(char *line, char **args, int *arg_count);
Redirection parse_redirection(char **args, int *arg_count, int *error);
void        dispatch_command(char **args, int *arg_count, Redirection redirection);

#endif /* SIMPLESHELL_H */
