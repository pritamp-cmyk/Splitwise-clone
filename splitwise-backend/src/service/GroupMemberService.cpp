#include "GroupMemberService.h"
#include <stdexcept>

GroupMemberService::GroupMemberService(
    IUserRepository* u,
    IGroupRepository* g,
    IGroupMemberRepository* gm,
    IBalanceRepository* b)
    : userRepo(u), groupRepo(g), memberRepo(gm), balanceRepo(b) {}

void GroupMemberService::addUserToGroup(int userId, int groupId) {
    if (!userRepo->existsById(userId))
        throw std::runtime_error("User does not exist");

    if (!groupRepo->existsById(groupId))
        throw std::runtime_error("Group does not exist");

    if (memberRepo->isMember(groupId, userId))
        throw std::runtime_error("User already in group");

    memberRepo->addMember(groupId, userId);
}

// remove user from group
void GroupMemberService::removeUserFromGroup(int userId, int groupId) {
    if (!userRepo->existsById(userId))
        throw std::runtime_error("User does not exist");

    if (!groupRepo->existsById(groupId))
        throw std::runtime_error("Group does not exist");

    if (!memberRepo->isMember(groupId, userId))
        throw std::runtime_error("User is not a member of the group");

    auto balances =
        balanceRepo->getBalancesForUserInGroup(userId, groupId);

    if (!balances.empty()) {
        throw std::runtime_error(
            "User has unsettled balances"
        );
    }


    memberRepo->removeMember(groupId, userId);
}
std::vector<User> GroupMemberService::getGroupMembers(int groupId) {
    return memberRepo->getGroupMembers(groupId);
}
