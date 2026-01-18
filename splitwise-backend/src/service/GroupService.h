#pragma once
#include <string>
#include "domain/Group.h"
#include "repository/interfaces/IGroupRepository.h"

class GroupService {
    IGroupRepository* groupRepo;

public:
    explicit GroupService(IGroupRepository* repo);
    int createGroup(const std::string& name);
};
