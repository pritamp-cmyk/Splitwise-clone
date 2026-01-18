#pragma once
#include "../interfaces/IGroupMemberRepository.h"
using namespace std;
#include "../../domain/User.h"
#include<vector>
class GroupMemberRepository : public IGroupMemberRepository {
   public:
   
    bool isMember(int groupId, int userId) override;
    void addMember(int groupId, int userId) override;
    void removeMember(int groupId, int userId) override;
    vector<int> getMembers(int groupId) override;
    std::vector<User> getGroupMembers(int groupId) override;
};