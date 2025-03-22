#include "../headers/parser.h"
#include <sstream>

using namespace std;

vector<string> tokenizeCommand(const string& command) {
    vector<string> args;
    stringstream ss(command);
    string word;
    while (ss >> word) {
        args.push_back(word);
    }
    return args;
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

bool isBackgroundCommand(vector<string>& args) {
    if (!args.empty() && args.back() == "&") {
        args.pop_back();
        return true;
    }
    return false;
}
