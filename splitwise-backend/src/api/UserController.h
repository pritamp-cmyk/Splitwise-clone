#pragma once
#include "../service/UserService.h"
#include "../../external/httplib.h"

class UserController {
    UserService* userService;

public:
    explicit UserController(UserService* service);
    void registerRoutes(httplib::Server& server);
};
