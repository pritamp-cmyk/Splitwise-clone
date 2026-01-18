#include "GroupMemberRepository.h"
using namespace std;
#include<pqxx/pqxx>
#include "repository/db/Database.h"
#include "../../domain/User.h"


bool GroupMemberRepository::isMember(int groupId, int userId) {
    auto& conn = Database::getConnection();
    pqxx::work txn(conn);
    auto res = txn.exec_params(
        "SELECT COUNT(1) FROM group_members WHERE group_id = $1 AND user_id = $2",
        groupId, userId
    );
    return res[0][0].as<int>() > 0;
}
void GroupMemberRepository::addMember(int groupId, int userId) {
    auto& conn = Database::getConnection();
    pqxx::work txn(conn);
    auto res = txn.exec_params(
        "INSERT INTO group_members (group_id, user_id) VALUES ($1, $2)",
        groupId, userId
    );
    txn.commit();
}

void GroupMemberRepository::removeMember(int groupId, int userId) {
    auto& conn = Database::getConnection();
    pqxx::work txn(conn);
    txn.exec_params(
        "DELETE FROM group_members WHERE group_id = $1 AND user_id = $2",
        groupId, userId
    );
    txn.commit();
}

std::vector<int> GroupMemberRepository::getMembers(int groupId) {
    auto& conn = Database::getConnection();
    pqxx::work txn(conn);

    auto res = txn.exec_params(
        "SELECT user_id FROM group_members WHERE group_id=$1",
        groupId
    );

    std::vector<int> users;
    for (auto row : res) {
        users.push_back(row[0].as<int>());
    }
    return users;
}


std::vector<User> GroupMemberRepository::getGroupMembers(int groupId) {
    auto& conn = Database::getConnection();
    pqxx::work txn(conn);

    auto res = txn.exec_params(
        "SELECT u.user_id, u.name, u.email "
        "FROM users u "
        "JOIN group_members gm ON u.user_id = gm.user_id "
        "WHERE gm.group_id = $1",
        groupId
    );

    std::vector<User> users;
    for (auto row : res) {
        users.push_back(User{
            row["user_id"].as<int>(),
            row["name"].as<std::string>(),
            row["email"].as<std::string>()
        });
    }

    return users;
}
