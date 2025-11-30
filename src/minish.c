#include "../include/minish.h"
#include <unistd.h>
#include <sys/wait.h>


int main(void) {
    while (1) {
        int status;

        // reap zombie children from previous background jobs
        if (waitpid(-1, &status, WNOHANG) > 0) print_to_console("Background job done", '\n');
        
        char* prompt = prompt_reader();
        int nTokens = tokenize(prompt);
        command* cmd = parse(prompt, nTokens);
       
        // guard against failed allocations
        if (!cmd) {
            brk(prompt);
            print_to_console("minish: memory allocation failed", '\n');
            return 1;
        }

        // handle empty prompts
        if (!cmd->count) continue;

        // only allow one pipe
        if (cmd->count == -1) {
            print_to_console("minish: only one piped command allowed", '\n');
            brk(prompt);
            continue;
        }

        if (str_match(cmd->argv[0], "exit")) {
            brk(prompt);
            return 0;
        } else if (str_match(cmd->argv[0], "cd")) {
            cd(*cmd);
            continue;
        } else {
            int fd[2];

            if (cmd->pipe) pipe(fd);

            pid_t pid = fork();

            // in case process creation failed
            if (pid < 0) {
                brk(prompt);
                print_to_console("minish: process creation failed", '\n');
                return 1;

            // child process
            } else if (pid == 0) {
                if (cmd->pipe) {
                    dup2(fd[1], STDOUT_FILENO);
                    close(fd[0]);
                    close(fd[1]);
                }

                if (execvp(cmd->argv[0], cmd->argv) == -1) {
                    print_to_console("minish: command ", '\'');
                    print_to_console(cmd->argv[0], '\'');
                    print_to_console(" not found", '\n');
                    brk(prompt);
                    return 1;
                }

            // parent process
            } else {
                // handle pipied commands
                if (cmd->pipe) {
                    pid_t pid2 = fork();

                    // in case process creation failed
                    if (pid2 < 0) {
                        brk(prompt);
                        print_to_console("minish: process creation failed", '\n');
                        return 1;

                    // child process
                    } else if (pid2 == 0) {

                        dup2(fd[0], STDIN_FILENO);
                        close(fd[0]);
                        close(fd[1]);

                        if (execvp(cmd->argv[cmd->pipe], &cmd->argv[cmd->pipe]) == -1) {
                            print_to_console("minish: command ", '\'');
                            print_to_console(cmd->argv[cmd->pipe], '\'');
                            print_to_console(" not found", '\n');
                            brk(prompt);
                            return 1;
                        }
                    } else {
                        close(fd[0]);
                        close(fd[1]);
                        waitpid(pid, &status, 0);
                        waitpid(pid2, &status, 0);
                    }
                } else {
                    // handle background jobs
                    if (cmd->background) {
                        print_to_console("Background job started", '\n');
                    } else {
                        waitpid(pid, &status, 0);
                    }
                }
            } 
        }

        brk(prompt); // free all memory allocated during the iteration
    }

    return 0;
}

