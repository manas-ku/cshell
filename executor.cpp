#include "executor.h"
#include "builtins.h"
#include <iostream>
#include <windows.h> // The Windows API header

void execute(const std::vector<Command>& commands) {
    //only executing first command.
    if(commands.empty()){
        return;
    }

    // Handle single built-in commands first
    if(commands.size()==1){
        const auto& command =commands[0];
        if(command.executable.empty()){
            return;
        }
        if(command.executable=="cd"){
            builtin_cd(command);
        }
        if(command.executable=="exit"){
            builtin_exit(command);
            return;
        }
    }
    // Pipe execution logic

    HANDLE hInput = GetStdHandle(STD_INPUT_HANDLE);
    

    // Windows require the command and arguments to be in a single mutable string.
    std::string command_line = command.executable;
    for(const auto& arg: command.arguments) {
        command_line +=" " + arg;
    }

    //These are two essential structs for CreateProcess
    STARTUPINFOA si;
    PROCESS_INFORMATION pi;

    //Initialize the structs to zero
    ZeroMemory(&si, sizeof(si));
    si.cb = sizeof(si);
    ZeroMemory(&pi, sizeof(pi));

    // Create the new process
     bool success = CreateProcessA(
        NULL,                   // Application name (use NULL and specify in command line)
        &command_line[0],       // The full command line as a mutable char array
        NULL,                   // Process handle not inheritable
        NULL,                   // Thread handle not inheritable
        FALSE,                  // Set handle inheritance to FALSE
        0,                      // No creation flags
        NULL,                   // Use parent's environment block
        NULL,                   // Use parent's starting directory 
        &si,                    // Pointer to STARTUPINFO structure
        &pi                     // Pointer to PROCESS_INFORMATION structure
    );
    if(!success) {
        std::cerr << "Failed to create process." <<std::endl;
        return;
    }
    // wait until the child process exits.
    WaitForSingleObject(pi.hProcess, INFINITE);

    //close process and thread handles
    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);
}