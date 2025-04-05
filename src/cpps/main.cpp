#include "../headers/shell.h"

#include <unistd.h>

#include <iostream>


int main(int argc, char* argv[]) {    
    pid_t mainPID = getpid();
    runShell(mainPID);
    return 0;
}

