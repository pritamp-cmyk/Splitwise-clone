#include "ExpenseController.h"
#include "service/ExpenseService.h"
#include "domain/SplitType.h"
#include "domain/ExpenseSplit.h"
#include "../external/json.hpp"

#include <unordered_set>
#include <vector>
#include <string>

using json = nlohmann::json;

/*
 Utility: Convert string → SplitType enum
*/
static SplitType parseSplitType(const std::string& type) {
    if (type == "EQUAL") return SplitType::EQUAL;
    if (type == "EXACT") return SplitType::EXACT;
    if (type == "PERCENTAGE") return SplitType::PERCENTAGE;
    throw std::runtime_error("Invalid split type");
}

ExpenseController::ExpenseController(ExpenseService* service)
    : expenseService(service) {}

void ExpenseController::registerRoutes(httplib::Server& server) {

    /*
     POST /expenses
     Body:
     {
       "group_id": 1,
       "paid_by": 1,
       "amount": 900,
       "description": "Goa hotel",
       "split_type": "EQUAL",
       "splits": [
         { "user_id": 1 },
         { "user_id": 2 },
         { "user_id": 3 }
       ]
     }
    */
    server.Post("/expenses",
        [this](const httplib::Request& req, httplib::Response& res) {
            try {
                auto body = json::parse(req.body);

                // REQUIRED FIELDS
                if (!body.contains("group_id") ||
                    !body.contains("paid_by") ||
                    !body.contains("amount") ||
                    !body.contains("split_type") ||
                    !body.contains("splits")) {
                    throw std::runtime_error("Missing required fields");
                }

                int groupId = body["group_id"];
                int paidBy  = body["paid_by"];
                int amount  = body["amount"];
                std::string description = body.value("description", "");

                SplitType splitType = parseSplitType(body["split_type"]);

                std::vector<ExpenseSplit> splits;
                std::unordered_set<int> seenUsers;

                for (const auto& s : body["splits"]) {
                    if (!s.contains("user_id")) {
                        throw std::runtime_error("Split missing user_id");
                    }

                    int userId = s["user_id"];
                    if (!seenUsers.insert(userId).second) {
                        throw std::runtime_error("Duplicate user in splits");
                    }

                    ExpenseSplit split;
                    split.userId = userId;
                    split.value = s.value("value", 0);

                    splits.push_back(split);
                }

                if (splits.empty()) {
                    throw std::runtime_error("At least one split is required");
                }

                expenseService->addExpense(
                    groupId,
                    paidBy,
                    amount,
                    splitType,
                    splits
                );

                res.status = 201;
                res.set_content("Expense added successfully", "text/plain");

            } catch (const std::exception& e) {
                res.status = 400;
                res.set_content(e.what(), "text/plain");
            }
        }
    );
}
