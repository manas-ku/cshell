# CShell - Custom Command Line Shell

A feature-rich, custom command-line shell implementation in C++ for Windows, demonstrating systems programming concepts including process management, I/O redirection, and inter-process communication.

## 🚀 Features

### Core Functionality
- **Command Execution**: Execute both built-in and external commands
- **Pipe Support**: Chain multiple commands using the pipe operator (`|`)
- **I/O Redirection**: 
  - Input redirection with `<`
  - Output redirection with `>`
- **Command History**: Navigate through previous commands using Up/Down arrow keys
- **Dynamic Prompt**: Displays current working directory

### Built-in Commands

| Command | Description | Usage |
|---------|-------------|-------|
| `cd` | Change directory | `cd <directory>` |
| `pwd` | Print working directory | `pwd` |
| `ls` | List directory contents | `ls` |
| `mkdir` | Create directory | `mkdir <directory>` |
| `rmdir` | Remove directory | `rmdir <directory>` |
| `cat` | Display file contents | `cat <file1> [file2] ...` |
| `echo` | Display text | `echo <text>...` |
| `grep` | Search for pattern in files | `grep <pattern> <file>...` |
| `history` | Show command history | `history [n]` |
| `set` | Set environment variable | `set VAR=value` |
| `env` | Display environment variables | `env` |
| `cls` | Clear screen | `cls` |
| `help` | Show help message | `help` |
| `exit` | Exit shell | `exit` |

## 🏗️ Architecture

### Project Structure
```
cshell/
├── main.cpp          # Entry point, REPL loop, input handling
├── parser.h/cpp      # Command parsing and tokenization
├── executor.h/cpp    # Command execution and process management
├── builtins.h/cpp    # Built-in command implementations
└── README.md         # This file
```

### Component Overview

#### 1. **Main Loop (main.cpp)**
- Implements the Read-Eval-Print Loop (REPL)
- Handles raw keyboard input using Windows Console API
- Manages command history with arrow key navigation
- Provides dynamic prompt showing current directory

#### 2. **Parser (parser.cpp)**
- Tokenizes input string into commands
- Handles pipe operator (`|`) for command chaining
- Parses I/O redirection operators (`<`, `>`)
- Separates executable names from arguments

#### 3. **Executor (executor.cpp)**
- Dispatches built-in commands
- Creates child processes for external commands
- Implements pipe communication between processes
- Manages file handles for I/O redirection

#### 4. **Built-ins (builtins.cpp)**
- Implements shell-specific commands
- Direct system calls using Windows API
- File system operations
- Environment variable management

## 🔧 Technical Highlights

### Windows API Integration
- **Process Management**: `CreateProcessA()`, `WaitForSingleObject()`
- **Console I/O**: `ReadConsoleInput()`, `GetConsoleScreenBufferInfo()`
- **File Operations**: `CreateFileA()`, `ReadFile()`, `WriteFile()`
- **Pipes**: `CreatePipe()` for inter-process communication
- **Directory Operations**: `SetCurrentDirectoryA()`, `FindFirstFileA()`

### Key Concepts Demonstrated
1. **Process Creation & Management**: Fork-exec pattern (Windows equivalent)
2. **Inter-Process Communication (IPC)**: Anonymous pipes for command chaining
3. **File Descriptors**: Handle management and redirection
4. **System Calls**: Direct OS interaction via Windows API
5. **Memory Management**: Proper resource cleanup and handle management
6. **String Parsing**: Tokenization and command-line parsing

## 📦 Building the Project

### Prerequisites
- Windows OS
- C++ Compiler (MSVC, MinGW, or Clang)
- C++11 or later

### Compilation

**Using g++ (MinGW):**
```bash
g++ -std=c++11 main.cpp parser.cpp executor.cpp builtins.cpp -o cshell.exe
```

**Using MSVC:**
```bash
cl /EHsc /std:c++11 main.cpp parser.cpp executor.cpp builtins.cpp /Fe:cshell.exe
```

## 🎯 Usage Examples

### Basic Commands
```bash
C:\Users\manas\cshell> pwd
C:\Users\manas\cshell

C:\Users\manas\cshell> echo Hello, World!
Hello, World!

C:\Users\manas\cshell> ls
[.git]
[.vscode]
builtins.cpp
builtins.h
...
```

### Piping Commands
```bash
C:\Users\manas\cshell> cat file.txt | grep pattern
```

### I/O Redirection
```bash
C:\Users\manas\cshell> cat < input.txt > output.txt
C:\Users\manas\cshell> echo Hello > greeting.txt
```

### Command History
- Press **Up Arrow** to navigate to previous commands
- Press **Down Arrow** to navigate to next commands
- History persists during the session

### Environment Variables
```bash
C:\Users\manas\cshell> set PATH=C:\custom\path
C:\Users\manas\cshell> env
```

## 🎓 Learning Outcomes

This project demonstrates understanding of:
- **Operating System Concepts**: Process management, file systems, I/O
- **Systems Programming**: Low-level API usage, resource management
- **C++ Programming**: STL containers, string manipulation, error handling
- **Software Architecture**: Modular design, separation of concerns
- **Windows Internals**: Console API, process creation, handle management

## 🔍 Code Quality Features
- Modular architecture with clear separation of concerns
- Comprehensive error handling
- Memory-safe resource management
- Extensive inline documentation
- Professional coding standards

## 🚧 Future Enhancements
- Background process execution (`&`)
- Job control (fg, bg, jobs)
- Command aliasing
- Shell scripting support
- Configuration file (.cshellrc)
- Tab completion
- Signal handling (Ctrl+C)
- Colored output

## 📝 License
This project is created for educational purposes.

## 👨‍💻 Author
Manas Kumar - Custom Shell Implementation for Campus Placements

---

**Note**: This shell is designed for Windows and uses Windows-specific APIs. For cross-platform compatibility, consider using POSIX APIs with conditional compilation.
