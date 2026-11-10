#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

#include "simpleshell.h"

#define SEPARATOR " \n\t"

extern char **environ;

typedef void (*CommandFunction)(int *arg_count, char **args, Redirection redirection);

void build_exec_args(char **exec_args, char **args, int *arg_count, Redirection redirection);

char *join_args(char *out, int count, char **args, int reading_from_file)
{
    int i;
    if(reading_from_file == 1)
    {
        i = 0;
    }
    else{
        i = 1;
    }
    for(; i < count; ++i)
{
        strcat(out, args[i]);
        strcat(out, " ");
}
    return out;

}   

Redirection parse_redirection(char **args, int *arg_count, int *error){
    Redirection redirection;
         
    redirection.has_input = 0;
    redirection.has_output = 0;
    redirection.has_append = 0;
    
    int token_count = *arg_count;
    for(int i = 0; i < token_count; ++i){
    if (args[i] == NULL) continue; 
    if(strcmp(args[i], "<") == 0){
        if (args[i+1] == NULL ){
            *error = 1;
            break;
        }
        redirection.has_input = 1;
        strcpy(redirection.input_file, args[i+1]);
        args[i] = NULL;
        args[i+1] = NULL;
        *arg_count -= 2;
        
    }
    else if (strcmp(args[i], ">") == 0){
        if (args[i+1] == NULL ){
            *error = 1;
            break;
        }
        redirection.has_output = 1;
        strcpy(redirection.output_file, args[i+1]);
        args[i] = NULL;
        args[i+1] = NULL;
        *arg_count -= 2;
    }
    
    else if (strcmp(args[i], ">>") == 0){
        if (args[i+1] == NULL ){
            *error = 1;
            break;
        }
        redirection.has_append = 1;
        strcpy(redirection.append_file, args[i+1]);
        args[i] = NULL;
        args[i+1] = NULL;
        *arg_count -= 2;

    }

    }

    return redirection;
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

void change_dir(char*path)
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

void set_shell_env(char *program_path)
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

void apply_output_redirect(Redirection redirection, char **args){
    if (redirection.has_output == 1)
    {
        freopen(redirection.output_file, "w", stdout);
    }
}

void apply_input_redirect(Redirection redirection, char **args){
    if (redirection.has_input == 1){
        if (access(redirection.input_file, F_OK) == 0){ // check if file exists.
        freopen(redirection.input_file, "r", stdin);
        }
        else{
            printf("ERROR : File %s does not exist\n", redirection.input_file);
            exit(1);
        }
    }
}

void apply_append_redirect(Redirection redirection){
    if (redirection.has_append == 1){
        freopen(redirection.append_file, "a", stdout);
    }
}

void builtin_help(int *arg_count, char **args, Redirection redirection){
    if(!args[1]){
    char command[MAX_BUFFER];
    build_help_command(command);                
    system(command);
    }
    
    else{ print_too_many_args(); }
}

void run_command(CommandFunction fn, Redirection redirection, char **args, int *arg_count, int is_external){  // Base template of running a command. This uses the strategy design pattern.
    int has_redirection = redirection.has_input == 1 || redirection.has_output == 1 || redirection.has_append;
    if(has_redirection || is_external){
        pid_t pid = fork();

        if (pid == 0){ // child process    
        setenv("parent", getenv("SHELL"), 1);  
        apply_input_redirect(redirection, args);      
        apply_output_redirect(redirection, args);
        apply_append_redirect(redirection);
        fn(arg_count, args, redirection);
        exit(0);
                        
        }

        else if (pid > 1){ // parent process
            int last_token = *arg_count - 1;
            if (strcmp(args[last_token], "&") != 0)
            {
                waitpid(pid ,NULL, 0);
            }      
            else{  // If there is a &, wait for 1 second to get a prompt
                sleep(1); 
            }

        }
    }
    else{
        fn(arg_count, args, redirection);
    }
}

void builtin_echo(int *arg_count, char **args, Redirection redirection){
    int reading_from_file = 0;
    char line[MAX_BUFFER];
    char *file_args[MAX_ARGS] = {NULL}; 
    int file_count = 0;
    int *file_arg_count = &file_count;

    if (redirection.has_input == 1){
        reading_from_file = 1;

        while(!feof(stdin)){
        if(fgets(line, MAX_BUFFER, stdin)){
            tokenize(line, file_args, file_arg_count);
        }

    }
    }
        
    char out[MAX_BUFFER] = "";
    if (redirection.has_input == 1)
    {
        
        join_args(out, *file_arg_count, file_args, reading_from_file);
        
    }
    else{
        join_args(out, *arg_count, args, reading_from_file);
    }
    
    printf("%s\n", out);
}

void builtin_dir(int *arg_count, char **args, Redirection redirection){
    if (args[2]){
        print_too_many_args();
    }
    else if (args[1])
    {
        char cmd[MAX_BUFFER];
        sprintf(cmd, "ls -al %s", args[1]);  // Here create the bash command to be used for listing files of a directory
        system(cmd);
    }
    else{
        system("ls -al");
    }
}

void builtin_cd(int *arg_count, char **args, Redirection redirection){
    if (args[2]){
        print_too_many_args();
    }      
    
    else if (args[1]){
        change_dir(args[1]);
    }
    
    else{
        print_cwd();
    }
}

void builtin_environ(int *arg_count, char **args, Redirection redirection){
    if(!args[1]){ print_environ(); }
    else{ print_too_many_args(); } 
}

void builtin_pause(int *arg_count, char **args, Redirection redirection){
    if(!args[1]) {
    getpass("Press enter to continue...");
        }
    else{ print_too_many_args(); }
}

void builtin_clr(int *arg_count, char **args, Redirection redirection){
     if (!args[1])
     { system("clear"); }
     else{ print_too_many_args(); }  
}

void builtin_quit(int *arg_count, char **args, Redirection redirection){
    if(!args[1]){ exit(0); }
    else{ print_too_many_args(); }
}


void run_external(int *arg_count, char **args, Redirection redirection){
    char *exec_args[MAX_ARGS] = {NULL};
    build_exec_args(exec_args, args, arg_count, redirection);
    
    execvp(args[0], exec_args);
    printf("%s is an invalid command. \n", args[0]);
}

void dispatch_command(char **args, int *arg_count, Redirection redirection)
{   
    int is_internal = 0;
    int is_external = 1;
    if(strcmp(args[0], "quit") == 0)
            {
                run_command(builtin_quit, redirection, args, arg_count, is_internal);
            }

            else if (strcmp(args[0], "help") == 0)
            {  
                run_command(builtin_help, redirection, args, arg_count, is_internal);          
            }

            else if (strcmp(args[0], "clr") == 0)
                {   
                 run_command(builtin_clr, redirection, args, arg_count, is_internal);                 
                }
    
            else if(strcmp(args[0], "echo") == 0 ){
                run_command(builtin_echo, redirection, args, arg_count, is_internal);
            }

            else if (strcmp(args[0], "dir") == 0)
            {   
                run_command(builtin_dir, redirection, args, arg_count, is_internal);        
            }

            else if(strcmp(args[0], "cd") == 0)
            {
                run_command(builtin_cd, redirection, args, arg_count, is_internal);
            }

            else if(strcmp(args[0], "environ") == 0)
            {
                run_command(builtin_environ, redirection, args, arg_count, is_internal);                       
            }

            else if (strcmp(args[0], "pause") == 0)
            {
                run_command(builtin_pause, redirection, args, arg_count, is_internal);
                
            }
            else{ // Command is external
                run_command(run_external, redirection, args, arg_count, is_external);        
            }
}

void build_exec_args(char **exec_args, char **args, int *arg_count, Redirection redirection){
    exec_args[0] = args[0];
    int j = 1;
    for(int i = 1; i < *arg_count; i++)
    {
        int is_plain_arg = strcmp(args[i], "<") != 0 && strcmp(args[i], ">") != 0 && strcmp(args[i], "&") != 0;

        if(is_plain_arg){
            exec_args[j] = args[i];
            j = j + 1;
        }
    }
    exec_args[j + 1] = NULL;
    
}

