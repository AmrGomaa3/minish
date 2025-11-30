#ifndef MINISH_H
#define MINISH_H


typedef struct {
    int count;
    int pipe;
    int background;
    char** argv;
} command;


int get_len(char* str);
int str_match(char* str1, char* str2);
void str_shift(char* str);

void print_to_console(char* str, char terminate);
char* prompt_reader();

int tokenize(char* prompt);
command* parse(char* prompt, int argCount);


void cd(command cmd);


#endif

