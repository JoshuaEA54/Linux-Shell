#ifndef PARSER_H
#define PARSER_H

#include <string>
#include <vector>

std::vector<std::string> tokenizeCommand(const std::string& command);
std::vector<std::vector<std::string>> splitPipedCommands(const std::string& command);
bool isBackgroundCommand(std::vector<std::string>& args);

#endif
