# Project: Linux Shell  

This project consists of implementing a **Shell in Linux** developed in **C/C++**, capable of executing user commands in separate processes.  

## ✨ Features  
✔️ **Command execution** like a standard terminal  
✔️ **Support for background processes** (`&`)  
✔️ **Redirection with pipes** (`|`) for inter-process communication  
✔️ **Command history** (up to 10 entries) with retrieval via:  
   - Up/Down arrow keys (`↑` / `↓`)  
   - Commands with `!N` (example: `!3` executes the third command in history)  
✔️ **Error handling** for invalid commands or empty history  
✔️ **Installation as the default Shell** in Linux  

## 🚀 Technologies  
- **Language:** C/C++  
- **System calls:** `fork()`, `exec()`, `wait()`, `pipe()`  
- **Operating System:** Linux  

## 📌 Installation and Usage  
1. Clone the repository  
   ```bash
   git clone https://github.com/user/linux-shell-project.git
   cd linux-shell-project
   ```  
2. Compile the code  
   ```bash
   make
   ```  
3. Run the Shell  
   ```bash
   ./my_shell
   ```  
4. Set it as the default Shell:  
   ```bash
   chsh -s /path/to/my_shell
   ```  
