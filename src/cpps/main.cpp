#include "../headers/shell.h"

#include <unistd.h>

int main() {
    pid_t mainPID = getpid();
    runShell(mainPID);
    return 0;
}
