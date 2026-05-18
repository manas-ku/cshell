// in executor.cpp

#include "executor.h"
#include "builtins.h"
#include <iostream>
#include <windows.h>
#include <vector>

void execute(const std::vector<Command>& commands) {
    if(commands.empty() || commands[0].executable.empty()) {
        return;
    }
    
    // Check for built-in commands (these don't support piping)
    if(commands[0].executable == "cd") {
        builtin_cd(commands[0]);
        return;
    }
    if(commands[0].executable == "exit") {
        builtin_exit(commands[0]);
        return;
    }
    if(commands[0].executable == "cls"){
        builtin_cls(commands[0]);
        return;
    }
    if(commands[0].executable == "ls"){
        builtin_ls(commands[0]);
        return;
    }
    if(commands[0].executable == "echo"){
        builtin_echo(commands[0]);
        return;
    }
    if(commands[0].executable == "pwd"){
        builtin_pwd(commands[0]);
        return;
    }
    if(commands[0].executable == "mkdir"){
        builtin_mkdir(commands[0]);
        return;
    }
    if(commands[0].executable == "rmdir"){
        builtin_rmdir(commands[0]);
        return;
    }
    if(commands[0].executable == "cat"){
        builtin_cat(commands[0]);
        return;
    }
    if(commands[0].executable == "grep"){
        builtin_grep(commands[0]);
        return;
    }
    if(commands[0].executable == "help"){
        builtin_help(commands[0]);
        return;
    }
    if(commands[0].executable == "set"){
        builtin_set(commands[0]);
        return;
    }
    if(commands[0].executable == "env"){
        builtin_env(commands[0]);
        return;
    }

    HANDLE hInput = GetStdHandle(STD_INPUT_HANDLE);
    std::vector<HANDLE> processHandles;
    SECURITY_ATTRIBUTES sa;
    sa.nLength = sizeof(SECURITY_ATTRIBUTES);
    sa.bInheritHandle = TRUE;
    sa.lpSecurityDescriptor = NULL;

    for (size_t i = 0; i < commands.size(); ++i) {
        const auto& command = commands[i];
        HANDLE hOutput = GetStdHandle(STD_OUTPUT_HANDLE);
        HANDLE hReadPipe = NULL, hWritePipe = NULL;

        if (i < commands.size() - 1) {
            if (!CreatePipe(&hReadPipe, &hWritePipe, &sa, 0)) {
                std::cerr << "CreatePipe failed." << std::endl; return;
            }
            hOutput = hWritePipe;
        }

        STARTUPINFOA si;
        PROCESS_INFORMATION pi;
        ZeroMemory(&si, sizeof(si));
        si.cb = sizeof(si);
        si.hStdError = GetStdHandle(STD_ERROR_HANDLE);
        si.dwFlags |= STARTF_USESTDHANDLES;

        // --- NEW REDIRECTION LOGIC ---
        // Handle input redirection for the first command
        if (i == 0 && !command.stdin_file.empty()) {
            hInput = CreateFileA(command.stdin_file.c_str(), GENERIC_READ, FILE_SHARE_READ, &sa, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
            if (hInput == INVALID_HANDLE_VALUE) {
                std::cerr << "Error opening input file: " << command.stdin_file << std::endl; return;
            }
        }
        si.hStdInput = hInput;

        // Handle output redirection for the last command
        if (i == commands.size() - 1 && !command.stdout_file.empty()) {
            hOutput = CreateFileA(command.stdout_file.c_str(), GENERIC_WRITE, 0, &sa, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
            if (hOutput == INVALID_HANDLE_VALUE) {
                std::cerr << "Error opening output file: " << command.stdout_file << std::endl; return;
            }
        }
        si.hStdOutput = hOutput;
        // --- END OF NEW LOGIC ---

        std::string command_line = command.executable;
        for (const auto& arg : command.arguments) {
            command_line += " " + arg;
        }

        if (CreateProcessA(NULL, &command_line[0], NULL, NULL, TRUE, 0, NULL, NULL, &si, &pi)) {
            processHandles.push_back(pi.hProcess);
            CloseHandle(pi.hThread);
            if (hWritePipe) CloseHandle(hWritePipe);
            if (hOutput != GetStdHandle(STD_OUTPUT_HANDLE)) CloseHandle(hOutput);
            if (hInput != GetStdHandle(STD_INPUT_HANDLE)) CloseHandle(hInput);
            hInput = hReadPipe;
        } else {
            std::cerr << "CreateProcess failed for " << command.executable << std::endl;
            if (hReadPipe) CloseHandle(hReadPipe);
            if (hWritePipe) CloseHandle(hWritePipe);
            break;
        }
    }

    for (const auto& handle : processHandles) {
        WaitForSingleObject(handle, INFINITE);
        CloseHandle(handle);
    }
}

// Overloaded version that accepts history for the history command
void execute(const std::vector<Command>& commands, const std::vector<std::string>& history) {
    if(commands.empty() || commands[0].executable.empty()) {
        return;
    }
    
    // Special handling for history command
    if(commands[0].executable == "history"){
        builtin_history(commands[0], history);
        return;
    }
    
    // For all other commands, use the regular execute function
    execute(commands);
}