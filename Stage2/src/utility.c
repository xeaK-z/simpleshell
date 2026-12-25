#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

#include "simpleshell.h"

#define SEPARATOR " \n\t"

extern char **environ;

typedef void (*CommandFunction)(const Command *cmd);

void build_exec_args(char **exec_args, const Command *cmd);

void join_args(char *out, char *const *args, int start, int count)
{
    for(int i = start; i < count; ++i)
{
        strcat(out, args[i]);
        strcat(out, " ");
}

}   

bool parse_redirection(Command *cmd){
    Redirection *r = &cmd->redirection;
         
    *r = (Redirection){0};
    
    int token_count = cmd->arg_count;
    for(int i = 0; i < token_count; ++i){
    if (cmd->args[i] == NULL) continue;
    if(strcmp(cmd->args[i], "<") == 0){
        if (cmd->args[i+1] == NULL ){
            return false;
        }
        r->has_input = true;
        strcpy(r->input_file, cmd->args[i+1]);
        cmd->args[i] = NULL;
        cmd->args[i+1] = NULL;
        cmd->arg_count -= 2;
        
    }
    else if (strcmp(cmd->args[i], ">") == 0){
        if (cmd->args[i+1] == NULL ){
            return false;
        }
        r->has_output = true;
        strcpy(r->output_file, cmd->args[i+1]);
        cmd->args[i] = NULL;
        cmd->args[i+1] = NULL;
        cmd->arg_count -= 2;
    }
    
    else if (strcmp(cmd->args[i], ">>") == 0){
        if (cmd->args[i+1] == NULL ){
            return false;
        }
        r->has_append = true;
        strcpy(r->append_file, cmd->args[i+1]);
        cmd->args[i] = NULL;
        cmd->args[i+1] = NULL;
        cmd->arg_count -= 2;

    }

    }

    return true;
}

void print_environ(void){
    int i;
        for (i = 0; environ[i] != NULL; i++)
            printf("%s\n", environ[i]);
}

void print_cwd(void)
{
    char cwd[1024];
    getcwd(cwd, sizeof(cwd));
    printf("Current Directory: %s\n", cwd);
}

void change_dir(const char*path)
{
    char cwd[1024];
    if(chdir(path) == 0)
    {        
        getcwd(cwd, sizeof(cwd));
        setenv("PWD", cwd, 1);
    }
    else{
        printf("The directory '%s' does not exist!\n", path);
    }
}

void tokenize(char *line, char**args, int*arg_count){
    char *token = strtok(line, SEPARATOR);
    int count = 0;
    args[count] = token;

    while(token != NULL)
    {
        count = count + 1;
        token = strtok(NULL, SEPARATOR);
        args[count] = token;
        
    }

    *arg_count = count;
}

void set_shell_env(const char *program_path)
{
    char full_path[1024];
    realpath(program_path, full_path); // get the absolute full path of program_path and store into full_path
    setenv("SHELL", full_path, 1);
}

void build_help_command(char *command)
{
    char *path = getenv("SHELL");
    sprintf(command, "cd $(dirname '%s') && cat ../manual/readme.txt | more", path);
}

void print_too_many_args(void)
{
    printf("ERROR : too many arguments given\n");
}

void display_prompt(void)
{
    char prompt[1030];
    char cwd[1024];
    getcwd(cwd, sizeof(cwd));
    sprintf(prompt, "%s ==>", cwd);
    fputs(prompt, stdout);
}

void apply_output_redirect(const Redirection *r){
    if (r->has_output)
    {
        freopen(r->output_file, "w", stdout);
    }
}

void apply_input_redirect(const Redirection *r){
    if (r->has_input){
        if (access(r->input_file, F_OK) == 0){ // check if file exists.
        freopen(r->input_file, "r", stdin);
        }
        else{
            printf("ERROR : File %s does not exist\n", r->input_file);
            exit(1);
        }
    }
}

void apply_append_redirect(const Redirection *r){
    if (r->has_append){
        freopen(r->append_file, "a", stdout);
    }
}

void builtin_help(const Command *cmd){
    if(!cmd->args[1]){
    char command[MAX_BUFFER];
    build_help_command(command);                
    system(command);
    }
    
    else{ print_too_many_args(); }
}

