#pragma once

#include "service/ExpenseService.h"
#include "httplib.h"

class ExpenseController {
    ExpenseService* expenseService;

public:
    explicit ExpenseController(ExpenseService* service);

    void registerRoutes(httplib::Server& server);
};
