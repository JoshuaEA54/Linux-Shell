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

/*pair<vector<string>, bool> parseCommand(const string& command) {
    vector<string> args;
    stringstream ss(command);
    string word;
    bool isBackground = false;

    while (ss >> word) {
        args.push_back(word);
    }

    if (!args.empty() && args.back() == "&") {
        isBackground = true;
        args.pop_back();
    }

    return {args, isBackground};
}*/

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

bool processCommand(const string& command) {
    if (command == "exit") return false;

    vector<string> args = tokenizeCommand(command);
    bool isBackground = isBackgroundCommand(args);
    
    if (args.empty()) return true;

    executeCommand(args, isBackground);
    return true;
}

void runShell() {
    while (true) {
        showPrompt();
        string command = readCommand();

        if (cin.eof()) {
            cout << "\n\n";
            break;
        }

        if (!processCommand(command)){
            break;
        } 
    }
}

int main() {
    runShell();
    return 0;
}
