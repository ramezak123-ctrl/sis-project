#pragma once
#include "student.hpp"
#include <vector>

struct Command {
    std::string action;
    Student student{};
};

Command parse_command(const std::vector<std::string>& args);
