#include "student.hpp"
#include <stdexcept>

int main(int argc, char** argv) {
    if (argc != 2) return 2;
    std::string test = argv[1];
    Student s{1,"Ana","O'Neil","Computer Science","ana@example.org"};
    if (test == "valid") { validate(s); return 0; }
    if (test == "maximum") return parse_id("2147483647") != 2147483647;
    try {
        if (test == "blank") s.name = "  ";
        else if (test == "long") s.surname.assign(101,'a');
        else if (test == "control") s.department = "a\nb";
        else if (test == "empty") s.department.clear();
        else if (test == "email") s.email = "a@@b.org";
        else if (test == "domain") s.email = "a@b";
        else if (test == "space") s.email = "a b@c.org";
        else if (test == "zero") s.id = 0;
        else if (test == "negative") parse_id("-5");
        else if (test == "overflow") parse_id("2147483648");
        else if (test == "suffix") parse_id("12x");
        else return 2;
        validate(s);
    } catch (const std::invalid_argument&) { return 0; }
    return 1;
}
