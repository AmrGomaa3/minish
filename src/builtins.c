#include "../include/minish.h"
#include <unistd.h>


void cd(command cmd) {
    if (cmd.count > 2) {
        print_to_console("minish: cd: too many arguments", '\n');
        return;
    }

    int status = chdir(cmd.argv[1]);
    if (status == -1) {
        print_to_console("minish: cd:", ' ');
        print_to_console(cmd.argv[1], ':');
        print_to_console(" no such file or directory", '\n');
    }
}
