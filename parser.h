#pragma once

#include <string>
#include <vector>

struct Command{
    std::string executable;
    std::vector<std::string> arguments;
};

std::vector<Command> parse(const std::string& input);