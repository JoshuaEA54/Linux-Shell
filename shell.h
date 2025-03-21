#pragma once

#include <string>
#include <vector>

void showPrompt();
std::string readCommand();
std::vector<std::string> tokenizeCommand(const std::string& command);
bool isBackgroundCommand(std::vector<std::string>& args);
bool processCommand(const std::string& command);
void runShell();
