#include "Database.h"
#include<pqxx/pqxx>
using namespace std;
pqxx::connection& Database::getConnection() {
    static pqxx::connection conn(
        "host=localhost "
        "port=5433 "
        "dbname=splitwise_db "
        "user=splitwise_user "
        "password=splitwise_pass"
    );
    return conn;
}
