#include <iostream>
#include <string>

using namespace std;

void showPrompt() {
    cout << "Josue's Shell> ";
}

string readCommand() {
    string input;
    getline(cin, input);
    return input;
}

bool processCommand(const string& command) {
    if (command == "exit") {
        return false; // Signal to exit the shell
    }

    cout << "Received command: " << command << endl;

    return true;
}

int main() {
    bool isEof = false;// Control+D

    while (true) {
        showPrompt();

        string command = readCommand();

        isEof = cin.eof();
        if (isEof) {
            cout << "\n\n";
            break;
        }

        if (!processCommand(command)) {
            break;
        }
    }

    return 0;
}
