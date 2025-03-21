#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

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

    // Split the command into words (to pass arguments to exec)
    vector<string> args;
    stringstream ss(command);
    string word;
    while (ss >> word) {
        args.push_back(word);
    }

    // Check if the command is empty
    if (args.empty()) {
        return true;
    }

    pid_t pid = fork();

    if (pid == -1) {
        // Error during fork
        cerr << "Error in fork()" << endl;
        return true;
    }

    if (pid == 0) {
        // Child process

        // Convert arguments to a format suitable for execvp
        vector<char*> execArgs;
        for (const auto& arg : args) {
            execArgs.push_back(const_cast<char*>(arg.c_str()));
        }
        execArgs.push_back(nullptr);  // The last element must be nullptr

        // Execute the command
        if (execvp(execArgs[0], execArgs.data()) == -1) {
            // If execvp fails
            perror("Error executing the command");
            exit(1);  // Terminate the child process
        }
    } else {
        // Parent process
        waitpid(pid, nullptr, 0);  // Wait for the child to finish
    }

    return true;
}

int main() {
    bool isEof = false;  // Control+D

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
