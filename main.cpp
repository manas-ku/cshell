#include <iostream>
#include <string>
#include <vector>
#include <windows.h>
#include "parser.h"
#include "executor.h"

// Helper function to get the current cursor position
COORD GetConsoleCursorPosition(HANDLE hConsoleOutput) {
    CONSOLE_SCREEN_BUFFER_INFO cbsi;
    if (GetConsoleScreenBufferInfo(hConsoleOutput, &cbsi)) {
        return cbsi.dwCursorPosition;
    } else {
        // Return an invalid position on error
        return { -1, -1 };
    }
}

int main() {
    std::vector<std::string> history;
    int history_index = -1;

    HANDLE hConsoleIn = GetStdHandle(STD_INPUT_HANDLE);
    HANDLE hConsoleOut = GetStdHandle(STD_OUTPUT_HANDLE);

    while (true) {
        // --- Dynamic Prompt ---
        char current_dir[MAX_PATH];
        if (GetCurrentDirectoryA(MAX_PATH, current_dir)) {
            std::cout << current_dir;
        }
        std::cout << "> ";
        // --- End Prompt ---

        COORD promptPos = GetConsoleCursorPosition(hConsoleOut);
        std::string current_command = "";
        
        while (true) { // Inner loop for character-by-character input
            INPUT_RECORD inputRecord;
            DWORD eventsRead;

            if (ReadConsoleInput(hConsoleIn, &inputRecord, 1, &eventsRead) && inputRecord.EventType == KEY_EVENT && inputRecord.Event.KeyEvent.bKeyDown) {
                const auto& keyEvent = inputRecord.Event.KeyEvent;
                char c = keyEvent.uChar.AsciiChar;
                WORD keyCode = keyEvent.wVirtualKeyCode;

                if (keyCode == VK_RETURN) { // Enter key
                    std::cout << std::endl;
                    break;
                } else if (keyCode == VK_UP) { // Up arrow
                    if (!history.empty()) {
                        if (history_index == -1) {
                            history_index = history.size() - 1;
                        } else if (history_index > 0) {
                            history_index--;
                        }
                        
                        std::string old_command = current_command;
                        current_command = history[history_index];
                        SetConsoleCursorPosition(hConsoleOut, promptPos);
                        // Overwrite old text with spaces, then move cursor back
                        std::cout << std::string(old_command.length(), ' ');
                        SetConsoleCursorPosition(hConsoleOut, promptPos);
                        // Print the new command
                        std::cout << current_command;
                    }
                } else if (keyCode == VK_DOWN) { // Down arrow
                    if (history_index != -1) {
                        std::string old_command = current_command;
                        if (history_index < history.size() - 1) {
                            history_index++;
                            current_command = history[history_index];
                        } else {
                            history_index = -1;
                            current_command = "";
                        }
                        
                        SetConsoleCursorPosition(hConsoleOut, promptPos);
                        // Overwrite old text with spaces, then move cursor back
                        std::cout << std::string(old_command.length(), ' ');
                        SetConsoleCursorPosition(hConsoleOut, promptPos);
                        // Print the new command
                        std::cout << current_command;
                    }
                } else if (keyCode == VK_BACK) { // Backspace
                    if (!current_command.empty()) {
                        current_command.pop_back();
                        std::cout << "\b \b"; // Erase character from console
                    }
                } else if (isprint(c)) { // Printable character
                    history_index = -1; // Reset history navigation when user starts typing
                    current_command += c;
                    std::cout << c;
                }
            }
        }

        if (current_command.empty()) {
            continue;
        }

        if (history.empty() || history.back() != current_command) {
            history.push_back(current_command);
        }
        history_index = -1;

        std::vector<Command> commands = parse(current_command);
        execute(commands, history);
    }
    
    return 0;
}