#include "../headers/history.h"
#include <iostream>

static std::string history[HISTORY_SIZE];
static int start = 0;
static int count = 0;
int totalCount = 0;

void addCommandToHistory(const std::string& command) {
    int pos = (start + count) % HISTORY_SIZE;
    history[pos] = command;
    if (count < HISTORY_SIZE) {
        count++;
    } else {
        start = (start + 1) % HISTORY_SIZE;
    }
    totalCount++;
}

bool getCommandFromHistory(int index, std::string& outCommand) {
    int firstNumber = totalCount - count + 1;
    if (index < firstNumber || index > totalCount) {
        return false;
    }
    int pos = (start + (index - firstNumber)) % HISTORY_SIZE;
    outCommand = history[pos];
    return true;
}

bool getRecentCommand(int relativeIndex, std::string& outCommand) {
    if (relativeIndex < 0 || relativeIndex >= count) {
        return false;
    }
    int pos = (start + (count - 1 - relativeIndex)) % HISTORY_SIZE;
    outCommand = history[pos];
    return true;
}

void printHistory() {
    int number = totalCount - count + 1;
    for (int i = 0; i < count; ++i) {
        int pos = (start + i) % HISTORY_SIZE;
        std::cout << number++ << " " << history[pos] << std::endl;
    }
}
