#pragma once
#include "repository/interfaces/IExpenseRepository.h"
#include "repository/interfaces/IBalanceRepository.h"
#include "repository/interfaces/IGroupMemberRepository.h"
#include "domain/ExpenseSplit.h"
#include "domain/SplitType.h"
class ExpenseService {
    IExpenseRepository* expenseRepo;
    IBalanceRepository* balanceRepo;
    IGroupMemberRepository* memberRepo;

public:
    ExpenseService(IExpenseRepository*, IBalanceRepository*, IGroupMemberRepository*);
    void addExpense(int groupId, int paidBy, int amount, SplitType splitType, const std::vector<ExpenseSplit>& splits);
};
