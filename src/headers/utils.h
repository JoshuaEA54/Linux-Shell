#ifndef UTILS_H
#define UTILS_H

#include <string>

void showPrompt();
std::string readCommand();
void handleParentProcess(pid_t pid, bool isBackground);

#endif
