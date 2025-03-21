#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

using namespace std;

int FAILURE = -1;

void showPrompt() {
    cout << "Josue's Shell> ";
    
}

string readCommand() {
    string input;
    getline(cin, input);
    return input;
}

vector<string> tokenizeCommand(const string& command) {
    vector<string> args;
    stringstream ss(command);
    string word;

    while (ss >> word) {
        args.push_back(word);
    }

    return args;
}

bool isBackgroundCommand(vector<string>& args) {
    if (!args.empty() && args.back() == "&") {
        args.pop_back();
        return true;
    }
    return false;
}

vector<vector<string>> splitPipedCommands(const string& command) {
    vector<vector<string>> commands;
    stringstream ss(command);
    string segment;
    while (getline(ss, segment, '|')) {
        commands.push_back(tokenizeCommand(segment));
    }
    return commands;
}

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

    if (commandResult == FAILURE){
        perror("Error executing command");
        exit(EXIT_FAILURE);
    }
}

void executePipedCommands(const vector<vector<string>>& commands) {
    int numPipes = commands.size() - 1;
    vector<int> pipes(2 * numPipes);

    for (int i = 0; i < numPipes; i++) {
        if (pipe(pipes.data() + i * 2) == FAILURE) {
            perror("pipe error");
            exit(EXIT_FAILURE);
        }
    }

    for (size_t i = 0; i < commands.size(); i++) {
        pid_t pid = fork();
        if (pid == FAILURE) {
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

void handleParentProcess(pid_t pid, bool isBackground) {
    if (isBackground) {
        cout << "[Running in background: PID " << pid << "]" << endl;
        cout.flush();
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


bool processCommand(const string& command) {
    if (command == "exit") return false;

    vector<vector<string>> pipedCommands = splitPipedCommands(command);
    if (pipedCommands.size() > 1) {
        executePipedCommands(pipedCommands);
    } else {
        vector<string> args = pipedCommands[0];
        bool isBackground = isBackgroundCommand(args);
        if (args.empty()) return true;
        executeCommand(args, isBackground);
    }
    return true;
}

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

int main() {
    pid_t mainPID = getpid();
    runShell(mainPID);
    return 0;
}

