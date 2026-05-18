#pragma once

#include "parser.h"
#include <vector>
#include <string>

void execute(const std::vector<Command>& commands);
void execute(const std::vector<Command>& commands, const std::vector<std::string>& history);