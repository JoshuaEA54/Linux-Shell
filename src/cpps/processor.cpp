#include "../headers/processor.h"
#include "../headers/parser.h"
#include "../headers/executor.h"
#include "../headers/utils.h"

using namespace std;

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
