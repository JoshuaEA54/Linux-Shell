# Project: Linux Shell

This project implements a basic **Linux Shell** in **C/C++**, capable of executing user commands with support for background processing and inter-process communication via pipes.

## ✨ Features
- Command execution similar to a standard terminal
- Support for background processes (`&`)
- Pipe redirection (`|`) for communication between commands
- Command history with `!N` support and arrow key navigation
- Custom prompt: `Josue's Shell>`

## 🚀 Technologies
- Language: C/C++
- System calls: `fork()`, `exec()`, `wait()`, `pipe()`
- Build system: `Makefile`

## 📦 Installation and Usage

1. Clone the repository:
```bash
git clone https://github.com/JoshuaEA54/Linux-Shell.git
cd Linux-Shell
```

2. Compile the project using Make:
```bash
make
```

3. Run the Shell:
```bash
./bin/shell
```

---

## 🖥️ Set as Default Terminal Shell (Safe Method)
To use this Shell automatically when opening a terminal (without affecting system login):

1. Open your `.bashrc` file:
```bash
nano ~/.bashrc
```

2. Add this at the bottom:
```bash
if [ -t 1 ] && [ "$SHLVL" -eq 1 ]; then
    /absolute/path/to/bin/shell
fi
```
✅ Replace with your actual path. Example:
```bash
/home/joshua/Documentos/UNA/2025/Sistemas-Operativos/Proyecto1/Linux-Shell/bin/shell
```

3. Save and close. Your shell will now launch automatically in terminal sessions.

---

## 🚪 Exit and Return to Bash
If you're inside your custom shell and want to return to Bash:

### Option 1: Type the exit command
```bash
exit
```
If it closes the terminal, open a new one and Bash will launch.

### Option 2: Use `bash` manually from within the shell
```bash
/bin/bash
```

---

## 🧹 Clean Build Files
```bash
make clean
```

## 🆘 Help
```bash
make help
```

## 📌 Notes
- The compiled executable (`bin/shell`) is not pushed to the repository.
- Requires `g++` and `make` installed on the system.
- The shell is designed to safely replace Bash only in terminal sessions.
- Do **not** use `chsh -s` to make it your login shell unless fully validated.

---

✅ Project fulfills all requested features in the official assignment, including history navigation, command re-execution, and secure integration.


## 📄 License

This project is licensed under the [MIT License](LICENSE).
