#include "../headers/processor.h"
#include "../headers/parser.h"
#include "../headers/executor.h"
#include "../headers/utils.h"
#include "../headers/history.h"
#include <string>
#include <vector>
#include <iostream>
#include <cctype>
#include <algorithm>

using namespace std;

bool isHistoryReference(const string& command) {
    return !command.empty() && command[0] == '!';
}

bool isValidHistoryIndex(const string& str) {
    return !str.empty() && all_of(str.begin(), str.end(), ::isdigit);
}

bool retrieveCommandFromHistory(const string& historyRef, string& outCommand) {
    string numberStr = historyRef.substr(1);
    if (!isValidHistoryIndex(numberStr)) {
        cout << "[!] Invalid history reference." << endl;
        return false;
    }

    int index = stoi(numberStr);
    if (!getCommandFromHistory(index, outCommand)) {
        cout << "[!] No such command in history." << endl;
        return false;
    }

    cout << "> " << outCommand << endl;
    return true;
}

#include <unistd.h>
#include <iostream>
#include <string>

using namespace std;

string previousDirectory;

bool handleCdCommand(const vector<string>& args) {
    string targetDirectory;

    if (args.size() == 1 || args[1] == "~") {
        const char* home = getenv("HOME");
        if (home) {
            targetDirectory = home;
        } else {
            cerr << "cd: HOME not set" << endl;
            return true;
        }
    } else if (args[1] == "-") {
        if (previousDirectory.empty()) {
            cerr << "cd: OLDPWD not set" << endl;
            return true;
        }
        targetDirectory = previousDirectory;
        cout << previousDirectory << endl;
    } else {
        targetDirectory = args[1];
    }

    char currentPath[4096];
    if (getcwd(currentPath, sizeof(currentPath)) == nullptr) {
        perror("getcwd error");
        return true;
    }
    previousDirectory = currentPath;

    if (chdir(targetDirectory.c_str()) != 0) {
        perror("cd error");
    }

    return true;
}


void handleCommandExecution(const string& command) {
    vector<vector<string>> pipedCommands = splitPipedCommands(command);
    if (pipedCommands.size() > 1) {
        executePipedCommands(pipedCommands);
    } else {
        vector<string> args = pipedCommands[0];
        bool isBackground = isBackgroundCommand(args);
        if (!args.empty()) {
            if (args[0] == "cd") {
                handleCdCommand(args);
            } else {
                executeCommand(args, isBackground);
            }
        }
    }
}

bool processCommand(const string& commandInput) {
    if (commandInput == "exit") return false;

    if (commandInput == "history") {
        cout << "\n--- Command History ---" << endl;
        printHistory();
        cout << "------------------------\n" << endl;
        return true;
    }

    if (commandInput.empty()) return true;

    string command = commandInput;
    if (isHistoryReference(command)) {
        if (!retrieveCommandFromHistory(command, command)) {
            return true;
        }
    }

    handleCommandExecution(command);
    addCommandToHistory(command);
    return true;
}
