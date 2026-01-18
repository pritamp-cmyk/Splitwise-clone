#pragma once
#include "../interfaces/IGroupRepository.h"
#include <optional>
using namespace std;

class GroupRepository : public IGroupRepository{
    public:
        int createGroup(const Group& group) override;
        bool existsById(int groupId) override;
        optional<Group> findById(int groupId) override;
};
