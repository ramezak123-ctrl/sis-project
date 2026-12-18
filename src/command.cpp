#include "command.hpp"
#include <stdexcept>

Command parse_command(const std::vector<std::string>& args) {
    if (args.empty()) throw std::invalid_argument("Missing command.");
    Command command{args.front()};
    const auto& action = command.action;
    if (action == "list" && args.size() == 1) return command;
    if (action != "add" && action != "update" && action != "delete")
        throw std::invalid_argument("Invalid command or extra arguments. Try --help.");

    auto& s = command.student;
    std::string id;
    for (size_t i = 1; i < args.size(); i += 2) {
        const auto& key = args[i];
        if (i + 1 == args.size() || args[i+1].empty() || args[i+1].rfind("--", 0) == 0)
            throw std::invalid_argument("Missing option value.");
        std::string* field;
        if (key == "--id") field = &id;
        else if (action == "delete") throw std::invalid_argument("Delete accepts only --id.");
        else if (key == "--name") field = &s.name;
        else if (key == "--surname") field = &s.surname;
        else if (key == "--dept" || key == "--department") field = &s.department;
        else if (key == "--email") field = &s.email;
        else throw std::invalid_argument("Unknown option. Try --help.");
        if (!field->empty()) throw std::invalid_argument("Repeated option.");
        *field = args[i+1];
    }
    s.id = parse_id(id);
    if (action != "delete") validate(s, action == "update");
    return command;
}
