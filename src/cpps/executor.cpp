#include "../headers/executor.h"
#include "../headers/utils.h"
#include <unistd.h>
#include <sys/wait.h>
#include <iostream>

using namespace std;

void executeChildProcess(const vector<string>& args) {
    vector<char*> execArgs;
    for (const auto& arg : args) {
        execArgs.push_back(const_cast<char*>(arg.c_str()));
    }
    execArgs.push_back(nullptr);

    if (execvp(execArgs[0], execArgs.data()) == -1) {
        perror("Error executing command");
        exit(EXIT_FAILURE);
    }
}

void executeCommand(const vector<string>& args, bool isBackground) {
    pid_t pid = fork();

    if (pid < 0) {
        cerr << "Error in fork()" << endl;
        return;
    }

    if (pid == 0) {
        executeChildProcess(args);
    }

    handleParentProcess(pid, isBackground);
}

void executePipedCommands(const vector<vector<string>>& commands) {
    int numPipes = commands.size() - 1;
    vector<int> pipes(2 * numPipes);

    for (int i = 0; i < numPipes; i++) {
        if (pipe(pipes.data() + i * 2) == -1) {
            perror("pipe error");
            exit(EXIT_FAILURE);
        }
    }

    for (size_t i = 0; i < commands.size(); i++) {
        pid_t pid = fork();
        if (pid < 0) {
            perror("fork error");
            exit(EXIT_FAILURE);
        }

        if (pid == 0) {
            if (i > 0) {
                dup2(pipes[(i - 1) * 2], STDIN_FILENO);
            }
            if (i < numPipes) {
                dup2(pipes[i * 2 + 1], STDOUT_FILENO);
            }

            for (int j = 0; j < 2 * numPipes; j++) {
                close(pipes[j]);
            }

            executeChildProcess(commands[i]);
        }
    }

    for (int j = 0; j < 2 * numPipes; j++) {
        close(pipes[j]);
    }

    for (size_t i = 0; i < commands.size(); i++) {
        wait(nullptr);
    }
}
