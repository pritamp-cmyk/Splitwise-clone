#pragma once
#include <string>

struct Expense {
    int expenseId;
    int groupId;
    int paidBy;
    int amount;
    std::string description;
};
