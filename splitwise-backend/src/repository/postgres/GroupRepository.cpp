#include "GroupRepository.h"
#include<pqxx/pqxx>
#include "../db/Database.h"
#include <optional>
using namespace std;

int GroupRepository::createGroup(const Group& group){
    auto& conn = Database::getConnection();
    pqxx::work txn(conn);

    auto res = txn.exec_params(
        "INSERT INTO groups (name) VALUES ($1) RETURNING group_id",
        group.name
    );
    txn.commit();
    return res[0][0].as<int>();

}

bool GroupRepository::existsById(int groupId){
    auto& conn = Database::getConnection();
    pqxx::work txn(conn);

    auto res=txn.exec_params(
        "SELECT COUNT(1) FROM groups where group_id=$1",
        groupId
    );
    txn.commit();
    return res[0][0].as<int>()>0;
}

optional<Group> GroupRepository::findById(int groupId){
     auto& conn = Database::getConnection();
    pqxx::work txn(conn);

    auto res=txn.exec_params(
        "SELECT group_id, name From groups where group_id=$1",
        groupId
    );

    if(res.empty()){
        return nullopt;
    }
    Group group;
    group.groupId = res[0][0].as<int>();
    group.name = res[0][1].as<string>();
    return group;

}

