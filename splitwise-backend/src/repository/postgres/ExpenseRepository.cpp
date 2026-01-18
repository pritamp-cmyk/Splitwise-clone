#include "repository/postgres/ExpenseRepository.h"
#include "repository/db/Database.h"
#include <pqxx/pqxx>

int ExpenseRepository::createExpense(const Expense& e) {
    auto& conn = Database::getConnection();
    pqxx::work txn(conn);

    auto res = txn.exec_params(
        "INSERT INTO expenses (group_id, paid_by, amount, description) "
        "VALUES ($1,$2,$3,$4) RETURNING expense_id",
        e.groupId, e.paidBy, e.amount, e.description
    );

    txn.commit();
    return res[0][0].as<int>();
}


void ExpenseRepository::addExpenseSplit(
    int expenseId,
    int userId,
    int amount
) {
    auto& conn = Database::getConnection();
    pqxx::work txn(conn);

    txn.exec_params(
        "INSERT INTO expense_splits (expense_id, user_id, amount) "
        "VALUES ($1,$2,$3)",
        expenseId, userId, amount
    );

    txn.commit();
}