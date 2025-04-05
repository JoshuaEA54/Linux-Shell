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

void handleCommandExecution(const string& command) {
    vector<vector<string>> pipedCommands = splitPipedCommands(command);
    if (pipedCommands.size() > 1) {
        executePipedCommands(pipedCommands);
    } else {
        vector<string> args = pipedCommands[0];
        bool isBackground = isBackgroundCommand(args);
        if (!args.empty()) {
            executeCommand(args, isBackground);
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
