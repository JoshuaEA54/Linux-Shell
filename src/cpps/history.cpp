#include "../headers/history.h"
#include <iostream>

static std::string history[HISTORY_SIZE];
static int start = 0;
static int count = 0;

void addCommandToHistory(const std::string& command) {
    int pos = (start + count) % HISTORY_SIZE;
    history[pos] = command;
    if (count < HISTORY_SIZE) {
        count++;
    } else {
        start = (start + 1) % HISTORY_SIZE;
    }
}

bool getCommandFromHistory(int index, std::string& outCommand) {
    if (index < 1 || index > count) {
        return false;
    }
    int pos = (start + index - 1) % HISTORY_SIZE;
    outCommand = history[pos];
    return true;
}

void printHistory() {
    for (int i = 0; i < count; ++i) {
        int pos = (start + i) % HISTORY_SIZE;
        std::cout << i + 1 << ": " << history[pos] << std::endl;
    }
}
