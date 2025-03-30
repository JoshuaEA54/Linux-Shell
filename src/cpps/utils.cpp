#include "../headers/utils.h"
#include "../headers/history.h"
#include <iostream>
#include <unistd.h>
#include <sys/wait.h>
#include <termios.h>
#include "../headers/history.h"

using namespace std;

void showPrompt() {
    cout << "Josue's Shell> ";
    cout.flush();
}
string readCommand() {
    struct termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);

    string input;
    int historyIndex = -1;
    char ch;

    while (true) {
        read(STDIN_FILENO, &ch, 1);

        if (ch == '\n') { 
            cout << endl;
            break;
        } else if (ch == '\033') {  
            char seq[2];
            read(STDIN_FILENO, &seq[0], 1);
            read(STDIN_FILENO, &seq[1], 1);

            if (seq[0] == '[') {
                if (seq[1] == 'A') {  // Flecha arriba
                    if (historyIndex < HISTORY_SIZE - 1) historyIndex++;  
                    string command;
                    if (getCommandFromHistory(totalCount - historyIndex, command)) {
                        input = command;
                        cout << "\r\33[2KJosue's Shell> " << input << flush;
                    }
                } else if (seq[1] == 'B') {  // Flecha abajo
                    if (historyIndex > 0) {
                        historyIndex--;  
                        string command;
                        if (getCommandFromHistory(totalCount - historyIndex, command)) {
                            input = command;
                            cout << "\r\33[2KJosue's Shell> " << input << flush;
                        }
                    } else {  
                        input.clear();
                        cout << "\r\33[2KJosue's Shell> " << string(input.length(), ' ') << "\rJosue's Shell> " << flush;
                    }
                }
            }
        } else {
            input += ch;
            cout << ch << flush;
        }
    }

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return input;
}



void handleParentProcess(pid_t pid, bool isBackground) {
    if (isBackground) {
        cout << "[Running in background: PID " << pid << "]" << endl;
        cout.flush();
        return;
    }
    waitpid(pid, nullptr, 0);
}
