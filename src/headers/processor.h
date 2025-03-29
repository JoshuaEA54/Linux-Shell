#ifndef PROCESSOR_H
#define PROCESSOR_H

#include <string>

bool processCommand(const std::string& command);

bool isHistoryReference(const std::string& command);
bool isValidHistoryIndex(const std::string& str);
bool retrieveCommandFromHistory(const std::string& historyRef, std::string& outCommand);

void handleCommandExecution(const std::string& command);

#endif
