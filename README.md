# Project: Linux Shell

This project implements a basic **Linux Shell** in **C/C++**, capable of executing user commands with support for background processing and inter-process communication via pipes.


## ✨ Features
- Command execution similar to a standard terminal
- Support for background processes (`&`)
- Pipe redirection (`|`) for communication between commands


## 🚀 Technologies
- Language: C/C++
- System calls: `fork()`, `exec()`, `wait()`, `pipe()`
- Build system: `Makefile`


## 📦 Installation and Usage

1. Clone the repository:
```bash
git clone https://github.com/user/linux-shell-project.git
cd linux-shell-project
```

2. Compile the project using Make:
```bash
make
```

3. Run the Shell:
```bash
./bin/shell
```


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

