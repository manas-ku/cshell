//builtins.cpp
#include "builtins.h"
#include <iostream>
#include <windows.h> // for setcurrentdirectoryA

int builtin_cd(const Command& command) {
    if(command.arguments.size() != 1){
        std::cerr << "Usage: cd <directory>" << std::endl;
        return 1;
    }

    if(!SetCurrentDirectoryA(command.arguments[0].c_str())) {
        std::cerr <<"cd: No such file or directory" << std::endl;
    }

    return 0;
}

int builtin_exit(const Command& command) {
    exit(0);
    return 0;
}

int builtin_ls(const Command& command){
    WIN32_FIND_DATAA findFileData;
    HANDLE hFind = INVALID_HANDLE_VALUE;

    hFind=FindFirstFileA(".\\*", &findFileData);

    if(hFind==INVALID_HANDLE_VALUE){
        std::cerr<<"ls:: Cannot access directory."<<std::endl;
        return 1;
    }

    do{
        std::string filename=findFileData.cFileName;
        if(filename!="."&&filename!=".."){
            if(findFileData.dwFileAttributes&FILE_ATTRIBUTE_DIRECTORY){
                std::cout<<"["<<filename<<"]"<<std::endl;
            }
            else{
                std::cout<<filename<<std::endl;
            }
        }
    }
    while(FindNextFileA(hFind, &findFileData)!=0);
    FindClose(hFind);
    return 0;
}

int builtin_cls(const Command& command){
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    if(hConsole==INVALID_HANDLE_VALUE){
        return 1;
    }

    CONSOLE_SCREEN_BUFFER_INFO csbi;
    if(!GetConsoleScreenBufferInfo(hConsole, &csbi)){
        return 1;
    }

    DWORD cellCount = csbi.dwSize.X * csbi.dwSize.Y;
    COORD homeCoords={0,0};
    DWORD count;
    if(!FillConsoleOutputCharacter(hConsole, (TCHAR)' ', cellCount, homeCoords, &count)){
        return 1;
    }
    if(!FillConsoleOutputAttribute(hConsole, csbi.wAttributes, cellCount, homeCoords, &count)){
        return 1;
    }
    SetConsoleCursorPosition(hConsole, homeCoords);
    return 0;
}

int builtin_echo(const Command& command){
    for(size_t i = 0; i < command.arguments.size(); i++){
        std::cout << command.arguments[i];
        if(i < command.arguments.size() - 1){
            std::cout << " ";
        }
    }
    std::cout << std::endl;
    return 0;
}

int builtin_pwd(const Command& command){
    char current_dir[MAX_PATH];
    if(GetCurrentDirectoryA(MAX_PATH, current_dir)){
        std::cout << current_dir << std::endl;
        return 0;
    }
    std::cerr << "pwd: Error getting current directory" << std::endl;
    return 1;
}

int builtin_mkdir(const Command& command){
    if(command.arguments.size() != 1){
        std::cerr << "Usage: mkdir <directory>" << std::endl;
        return 1;
    }
    
    if(CreateDirectoryA(command.arguments[0].c_str(), NULL)){
        return 0;
    }
    
    DWORD error = GetLastError();
    if(error == ERROR_ALREADY_EXISTS){
        std::cerr << "mkdir: Directory already exists" << std::endl;
    } else {
        std::cerr << "mkdir: Failed to create directory" << std::endl;
    }
    return 1;
}

int builtin_rmdir(const Command& command){
    if(command.arguments.size() != 1){
        std::cerr << "Usage: rmdir <directory>" << std::endl;
        return 1;
    }
    
    if(RemoveDirectoryA(command.arguments[0].c_str())){
        return 0;
    }
    
    DWORD error = GetLastError();
    if(error == ERROR_DIR_NOT_EMPTY){
        std::cerr << "rmdir: Directory not empty" << std::endl;
    } else if(error == ERROR_FILE_NOT_FOUND){
        std::cerr << "rmdir: Directory not found" << std::endl;
    } else {
        std::cerr << "rmdir: Failed to remove directory" << std::endl;
    }
    return 1;
}

