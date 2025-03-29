#ifndef HISTORY_H
#define HISTORY_H

#include <string>

const int HISTORY_SIZE = 10;

void addCommandToHistory(const std::string& command);
bool getCommandFromHistory(int index, std::string& outCommand);
void printHistory();

#endif
