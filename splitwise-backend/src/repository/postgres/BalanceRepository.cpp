// #include "repository/interfaces/IBalanceRepository.h"
#include "BalanceRepository.h"
#include "repository/db/Database.h"
#include "domain/Balance.h"

#include <pqxx/pqxx>
#include <vector>
#include <stdexcept>

void BalanceRepository::upsertBalance(
    int from,
    int to,
    int groupId,
    int amount
) { 
    auto& conn = Database::getConnection();
    pqxx::work txn(conn);

    txn.exec_params(
        "INSERT INTO balances (from_user, to_user, group_id, amount) "
        "VALUES ($1,$2,$3,$4) "
        "ON CONFLICT (from_user,to_user,group_id) "
        "DO UPDATE SET amount = balances.amount + EXCLUDED.amount",
        from, to, groupId, amount
    );

    txn.commit();
}

std::vector<Balance> BalanceRepository::getBalancesForUserInGroup(
    int userId,
    int groupId
) {
    auto& conn = Database::getConnection();
    pqxx::work txn(conn);

    auto res = txn.exec_params(
        "SELECT from_user, to_user, group_id, amount "
        "FROM balances "
        "WHERE group_id=$1 AND (from_user=$2 OR to_user=$2)",
        groupId, userId
    );

    std::vector<Balance> balances;
    for (auto row : res) {
        balances.push_back(Balance{
            row[0].as<int>(),
            row[1].as<int>(),
            row[2].as<int>(),
            row[3].as<int>()
        });
    }
    return balances;
}

void BalanceRepository::settleBalance(
    int from,
    int to,
    int groupId,
    int amount
) {
    auto& conn = Database::getConnection();
    pqxx::work txn(conn);

    auto res = txn.exec_params(
        "SELECT amount FROM balances "
        "WHERE from_user=$1 AND to_user=$2 AND group_id=$3",
        from, to, groupId
    );

    if (res.empty()) {
        throw std::runtime_error("No balance exists");
    }

    int current = res[0][0].as<int>();
    if (amount > current) {
        throw std::runtime_error("Settle amount exceeds balance");
    }

    int remaining = current - amount;

    if (remaining == 0) {
        txn.exec_params(
            "DELETE FROM balances "
            "WHERE from_user=$1 AND to_user=$2 AND group_id=$3",
            from, to, groupId
        );
    } else {
        txn.exec_params(
            "UPDATE balances SET amount=$4 "
            "WHERE from_user=$1 AND to_user=$2 AND group_id=$3",
            from, to, groupId, remaining
        );
    }

    txn.commit();
}
