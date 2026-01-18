#pragma once
#include "domain/Expense.h"

class IExpenseRepository {
public:
    virtual ~IExpenseRepository() = default;

    virtual int createExpense(const Expense& expense) = 0;

    virtual void addExpenseSplit(
        int expenseId,
        int userId,
        int amount
    ) = 0;
};
