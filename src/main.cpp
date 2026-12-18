#include "command.hpp"
#include "database.hpp"
#include <iostream>

std::string ask(const char* prompt) {
    std::cout << prompt;
    std::string value;
    std::getline(std::cin, value);
    return value;
}

int run(Database& db, const Command& command) {
    const auto& action = command.action;
    const auto& s = command.student;
    if (action == "list") {
        std::cout << "ID | Name | Surname | Department | Email\n";
        for (const auto& row : db.list())
            std::cout << row.id << " | " << row.name << " | " << row.surname
                      << " | " << row.department << " | " << row.email << '\n';
    } else if (action == "add") {
        db.add(s);
        std::cout << "Added.\n";
    } else {
        bool found = action == "delete" ? db.remove(s.id) : db.update(s);
        if (!found) {
            std::cerr << "ID not found.\n";
            return 1;
        }
        std::cout << (action == "delete" ? "Deleted.\n" : "Updated.\n");
    }
    std::clog << "[info] " << action << " handled\n";
    return 0;
}

void menu(Database& db) {
    while (std::cin) {
        auto action = ask("sis [add/list/update/delete/quit]> ");
        if (!std::cin || action == "quit") break;
        try {
            Command command{action};
            if (action == "add" || action == "update" || action == "delete") {
                auto& s = command.student;
                s.id = parse_id(ask("ID: "));
                if (action == "delete") {
                    if (ask("Type yes to delete: ") != "yes") {
                        std::cout << "Cancelled.\n";
                        continue;
                    }
                } else {
                    s.name = ask("Name: ");
                    s.surname = ask("Surname: ");
                    s.department = ask("Department: ");
                    s.email = ask("Email: ");
                    validate(s);
                }
            } else if (action != "list") {
                throw std::invalid_argument("Unknown command.");
            }
            run(db, command);
        } catch (const std::invalid_argument& error) {
            std::cerr << "[warning] " << error.what() << '\n';
        } catch (const pqxx::unique_violation&) {
            std::cerr << "[warning] ID or email already exists.\n";
        } catch (const pqxx::sql_error&) {
            std::cerr << "[error] SQL operation failed.\n";
        }
    }
}

int main(int argc, char** argv) {
    try {
        if (argc == 1) {
            Database db;
            menu(db);
            return 0;
        }
        std::vector<std::string> args(argv + 1, argv + argc);
        if (argc == 2 && (args[0] == "--help" || args[0] == "-h")) {
            std::cout << "sis (interactive)\n"
                         "sis add --id N --name NAME --surname SURNAME --dept DEPT --email EMAIL\n"
                         "sis list\n"
                         "sis update --id N [--name NAME] [--surname SURNAME] [--dept DEPT] [--email EMAIL]\n"
                         "sis delete --id N (no confirmation)\n";
            return 0;
        }
        auto command = parse_command(args);
        Database db;
        return run(db, command);
    } catch (const std::invalid_argument& error) {
        std::cerr << "[error] " << error.what() << '\n';
        return 2;
    } catch (const pqxx::unique_violation&) {
        std::cerr << "[error] ID or email already exists.\n";
    } catch (const std::exception&) {
        std::cerr << "[error] Database connection or operation failed.\n";
    }
    return 1;
}
