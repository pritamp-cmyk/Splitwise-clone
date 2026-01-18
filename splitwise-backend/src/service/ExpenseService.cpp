#include "ExpenseService.h"
#include <stdexcept>

ExpenseService::ExpenseService(
    IExpenseRepository* e,
    IBalanceRepository* b,
    IGroupMemberRepository* gm
) : expenseRepo(e), balanceRepo(b), memberRepo(gm) {}

void ExpenseService::addExpense(int groupId, int paidBy, int amount, SplitType splitType, const std::vector<ExpenseSplit>& splits) {
    if (!memberRepo->isMember(groupId, paidBy))
        throw std::runtime_error("Payer not in group");

    // HARD-CODED EQUAL SPLIT FOR DELIVERY
    std::vector<int> members = memberRepo->getMembers(groupId);
    int share = amount / members.size();

    Expense e{0, groupId, paidBy, amount, "expense"};
    expenseRepo->createExpense(e);

    if (splitType == SplitType::EQUAL) {

        int n = splits.size();
        int share = amount / n;

        for (const auto& s : splits) {
            if (s.userId != paidBy) {
                balanceRepo->upsertBalance(
                    s.userId,
                    paidBy,
                    groupId,
                    share
                );
            }
        }

    } 
    else if (splitType == SplitType::EXACT) {

        int total = 0;
        for (const auto& s : splits) total += s.value;

        if (total != amount)
            throw std::runtime_error("Exact split does not match amount");

        for (const auto& s : splits) {
            if (s.userId != paidBy) {
                balanceRepo->upsertBalance(
                    s.userId,
                    paidBy,
                    groupId,
                    s.value
                );
            }
        }

    } 
    else if (splitType == SplitType::PERCENTAGE) {

        int percentSum = 0;
        for (const auto& s : splits) percentSum += s.value;

        if (percentSum != 100)
            throw std::runtime_error("Percentage must sum to 100");

        for (const auto& s : splits) {
            int share = (amount * s.value) / 100;
            if (s.userId != paidBy) {
                balanceRepo->upsertBalance(
                    s.userId,
                    paidBy,
                    groupId,
                    share
                );
            }
        }
    }
}
