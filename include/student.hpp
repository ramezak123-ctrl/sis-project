#pragma once
#include <string>

struct Student {
    int id;
    std::string name, surname, department, email;
};

int parse_id(const std::string& text);
void validate(const Student& student, bool partial = false);
