#ifndef EXECUTOR_H
#define EXECUTOR_H

#include <vector>
#include <string>

void executeCommand(const std::vector<std::string>& args, bool isBackground);
void executePipedCommands(const std::vector<std::vector<std::string>>& commands);

#endif
