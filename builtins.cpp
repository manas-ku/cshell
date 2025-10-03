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