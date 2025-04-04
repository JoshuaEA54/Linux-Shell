#include "../headers/shell.h"

#include <unistd.h>

#include <iostream>


int main(int argc, char* argv[]) {

    if (!isatty(STDIN_FILENO)) {
        std::cerr << "Error: This shell must be run in an interactive terminal.\n";
        exit(1);
    }    

    pid_t mainPID = getpid();
    runShell(mainPID);
    return 0;
}

