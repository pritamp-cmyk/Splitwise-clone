#pragma once
#include<string>
#include<vector>
using namespace std;
#include "../../domain/GroupMember.h"
#include "../../domain/User.h"
class IGroupMemberRepository{
    public:
        virtual bool isMember(int groupId, int userId)=0;
        virtual void addMember(int groupId, int userId)=0;
        virtual void removeMember(int groupId, int userId)=0;
        virtual vector<int> getMembers(int groupId)=0;
        virtual std::vector<User> getGroupMembers(int groupId) = 0;
        virtual ~IGroupMemberRepository() = default;
};