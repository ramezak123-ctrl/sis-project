#pragma once
#include "student.hpp"
#include <pqxx/pqxx>
#include <vector>

class Database {
    pqxx::connection connection;
public:
    Database();
    void add(const Student& s);
    std::vector<Student> list();
    bool update(const Student& s);
    bool remove(int id);
};
