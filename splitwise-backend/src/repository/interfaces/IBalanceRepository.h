#pragma once
#include "domain/Balance.h"
#include <vector>

class IBalanceRepository {
public:
    virtual void upsertBalance(int from, int to, int groupId, int amount) = 0;
    virtual std::vector<Balance> getBalancesForUserInGroup(
        int userId,
        int groupId
    ) = 0;

    // 🔥 REQUIRED NOW
    virtual void settleBalance(
        int fromUser,
        int toUser,
        int groupId,
        int amount
    ) = 0;
    virtual ~IBalanceRepository() = default;
};
