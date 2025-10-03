#pragma once
#include "parser.h"

int builtin_cd(const Command& command);
int builtin_exit(const Command& command);
int builtin_cls(const Command& command);
int builtin_ls(const Command& command);