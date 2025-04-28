#ifndef HISTORY_H
#define HISTORY_H

#include <string>

const int HISTORY_SIZE = 10;
extern int totalCount;
extern int count;

void addCommandToHistory(const std::string& command);
bool getCommandFromHistory(int index, std::string& outCommand);
void printHistory();
bool getRecentCommand(int relativeIndex, std::string& outCommand); 

#endif