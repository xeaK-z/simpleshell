#ifndef SIMPLESHELL_H
#define SIMPLE_H
#define MAX_BUFFER 1024

struct Redirection{

    int has_input;
    int has_output;
    int has_append;

    char input_file[MAX_BUFFER];
    char output_file[MAX_BUFFER];
    char append_file[MAX_BUFFER];

};

typedef struct Redirection Redirection;

#endif
typedef void (*CommandFunction)(int *arg_count, char **args, Redirection redirection);

void run_command(CommandFunction fn, Redirection redirection, char**args, int *arg_count, int is_external);
void set_shell_env(char *program_path);
void print_environ();
void print_cwd();
void change_dir(char* path);
void tokenize(char *line, char**args, int*arg_count);
char *join_args(char *out, int count, char **args, int reading_from_file);
void build_help_command(char *command);
void print_too_many_args();
void display_prompt();
Redirection parse_redirection(char **args, int *arg_count, int *error);
void dispatch_command(char **args, int *arg_count, Redirection redirection);
void apply_output_redirect(Redirection redirection, char **args);
void apply_input_redirect(Redirection redirection, char **args);
void build_exec_args(char **exec_args, char **args, int *arg_count, Redirection redirection);

