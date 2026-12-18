#include "database.hpp"
#include <cstdlib>
#include <iostream>
#include <unistd.h>

int main() {
    if (!std::getenv("SIS_INTEGRATION")) return 77;
    try {
        pqxx::connection admin;
        std::string schema = "sis_test_" + std::to_string(getpid());
        pqxx::nontransaction setup(admin);
        setup.exec("CREATE SCHEMA " + schema);
        int status = 1;
        try {
            std::string options = "-c search_path=" + schema;
            if (setenv("PGOPTIONS", options.c_str(), 1)) throw std::runtime_error("options");
            Database db;
            Student a{2,"Ana","O'Neil","CS","a@example.org"};
            db.add(a);
            db.add({1,"Ali","Smith","Math","b@example.org"});
            auto rows = db.list();
            if (rows.size()!=2 || rows[0].id!=1 || rows[1].surname!=a.surname)
                throw std::runtime_error("insert/list");
            a.department = "Physics";
            if (!db.update(a)) throw std::runtime_error("update");
            a.email = "b@example.org";
            a.department = "History";
            bool duplicate = false;
            try { db.update(a); }
            catch (const pqxx::unique_violation&) { duplicate = true; }
            if (!duplicate || db.list().at(1).department != "Physics")
                throw std::runtime_error("rollback");
            if (!db.remove(2) || db.remove(2) || db.update(a) || db.list().size()!=1)
                throw std::runtime_error("delete");
            status = 0;
        } catch (...) { std::cerr << "CRUD or rollback check failed\n"; }
        setup.exec("DROP SCHEMA " + schema + " CASCADE");
        return status;
    } catch (...) { std::cerr << "Integration setup or cleanup failed\n"; return 1; }
}
