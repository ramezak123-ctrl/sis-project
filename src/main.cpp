#include "database.hpp"
#include <iostream>

std::string ask(const char* prompt) {
    std::cout << prompt;
    std::string value;
    std::getline(std::cin, value);
    return value;
}

void run(Database& db, const std::string& command) {
    if (command == "list") {
        std::cout << "ID | Name | Surname | Department | Email\n";
        for (const auto& s : db.list())
            std::cout << s.id << " | " << s.name << " | " << s.surname
                      << " | " << s.department << " | " << s.email << '\n';
        return;
    }
    if (command != "add" && command != "update" && command != "delete")
        throw std::invalid_argument("Unknown command.");
    int id = parse_id(ask("ID: "));
    if (command == "delete") {
        if (ask("Type yes to delete: ") != "yes") {
            std::cout << "Cancelled.\n";
            return;
        }
        std::cout << (db.remove(id) ? "Deleted." : "ID not found.") << '\n';
        return;
    }
    Student s{id, ask("Name: "), ask("Surname: "), ask("Department: "), ask("Email: ")};
    if (command == "add") {
        db.add(s);
        std::cout << "Added.\n";
    } else {
        std::cout << (db.update(s) ? "Updated." : "ID not found.") << '\n';
    }
}