void run_command(CommandFunction fn, const Command *cmd, bool is_external){  // Base template of running a command. This uses the strategy design pattern.
    const Redirection *r = &cmd->redirection;
    bool has_redirection = r->has_input || r->has_output || r->has_append;
    if(has_redirection || is_external){
        pid_t pid = fork();

        if (pid == 0){ // child process    
        setenv("parent", getenv("SHELL"), 1);  
        apply_input_redirect(r);
        apply_output_redirect(r);
        apply_append_redirect(r);
        fn(cmd);
        exit(0);
                        
        }

        else if (pid > 1){ // parent process
            int last_token = cmd->arg_count - 1;
            if (strcmp(cmd->args[last_token], "&") != 0)
            {
                waitpid(pid ,NULL, 0);
            }      
            else{  // If there is a &, wait for 1 second to get a prompt
                sleep(1); 
            }

        }
    }
    else{
        fn(cmd);
    }
}

void builtin_echo(const Command *cmd){
    char out[MAX_BUFFER] = "";

    if (cmd->redirection.has_input){
        char line[MAX_BUFFER];
        char *file_args[MAX_ARGS] = {NULL};
        int file_arg_count = 0;
        while(!feof(stdin)){
            if(fgets(line, MAX_BUFFER, stdin)){
                tokenize(line, file_args, &file_arg_count);
            }
        }
        join_args(out, file_args, 0, file_arg_count);   // file: every word
    }
    else{
        join_args(out, cmd->args, 1, cmd->arg_count);    // skip the word "echo"
    }
    printf("%s\n", out);
}

void builtin_dir(const Command *cmd){
    if (cmd->args[2]){
        print_too_many_args();
    }
    else if (cmd->args[1])
    {
        char cmd_line[MAX_BUFFER];
        sprintf(cmd_line, "ls -al %s", cmd->args[1]);  // Here create the bash command to be used for listing files of a directory
        system(cmd_line);
    }
    else{
        system("ls -al");
    }
}

void builtin_cd(const Command *cmd){
    if (cmd->args[2]){
        print_too_many_args();
    }      
    
    else if (cmd->args[1]){
        change_dir(cmd->args[1]);
    }
    
    else{
        print_cwd();
    }
}

void builtin_environ(const Command *cmd){
    if(!cmd->args[1]){ print_environ(); }
    else{ print_too_many_args(); } 
}

void builtin_pause(const Command *cmd){
    if(!cmd->args[1]) {
    getpass("Press enter to continue...");
        }
    else{ print_too_many_args(); }
}

void builtin_clr(const Command *cmd){
     if (!cmd->args[1])
     { system("clear"); }
     else{ print_too_many_args(); }  
}

void builtin_quit(const Command *cmd){
    if(!cmd->args[1]){ exit(0); }
    else{ print_too_many_args(); }
}


void run_external(const Command *cmd){
    char *exec_args[MAX_ARGS] = {NULL};
    build_exec_args(exec_args, cmd);
    
    execvp(cmd->args[0], exec_args);
    printf("%s is an invalid command. \n", cmd->args[0]);
}

void dispatch_command(const Command *cmd)
{   
    const bool is_internal = false;  // these two go away once dispatch becomes a lookup table
    const bool is_external = true;
    if(strcmp(cmd->args[0], "quit") == 0)
            {
                run_command(builtin_quit, cmd, is_internal);
            }

            else if (strcmp(cmd->args[0], "help") == 0)
            {  
                run_command(builtin_help, cmd, is_internal);
            }

            else if (strcmp(cmd->args[0], "clr") == 0)
                {   
                 run_command(builtin_clr, cmd, is_internal);
                }
    
            else if(strcmp(cmd->args[0], "echo") == 0 ){
                run_command(builtin_echo, cmd, is_internal);
            }

            else if (strcmp(cmd->args[0], "dir") == 0)
            {   
                run_command(builtin_dir, cmd, is_internal);
            }

            else if(strcmp(cmd->args[0], "cd") == 0)
            {
                run_command(builtin_cd, cmd, is_internal);
            }

            else if(strcmp(cmd->args[0], "environ") == 0)
            {
                run_command(builtin_environ, cmd, is_internal);
            }

            else if (strcmp(cmd->args[0], "pause") == 0)
            {
                run_command(builtin_pause, cmd, is_internal);
                
            }
            else{ // Command is external
                run_command(run_external, cmd, is_external);
            }
}

void build_exec_args(char **exec_args, const Command *cmd){
    exec_args[0] = cmd->args[0];
    int j = 1;
    for(int i = 1; i < cmd->arg_count; i++)
    {
        int is_plain_arg = strcmp(cmd->args[i], "<") != 0 && strcmp(cmd->args[i], ">") != 0 && strcmp(cmd->args[i], "&") != 0;

        if(is_plain_arg){
            exec_args[j] = cmd->args[i];
            j = j + 1;
        }
    }
    exec_args[j + 1] = NULL;
    
}

