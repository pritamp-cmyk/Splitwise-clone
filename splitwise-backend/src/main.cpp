#include <iostream>

// HTTP
#include "httplib.h"

// Controllers
#include "api/UserController.h"
#include "api/GroupController.h"
#include "api/ExpenseController.h"

// Services
#include "service/UserService.h"
#include "service/GroupService.h"
#include "service/GroupMemberService.h"
#include "service/ExpenseService.h"

// Repositories
#include "repository/postgres/UserRepository.h"
#include "repository/postgres/GroupRepository.h"
#include "repository/postgres/GroupMemberRepository.h"
#include "repository/postgres/ExpenseRepository.h"
#include "repository/postgres/BalanceRepository.h"

int main() {
    httplib::Server server;

    // ---------- USER ----------
    UserRepository userRepo;
    UserService userService(&userRepo);
    UserController userController(&userService);

    // ---------- GROUP ----------
    GroupRepository groupRepo;
    GroupMemberRepository groupMemberRepo;
    BalanceRepository balanceRepo;

    GroupService groupService(&groupRepo);
    GroupMemberService groupMemberService(
        &userRepo,
        &groupRepo,
        &groupMemberRepo,
        &balanceRepo
    );

    GroupController groupController(
        &groupService,
        &groupMemberService
    );

    // ---------- EXPENSE ----------
    ExpenseRepository expenseRepo;
    ExpenseService expenseService(
        &expenseRepo,
        &balanceRepo,
        &groupMemberRepo
    );
    ExpenseController expenseController(&expenseService);

    // ---------- ROUTES ----------
    userController.registerRoutes(server);
    groupController.registerRoutes(server);
    expenseController.registerRoutes(server);

    std::cout << "Server running on port 8080...\n";
    server.listen("0.0.0.0", 8080);

    return 0;
}
