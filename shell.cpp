#include "shell.h"
#include "process.h"
#include <iostream>
#include <sstream>

using namespace std;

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

        if (!processCommand(command)) {
            break;
        }
    }
}
