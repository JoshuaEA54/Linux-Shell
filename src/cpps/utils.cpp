#include "../headers/utils.h"
#include <iostream>
#include <unistd.h>
#include <sys/wait.h>

using namespace std;

void showPrompt() {
    cout << "Josue's Shell> ";
    cout.flush();
}

string readCommand() {
    string input;
    getline(cin, input);
    return input;
}

void handleParentProcess(pid_t pid, bool isBackground) {
    if (isBackground) {
        cout << "[Running in background: PID " << pid << "]" << endl;
        cout.flush();
        return;
    }
    waitpid(pid, nullptr, 0);
}
