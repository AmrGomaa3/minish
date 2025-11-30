#include "../include/minish.h"


int get_len(char* str) {
    int i = 0;

    while (str[i]) i++;

    return i;
}


int str_match(char* str1, char* str2) {
    int i = 0;

    while (str1[i]) {
        if (str1[i] != str2[i]) return 0;
        i++;
    }

    if (str2[i]) return 0;

    return 1;
}


// delete first char of a string
void str_shift(char *str) {
    int i = 0;

    while (str[i] != '\0') {
        str[i] = str[i+1];
        i++;
    }
}

