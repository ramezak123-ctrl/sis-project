#include "command.hpp"
#include <stdexcept>

int main() {
    auto add = parse_command({"add","--id","1001","--name","Ali","--surname","Yilmaz",
                              "--dept","CSE","--email","ali@example.com"});
    auto& s = add.student;
    if (add.action != "add" || s.id != 1001 || s.name != "Ali" || s.surname != "Yilmaz" ||
        s.department != "CSE" || s.email != "ali@example.com") return 1;
    auto change = parse_command({"update","--department","Computer Science","--id","1001"});
    if (change.action != "update" || change.student.department != "Computer Science" ||
        !change.student.name.empty() || change.student.id != 1001) return 1;
    if (parse_command({"list"}).action != "list") return 1;
    if (parse_command({"delete","--id","1001"}).student.id != 1001) return 1;

    const std::vector<std::vector<std::string>> invalid = {
        {"list","--id","1"}, {"delete"}, {"delete","--id","0"},
        {"delete","--id","1","--name","Ali"}, {"add","--id","1"},
        {"update","--id","1"}, {"update","--id","1","--name",""},
        {"update","--id","1","--dept","CS","--department","Math"},
        {"update","--id","1","--email","bad"}, {"update","--id","1","--other","x"},
        {"delete","--id"}, {"delete","--id","1","--id","2"}, {"unknown"}
    };
    for (const auto& args : invalid) {
        try { parse_command(args); }
        catch (const std::invalid_argument&) { continue; }
        return 1;
    }
}
