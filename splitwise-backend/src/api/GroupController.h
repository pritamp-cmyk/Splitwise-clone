#pragma once
#include "../service/GroupService.h"
#include "../service/GroupMemberService.h"
#include "../../external/httplib.h"

class GroupController{
    GroupService* groupService;
    GroupMemberService* groupMemberService;
public:
    GroupController(GroupService* gs, GroupMemberService* gms);
    void registerRoutes(httplib::Server& server);
};