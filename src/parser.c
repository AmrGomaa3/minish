#include "../include/minish.h"
#include <unistd.h>


int tokenize(char* prompt) {
    if (!prompt) return 0;

    int i = 0;
    int argCount = 0;
    int argFound = 0;

    while (prompt[i] != '\0') {
        // handle escape characters
        if (prompt[i] == '\\') {
            str_shift(&prompt[i]);
            
            if (prompt[i] != '\0' && prompt[i] != ' ') {
                argCount++;
                argFound = 1;
            }
        // handle pipes
        } else if (prompt[i] == '|') {
            argCount++;
            argFound = 0;

        // handle background jobs
        } else if (prompt[i] == '&') {
            argCount++;
            argFound = 0;

        // check for spaces and newlines in the prompt
        } else if (prompt[i] == ' ' || prompt[i] == '\n') {
            argFound = 0;
            prompt[i] = '\0';

        // check for open quotes
        } else if (prompt[i] == '\'') {
            prompt[i] = '\0';

            // check if the quotes close immediately
            if (prompt[++i] != '\'') argCount++;

            // find the close quotes
            while (prompt[i] != '\'') {
                // handle escape characters
                if (prompt[i] == '\\') str_shift(&prompt[i]);
                i++;
            }

            prompt[i] = '\0';
            argFound = 0; // signal end of an argument

        // check for open quotes
        } else if (prompt[i] == '\"') {
            prompt[i] = '\0';

            // check if the quotes close immediately
            if (prompt[++i] != '\"') argCount++;

            // find the close quotes
            while (prompt[i] != '\"') {
                // handle escape characters
                if (prompt[i] == '\\') str_shift(&prompt[i]);
                i++;
            }

            prompt[i] = '\0';
            argFound = 0; // signal end of an argument

        // check for an argument
        } else {
            if (!argFound) argCount++;
            argFound = 1;
        }

        i++;
    }

    return argCount;
}


command* parse(char* prompt, int argCount) {
    if (!prompt) return NULL;

    command* cmd = sbrk(sizeof(command));
    if (cmd == (void *)-1) return NULL;

    cmd->count = argCount;

    cmd->argv = sbrk((argCount + 1) * sizeof(char*));
    if (cmd->argv == (void *)-1) return NULL;

    cmd->background = 0;
    cmd->pipe = 0;

    int i = 0;
    int j = 0;
    int argFound = 0;

    while (j < argCount) {
        // ignore null terminators
        while (prompt[i] == '\0') i++;

        while (prompt[i] != '\0') {
            // detect background jobs
            if (prompt[i] == '&') {
                cmd->background = 1;
                prompt[i] = '\0';
                j++;

            // detect pipes
            } else if (prompt[i] == '|') {
                // only allow one pipe
                if (cmd->pipe) {
                    cmd->count = -1;
                    return cmd;
                }

                prompt[i] = '\0';
                cmd->argv[j++] = NULL;
                cmd->pipe = j;

            // detect arguments
            } else if (!argFound) {
                cmd->argv[j] = &prompt[i];
                j++;
                argFound = 1;
            }

            i++;
        }

        argFound = 0;
    }

    // terminate argv array
    cmd->argv[j] = NULL;

    return cmd;
}

