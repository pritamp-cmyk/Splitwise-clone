#include "UserRepository.h"
#include "../db/Database.h"
#include <pqxx/pqxx>

int UserRepository::createUser(const User& user) {
    auto& conn = Database::getConnection();
    pqxx::work txn(conn);

    auto result = txn.exec_params(
        "INSERT INTO users (name, email) VALUES ($1, $2) RETURNING user_id",
        user.name,
        user.email
    );

    txn.commit();
    return result[0][0].as<int>();
}

bool UserRepository::existsByEmail(const std::string& email) {
    auto& conn = Database::getConnection();
    pqxx::work txn(conn);

    auto result = txn.exec_params(
        "SELECT COUNT(1) FROM users WHERE email = $1",
        email
    );

    return result[0][0].as<int>() > 0;
}

bool UserRepository::existsById(int userId) {
    auto& conn = Database::getConnection();
    pqxx::work txn(conn);

    auto result = txn.exec_params(
        "SELECT COUNT(1) FROM users WHERE user_id = $1",
        userId
    );

    return result[0][0].as<int>() > 0;
}

std::optional<User> UserRepository::findById(int userId) {
    auto& conn = Database::getConnection();
    pqxx::work txn(conn);

    auto result = txn.exec_params(
        "SELECT user_id, name, email FROM users WHERE user_id = $1",
        userId
    );

    if (result.empty()) {
        return std::nullopt;
    }

    User user;
    user.userId = result[0][0].as<int>();
    user.name   = result[0][1].as<std::string>();
    user.email  = result[0][2].as<std::string>();

    return user;
}
