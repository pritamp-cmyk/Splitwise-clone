#pragma once
#include <string>
using namespace std;
#include<pqxx/pqxx>

class Database{
    public:
        static pqxx::connection& getConnection();
};