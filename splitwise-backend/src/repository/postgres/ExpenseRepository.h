#pragma once
#include "../interfaces/IExpenseRepository.h"

class ExpenseRepository : public IExpenseRepository {
public:
    ~ExpenseRepository() override = default;

    int createExpense(const Expense& expense) override;

    void addExpenseSplit(
        int expenseId,
        int userId,
        int amount
    ) override;
};
