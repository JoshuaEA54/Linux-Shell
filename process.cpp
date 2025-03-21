#include "process.h"
#include <iostream>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

using namespace std;

int FAILURE = -1;

vector<char*> convertArgsToExecFormat(const vector<string>& args) {
    vector<char*> execArgs;
    for (const auto& arg : args) {
        execArgs.push_back(const_cast<char*>(arg.c_str()));
    }
    execArgs.push_back(nullptr);
    return execArgs;
}

void executeChildProcess(const vector<string>& args) {
    vector<char*> execArgs = convertArgsToExecFormat(args);
    int commandResult = execvp(execArgs[0], execArgs.data());

    if (commandResult == FAILURE) {
        perror("Error executing command");
        exit(EXIT_FAILURE);
    }
}

void handleParentProcess(pid_t pid, bool isBackground) {
    if (isBackground) {
        cout << "[Running in background: PID " << pid << "]" << endl;
        return;
    }
    waitpid(pid, nullptr, 0);
}

void executeCommand(const vector<string>& args, bool isBackground) {
    pid_t pid = fork();

    if (pid == FAILURE) {
        cerr << "Error in fork()" << endl;
        return;
    }

    if (pid == 0) {
        executeChildProcess(args);
    }

    handleParentProcess(pid, isBackground);
}
