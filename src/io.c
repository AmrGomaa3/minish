#include "../include/minish.h"
#include <unistd.h>


void print_to_console(char* str, char terminate) {
    int size = get_len(str);
    
    char buffer[size+1];

    for (int i = 0; i < size; i++) buffer[i] = str[i];
    
    buffer[size] = terminate;

    write(1, buffer, size+1);
}


char* prompt_reader() {
    int toRead = 128; // set the default buffer size
    char* prompt = sbrk(toRead);
    if (prompt == (void *)-1) return NULL;

    char* buffer = prompt;
    int size = 0;
    int singleQ = -1;
    int doubleQ = -1;
    int pipe = 0;
    char* indicator = ":$ ";
    int indicatorSize = 3;

    while (1) {
        write(1, indicator, indicatorSize);

        int nread = read(0, buffer, toRead);
        if (nread < 0) return NULL;

        size += nread;

        for (int i = 0; i < nread; i++) {
            // handle escape characters
            if (buffer[i] == '\\') i++;

            // detect pipes
            else if (buffer[i] == '|') pipe = 1;

            // detect open quotes
            else if (buffer[i] == '\"') {
                doubleQ *= -1;
                toRead = 128 - nread; // continue reading into the same buffer

                if (toRead == 0) {
                    toRead = 128;
                    buffer = sbrk(toRead);
                    if (buffer == (void *)-1) return NULL;
                }

            } else if (buffer[i] == '\'') {
                singleQ *= -1;
                toRead = 128 - nread; // continue reading into the same buffer

                if (toRead == 0) {
                    toRead = 128;
                    buffer = sbrk(toRead);
                    if (buffer == (void *)-1) return NULL;
                }
            } else if (buffer[i] != ' ' && buffer[i] != '\n' && buffer[i] != '&') pipe = 0;
        }

        // continue reading if quotes are not closed
        if (singleQ > 0 || doubleQ > 0 || pipe > 0) {
            buffer += nread;
            indicator = "> ";
            indicatorSize = 2;
            continue;
        }

        if (nread == 0 || nread < 128) break;

        toRead = 128;
        buffer = sbrk(toRead); // request a new buffer
        if (buffer == (void *)-1) return NULL;
    }

    char* check = sbrk(1); // extra byte for null terminator
    if (check == (void *)-1) return NULL;

    // null-terminate the string
    if (size == 0) {
        prompt[size] = '\0';
        brk(prompt + size + 1);
    } else if (prompt[size-1] == '\n') {
        prompt[size-1] = '\0';
        brk(prompt + size);
    } else {
        prompt[size] = '\0';
        brk(prompt + size + 1);
    }

    return prompt;
}

