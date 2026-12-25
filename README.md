# simpleshell

simpleshell is a small command-line shell written in C, built as an individual project for the CSC1021 Operating Systems module. It reads a line, splits it into words, and either runs a built-in command or starts another program. It supports input and output redirection, background execution and running commands from a file.

The main loop is in `src/simpleshell.c`, the parsing and command code is in `src/utility.c`, and the shared types are in `src/simpleshell.h`. The text shown by `help` is `manual/readme.txt`.

## Running it

You need `gcc` and `make`. The code uses POSIX calls such as `fork` and `waitpid`, so it needs a system that provides them:

- **Linux or WSL:** tested on Ubuntu under WSL. `sudo apt install build-essential` installs both tools.
- **Windows:** install [MSYS2](https://www.msys2.org/) and use the **MSYS2 MSYS** terminal, then run `pacman -S gcc make`. The MinGW and UCRT terminals will not work, because they target the native Windows API, which has no `fork`.
- **macOS:** it provides the same POSIX calls, but I have not tested it there.

From the repository root:

```sh
make                          # builds bin/simpleshell
./bin/simpleshell             # interactive mode
./bin/simpleshell script.txt  # batch mode: run the commands in script.txt
make clean                    # removes the binary
```

Type `quit` to leave the shell (there is no `exit` command). End batch files with `quit` too; [Limitations](#limitations) explains why. Start the shell by its path, as above, because `help` uses that path to find the manual.

## What it does

| Command | Behaviour |
| --- | --- |
| `cd [dir]` | Changes directory, or prints the current one if no directory is given |
| `dir [dir]` | Lists a directory in long format, including hidden files |
| `echo [words]` | Prints its arguments |
| `environ` | Prints every environment variable |
| `clr` | Clears the screen |
| `pause` | Waits until Enter is pressed |
| `help` | Shows the manual through `more` |
| `quit` | Leaves the shell |
| anything else | Runs as an external program, e.g. `ls -l` or `sort names.txt` |

| Syntax | Behaviour |
| --- | --- |
| `cmd < file` | Reads standard input from `file` |
| `cmd > file` | Writes standard output to `file`, replacing its contents |
| `cmd >> file` | Appends standard output to `file` |
| `program &` | Runs an external program in the background |

Operators and `&` must be separate words, so `> file` works and `>file` does not. Redirections go at the end of the line, and `<` can be combined with `>` or `>>`.

An example session:

```
/home/user ==>cd sub
/home/user/sub ==>echo first > notes.txt
/home/user/sub ==>echo second >> notes.txt
/home/user/sub ==>sort -r < notes.txt > sorted.txt
/home/user/sub ==>cat sorted.txt
second 
first 
/home/user/sub ==>sleep 5 &
/home/user/sub ==>cd ..
/home/user ==>quit
```

## The operating system concepts behind it

### A shell is an ordinary program

A shell has no special privileges. It is a user-space process running a loop: read a line, parse it, execute it, repeat. The `while` loop in `main` does this with three calls, `tokenize`, `parse_redirection` and `dispatch_command`.

Parsing needs nothing from the kernel. `tokenize` uses `strtok` to overwrite the spaces, tabs and newlines in the input buffer with string terminators, and stores a pointer to each word in `cmd.args`. The list ends with `NULL`, which is also the format `exec` expects for a program's arguments.

Creating a process, opening a file or changing directory is different. Those affect resources that the kernel manages and protects, so a user-space program cannot do them directly. It has to make a system call, which switches the CPU into kernel mode, lets the kernel check and carry out the request, and then returns to user mode. Most of the shell's work is deciding which system calls to make, in which process, and in what order.

Batch mode shows how little the loop cares about where its input comes from. `main` has a `FILE *input` that is either `stdin` or the file named on the command line, and `fgets` reads from it the same way in both cases. The only difference is that the prompt is printed only when `input == stdin`. The loop ends at end of file, which is why Ctrl-D also leaves the interactive shell.

### Creating processes with fork

External commands, and any command with a redirection, go through `fork` in `run_command`:

```c
pid_t pid = fork();

if (pid == 0){ // child process
    setenv("parent", getenv("SHELL"), 1);
    apply_input_redirect(r);
    apply_output_redirect(r);
    apply_append_redirect(r);
    fn(cmd);
    exit(0);
}
```

`fork` is called once and returns twice. The child gets 0 and the parent gets the child's process ID, and that return value is how the same code takes two different paths.

The child starts with a copy of the parent's memory. That is why it can use `cmd` straight away: the parsed words are already in its own address space, at the same addresses, and nothing has to be sent to it. Copying all that memory just before replacing it sounds wasteful, but systems such as Linux use copy-on-write, where both processes share physical pages until one of them writes to a page.

What matters most to a shell is that the copy is separate. Between `fork` and `exec`, the child can change its environment and its open files to suit the command, and none of that reaches the shell.

### Replacing the process image with exec

`fork` only gives me a second copy of the shell. To run a different program, the child calls `run_external`:

```c
execvp(cmd->args[0], exec_args);
printf("%s is an invalid command. \n", cmd->args[0]);
```

`execvp` does not create a process. It replaces the code, data, heap and stack of the current one with the new program, while the process ID stays the same. If the shell called it without forking first, the shell itself would be gone.

This also explains why there is no `if` around the `printf`. A successful `execvp` never returns, because the code it would return to no longer exists. Reaching the next line means it failed. The child then returns to `run_command` and hits `exit(0)`. That `exit` is important: without it, the child would carry on into the main loop as a second shell reading the same input.

The `p` in `execvp` means it searches the directories in `PATH`, so `ls` works without typing its full path. If the name contains a slash, it is used as a path directly. The `v` means the arguments are passed as an array, which `build_exec_args` creates, leaving out `&` because it is an instruction to the shell and not an argument for the program.

Keeping `fork` and `exec` as two separate calls is what makes redirection simple. The child has a moment when it is still running my code but is already a separate process, and that is the right place to set things up for the new program.

### Waiting, foreground and background

After `fork`, the parent and child run concurrently and the scheduler decides who goes first. For a foreground command, the parent has to stop until the child is done, or the next prompt could appear in the middle of the command's output:

```c
if (strcmp(cmd->args[last_token], "&") != 0)
{
    waitpid(pid ,NULL, 0);
}
else{  // If there is a &, wait for 1 second to get a prompt
    sleep(1);
}
```

`waitpid` puts the shell to sleep in the kernel until that particular child finishes, so it uses no CPU time while waiting. It does a second job as well. When a process exits, the kernel keeps a small record of it, including its exit status, until the parent collects it. A process in that state is a zombie. `waitpid` collects the record and lets the kernel remove it. My shell passes `NULL` for the status, so it cleans up the child but does not look at whether the command succeeded.

Background execution is therefore not a different way of running a program. The `fork` and `exec` are identical, and the only difference is that the parent does not wait for the child. The `sleep(1)` gives a short command time to print before the next prompt. It is a fixed delay and not real synchronisation: a command that takes longer than a second can still print over the prompt.

### Why cd has to be built in

Every process has its own current working directory, stored by the kernel, and `chdir` changes it only for the process that calls it. If `cd` were an external program, the child would change its own directory and exit, and the shell would not have moved. So `builtin_cd` calls `change_dir`, which calls `chdir` inside the shell process.

The same shell can show what would happen otherwise. A built-in with a redirection is run in a child, so this has no effect on the shell:

```
/home/user ==>cd sub > out.txt
/home/user ==>cd
Current Directory: /home/user
```

`quit` is built in for the same reason, since it has to call `exit` in the shell's own process. `quit > out.txt` only ends the child.

Not every built-in has to be one. `dir`, `clr` and the pager for `help` use the C library's `system`, which starts `/bin/sh` to run `ls -al`, `clear`, or `cat` and `more`. `system` creates a child, runs the command and waits for it, so it is the same pattern as `run_command` with the details hidden.

### Environment variables and inheritance

The environment is a list of `NAME=value` strings held in each process's own memory. `builtin_environ` prints it by walking the global `environ` array until it reaches `NULL`. A child gets a copy at `fork`, and `execvp` passes the calling process's current environment on to the new program. Inheritance goes one way only: a child cannot change its parent's variables.

The shell uses this in three places:

- At startup, `set_shell_env` turns `argv[0]` into an absolute path with `realpath` and stores it in `SHELL`. The path has to be absolute because a relative one would stop being correct after the first `cd`, and `help` uses it to find the manual.
- After a successful `chdir`, `change_dir` updates `PWD`. The kernel does not do this. The real working directory is kernel state, while `PWD` is only a string that programs may choose to read, so the shell has to keep the two in step. The prompt uses `getcwd`, which gives the real value.
- In the child, after `fork`, `parent` is set to the shell's path. The program being run can see it, but the shell never has it. Running the built-in `environ` does not list `parent`, while running the external program `env` does.

### File descriptors and redirection

A process refers to its open files by small integers called file descriptors. By convention 0 is standard input, 1 is standard output and 2 is standard error. A program such as `sort` reads from 0 and writes to 1 without knowing whether they are a terminal or a file. Redirection works by changing what those numbers refer to before the program starts:

```c
if (r->output_file)
{
    freopen(r->output_file, "w", stdout);
}
```

`freopen` closes the file behind `stdout` and opens the new one in its place, still as descriptor 1. It is the C library's version of calling `open` and then `dup2`. The difference between `>` and `>>` is just the mode. `"w"` empties an existing file and `"a"` sends every write to the end of it. Both create the file if it is missing.

This works for external programs because open descriptors survive `exec`. The program's memory is replaced, including the `stdout` object itself, but the descriptor table belongs to the process and is kept by the kernel. The new program starts with descriptor 1 already pointing at the file. It also never sees the `>` or the file name, because `parse_redirection` removes them from the argument list.

It is also why built-ins are forked when they are redirected. If `echo hi > file` called `freopen` in the shell itself, the shell's own output, including the prompt, would go to the file from then on. Doing it in a child means the change disappears when the child exits, and there is nothing to undo.

### Handling errors

Errors have to be handled in the process where they happen. If the file after `<` does not exist, `apply_input_redirect` prints a message and calls `exit(1)`. That is safe because it is running in the child, so only that command ends and the shell shows its next prompt. A failed `chdir` happens in the shell itself, so `change_dir` checks the return value and prints a message without exiting. A redirection with no file name is caught by `parse_redirection` before any process is created. If a batch file cannot be opened, there is nothing to run, so `main` exits with status 1.

## Limitations

I checked these against the current code. The first three follow directly from the concepts above.

- **Background children are not reaped.** The shell never calls `waitpid` for a command run with `&`, so on Linux it stays as a zombie after it finishes, visible as `<defunct>` in `ps`, until the shell exits. The usual fix is to call `waitpid(-1, NULL, WNOHANG)` in the loop, or to handle `SIGCHLD`.
- **`fork` copies unflushed output.** `printf` stores text in a user-space buffer before writing it. On a terminal, the buffer is flushed often enough for this not to show. If the shell's output goes to a file or pipe, text can still be in the buffer at `fork`, so the child has a copy, and it is printed twice if both processes flush it. Calling `fflush(stdout)` before `fork` would fix this.
- **Batch files should end with `quit`.** A file's read position is shared between parent and child after `fork`. When a child ends through `exit` and not `exec` (a redirected built-in, or a command that was not found), glibc's clean-up moves that shared position back to the line the child had reached. The shell can then read the remaining lines a second time. `quit` stops it before that happens. Using `_exit` in the child, after flushing its output, would avoid the problem.
- **No signal handling or job control.** The shell and its children are in the same process group, so Ctrl-C stops the shell as well as the command it is running.
- **`&` only works properly with external programs.** Built-ins without a redirection run in the shell itself, so `echo hi &` prints `hi &`.
- **Some input crashes the shell.** Removing a redirection leaves `NULL` gaps in the argument list, and later code passes them to `strcmp`. `sleep 5 > out.txt &` and a line starting with a redirection both cause a segmentation fault. So does a line containing only spaces, because it has no first word to compare.
- **Unchecked failures.** The results of `fork` and `freopen` are not checked. If an output file cannot be opened, the output is lost without a message.
- **`echo < file` prints only the last line of the file.** Each line it reads replaces the one before.
- **Simple parsing.** There are no pipes, quotes, wildcards or variable expansion. Lines are limited to 1023 characters and there is no check for more than 63 words.
