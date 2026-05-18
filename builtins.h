#pragma once
#include "parser.h"
#include <vector>
#include <string>

int builtin_cd(const Command& command);
int builtin_exit(const Command& command);
int builtin_cls(const Command& command);
int builtin_ls(const Command& command);
int builtin_echo(const Command& command);
int builtin_pwd(const Command& command);
int builtin_mkdir(const Command& command);
int builtin_rmdir(const Command& command);
int builtin_cat(const Command& command);
int builtin_grep(const Command& command);
int builtin_history(const Command& command, const std::vector<std::string>& history);
int builtin_help(const Command& command);
int builtin_set(const Command& command);
int builtin_env(const Command& command);