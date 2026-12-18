#include "database.hpp"

// libpq reads PGHOST, PGDATABASE, PGUSER and PGPASSWORD.
Database::Database() {
    pqxx::work tx(connection);
    tx.exec("CREATE TABLE IF NOT EXISTS students ("
            "id INTEGER PRIMARY KEY CHECK (id > 0),"
            "name VARCHAR(100) NOT NULL, surname VARCHAR(100) NOT NULL,"
            "department VARCHAR(100) NOT NULL, email VARCHAR(100) UNIQUE NOT NULL)");
    tx.commit();
}

// An exception destroys the uncommitted transaction, rolling it back.
void Database::add(const Student& s) {
    validate(s);
    pqxx::work tx(connection);
    tx.exec_params("INSERT INTO students (id,name,surname,department,email)"
                   " VALUES ($1,$2,$3,$4,$5)", s.id,s.name,s.surname,s.department,s.email);
    tx.commit();
}

std::vector<Student> Database::list() {
    pqxx::read_transaction tx(connection);
    std::vector<Student> students;
    for (const auto& row : tx.exec("SELECT id,name,surname,department,email FROM students ORDER BY id")) {
        students.push_back({row[0].as<int>(),row[1].as<std::string>(),row[2].as<std::string>(),
                            row[3].as<std::string>(),row[4].as<std::string>()});
    }
    tx.commit();
    return students;
}
