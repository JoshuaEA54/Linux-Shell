#include "../headers/shell.h"
#include "../headers/processor.h"
#include "../headers/utils.h"
#include <iostream>
#include <unistd.h>

using namespace std;

void runShell(pid_t mainPID) {
    while (true) {
        if (getpid() == mainPID) {
            showPrompt();
        }

        string command = readCommand();
        if (cin.eof()) {
            cout << "\n\n";
            break;
        }

        if (!processCommand(command)) {
            break;
        }
    }
}
