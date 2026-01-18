#pragma once
#include "../domain/User.h"
#include "repository/interfaces/IUserRepository.h"
#include "repository/interfaces/IGroupRepository.h"
#include "repository/interfaces/IGroupMemberRepository.h"
#include "repository/interfaces/IBalanceRepository.h"

class GroupMemberService {
    IUserRepository* userRepo;
    IGroupRepository* groupRepo;
    IGroupMemberRepository* memberRepo;
    IBalanceRepository* balanceRepo;
public:
    GroupMemberService(IUserRepository* userRepo, IGroupRepository* groupRepo, IGroupMemberRepository* memberRepo, IBalanceRepository* balanceRepo);
    void addUserToGroup(int userId, int groupId);
    void removeUserFromGroup(int userId, int groupId);
    std::vector<User> getGroupMembers(int groupId);
};
