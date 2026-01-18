#pragma once
#include<string>
using namespace std;
#include "../../domain/Group.h"

class IGroupRepository{
    public:
        virtual int createGroup(const Group& group) = 0;
        virtual bool existsById(int groupId)=0;
        virtual optional<Group> findById(int groupId)=0;
        virtual ~IGroupRepository() = default;
};