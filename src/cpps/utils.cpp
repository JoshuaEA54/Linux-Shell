#include "../headers/utils.h"
#include "../headers/history.h"
#include <iostream>
#include <unistd.h>
#include <sys/wait.h>
#include <termios.h>
#include "../headers/history.h"

using namespace std;

void showPrompt() {
    char cwd[4096];
    if (getcwd(cwd, sizeof(cwd)) != nullptr) {
        cout << "BJ: " << cwd << "> ";
    } else {
        cout << "BJ: unknown> ";
    }
    cout.flush();
}

string readCommand() {
    if (!isatty(STDIN_FILENO)) {
        cerr << "[Error] Josue's Shell requires an interactive terminal." << endl;
        sleep(2);
        exit(1); // Previene loops infinitos o congelamientos
    }

    struct termios oldt, newt;
    if (tcgetattr(STDIN_FILENO, &oldt) == -1) {
        perror("tcgetattr error");
        exit(1);
    }
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);

    string input;
    int historyIndex = -1;
    char ch;

    char cwd[4096];
        string currentPrompt;
    if (getcwd(cwd, sizeof(cwd)) != nullptr) {
        currentPrompt = string("BJ: ") + cwd + "> ";
    } else {
        currentPrompt = "BJ: unknown> ";
    }

    while (true) {
        ssize_t result = read(STDIN_FILENO, &ch, 1);
        if (result <= 0) {
            perror("read error");
            break;
        }

        if (ch == '\n') {
            cout << endl;
            break;
        } else if (ch == 127 || ch == 8) { // Soporte para Backspace
            if (!input.empty()) {
                input.pop_back();
                cout << "\b \b" << flush;
            }
            continue;
        } else if (ch == '\033') {  // Código de escape
            char seq[2];
            if (read(STDIN_FILENO, &seq[0], 1) <= 0) break;
            if (read(STDIN_FILENO, &seq[1], 1) <= 0) break;

            if (seq[0] == '[') {
                string command;
                if (seq[1] == 'A') {  // Flecha arriba
                    if (historyIndex + 1 < count) {
                        historyIndex++;
                        if (getRecentCommand(historyIndex, command)) {
                            input = command;
                            cout << "\r\33[2K" << currentPrompt << input << flush;
                        }
                    }
                } else if (seq[1] == 'B') {  // Flecha abajo
                    if (historyIndex > 0) {
                        historyIndex--;
                        if (getRecentCommand(historyIndex, command)) {
                            input = command;
                            cout << "\r\33[2K" << currentPrompt << input << flush;
                        }
                    } else {
                        historyIndex = -1;
                        input.clear();
                        cout << "\r\33[2K" << currentPrompt << flush;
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