int builtin_cat(const Command& command){
    if(command.arguments.empty()){
        std::cerr << "Usage: cat <file1> [file2] ..." << std::endl;
        return 1;
    }
    
    for(const auto& filename : command.arguments){
        HANDLE hFile = CreateFileA(filename.c_str(), GENERIC_READ, FILE_SHARE_READ, 
                                   NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
        
        if(hFile == INVALID_HANDLE_VALUE){
            std::cerr << "cat: Cannot open file: " << filename << std::endl;
            continue;
        }
        
        char buffer[4096];
        DWORD bytesRead;
        
        while(ReadFile(hFile, buffer, sizeof(buffer) - 1, &bytesRead, NULL) && bytesRead > 0){
            buffer[bytesRead] = '\0';
            std::cout << buffer;
        }
        
        CloseHandle(hFile);
    }
    return 0;
}

int builtin_grep(const Command& command){
    if(command.arguments.size() < 2){
        std::cerr << "Usage: grep <pattern> <file1> [file2] ..." << std::endl;
        return 1;
    }
    
    std::string pattern = command.arguments[0];
    
    for(size_t i = 1; i < command.arguments.size(); i++){
        HANDLE hFile = CreateFileA(command.arguments[i].c_str(), GENERIC_READ, 
                                   FILE_SHARE_READ, NULL, OPEN_EXISTING, 
                                   FILE_ATTRIBUTE_NORMAL, NULL);
        
        if(hFile == INVALID_HANDLE_VALUE){
            std::cerr << "grep: Cannot open file: " << command.arguments[i] << std::endl;
            continue;
        }
        
        char buffer[4096];
        DWORD bytesRead;
        std::string line;
        
        while(ReadFile(hFile, buffer, sizeof(buffer) - 1, &bytesRead, NULL) && bytesRead > 0){
            buffer[bytesRead] = '\0';
            for(DWORD j = 0; j < bytesRead; j++){
                if(buffer[j] == '\n'){
                    if(line.find(pattern) != std::string::npos){
                        std::cout << line << std::endl;
                    }
                    line.clear();
                } else {
                    line += buffer[j];
                }
            }
        }
        
        // Print last line if it doesn't end with newline
        if(!line.empty() && line.find(pattern) != std::string::npos){
            std::cout << line << std::endl;
        }
        
        CloseHandle(hFile);
    }
    return 0;
}

int builtin_history(const Command& command, const std::vector<std::string>& history){
    if(history.empty()){
        std::cout << "No commands in history" << std::endl;
        return 0;
    }
    
    int limit = history.size();
    if(!command.arguments.empty()){
        try {
            limit = std::stoi(command.arguments[0]);
            if(limit > (int)history.size()){
                limit = history.size();
            }
        } catch(...) {
            std::cerr << "history: Invalid number" << std::endl;
            return 1;
        }
    }
    
    int start = history.size() - limit;
    for(int i = start; i < (int)history.size(); i++){
        std::cout << (i + 1) << "  " << history[i] << std::endl;
    }
    return 0;
}

int builtin_help(const Command& command){
    std::cout << "\n=== CShell - Custom Shell Help ===" << std::endl;
    std::cout << "\nBuilt-in Commands:" << std::endl;
    std::cout << "  cd <dir>          - Change directory" << std::endl;
    std::cout << "  pwd               - Print working directory" << std::endl;
    std::cout << "  ls                - List directory contents" << std::endl;
    std::cout << "  mkdir <dir>       - Create directory" << std::endl;
    std::cout << "  rmdir <dir>       - Remove directory" << std::endl;
    std::cout << "  cat <file>...     - Display file contents" << std::endl;
    std::cout << "  echo <text>...    - Display text" << std::endl;
    std::cout << "  grep <pat> <file> - Search for pattern in files" << std::endl;
    std::cout << "  history [n]       - Show command history" << std::endl;
    std::cout << "  set <var>=<val>   - Set environment variable" << std::endl;
    std::cout << "  env               - Display environment variables" << std::endl;
    std::cout << "  cls               - Clear screen" << std::endl;
    std::cout << "  help              - Show this help message" << std::endl;
    std::cout << "  exit              - Exit shell" << std::endl;
    std::cout << "\nFeatures:" << std::endl;
    std::cout << "  - Pipe commands with |" << std::endl;
    std::cout << "  - Input redirection with <" << std::endl;
    std::cout << "  - Output redirection with >" << std::endl;
    std::cout << "  - Command history with Up/Down arrows" << std::endl;
    std::cout << "  - Execute external programs" << std::endl;
    std::cout << std::endl;
    return 0;
}

int builtin_set(const Command& command){
    if(command.arguments.empty()){
        std::cerr << "Usage: set <variable>=<value>" << std::endl;
        return 1;
    }
    
    std::string arg = command.arguments[0];
    size_t pos = arg.find('=');
    
    if(pos == std::string::npos){
        std::cerr << "set: Invalid format. Use: set VAR=value" << std::endl;
        return 1;
    }
    
    std::string var = arg.substr(0, pos);
    std::string value = arg.substr(pos + 1);
    
    if(!SetEnvironmentVariableA(var.c_str(), value.c_str())){
        std::cerr << "set: Failed to set environment variable" << std::endl;
        return 1;
    }
    
    return 0;
}

int builtin_env(const Command& command){
    LPCH envStrings = GetEnvironmentStringsA();
    if(envStrings == NULL){
        std::cerr << "env: Failed to get environment variables" << std::endl;
        return 1;
    }
    
    LPCH current = envStrings;
    while(*current){
        std::cout << current << std::endl;
        current += strlen(current) + 1;
    }
    
    FreeEnvironmentStringsA(envStrings);
    return 0;
}