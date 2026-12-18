#include "student.hpp"
#include <charconv>
#include <stdexcept>

int parse_id(const std::string& text) {
    int id = 0;
    auto end = text.data() + text.size();
    auto result = std::from_chars(text.data(), end, id);
    if (result.ec != std::errc{} || result.ptr != end || id <= 0)
        throw std::invalid_argument("Enter a positive integer ID.");
    return id;
}

void validate(const Student& s) {
    if (s.id <= 0) throw std::invalid_argument("Invalid ID.");
    for (auto field : {&s.name, &s.surname, &s.department, &s.email}) {
        if (field->size() > 100 || field->find_first_not_of(' ') == std::string::npos)
            throw std::invalid_argument("Fields require 1-100 bytes and cannot be blank.");
        for (unsigned char c : *field)
            if (c < 32 || c == 127) throw std::invalid_argument("Control character.");
    }
    const auto& e = s.email;
    auto at = e.find('@');
    auto dot = e.rfind('.');
    if (at == std::string::npos || at == 0 || at != e.rfind('@') ||
        dot == std::string::npos || dot <= at + 1 || dot == e.size()-1 ||
        e.find(' ') != std::string::npos || e.find("..") != std::string::npos ||
        e[0] == '.' || e[at-1] == '.' || e[at+1] == '.')
        throw std::invalid_argument("Expected an email like name@example.org.");
}
