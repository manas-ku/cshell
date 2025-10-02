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