#pragma once

#include "../interfaces/IBalanceRepository.h"

class BalanceRepository : public IBalanceRepository {
public:
    void upsertBalance(
        int from,
        int to,
        int groupId,
        int amount
    ) override;

    std::vector<Balance> getBalancesForUserInGroup(
        int userId,
        int groupId
    ) override;

    void settleBalance(
        int from,
        int to,
        int groupId,
        int amount
    ) override;
};
