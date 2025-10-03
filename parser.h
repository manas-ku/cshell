#pragma once

#include <string>
#include <vector>

struct Command{
    std::string executable;
    std::vector<std::string> arguments;
    std::string stdin_file;
    std::string stdout_file;
};

std::vector<Command> parse(const std::string& input);