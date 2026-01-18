#include "UserController.h"
#include "../../external/json.hpp"
#include <string>

using json = nlohmann::json;

UserController::UserController(UserService* service)
    : userService(service) {}

void UserController::registerRoutes(httplib::Server& server) {
    server.Get("/health", [](const httplib::Request&, httplib::Response& res) {
    res.set_content("OK", "text/plain");
});

    server.Post("/users", [this](const httplib::Request& req,
                                  httplib::Response& res) {
        try {
            auto body = json::parse(req.body);
            int id = userService->createUser(
                body["name"], body["email"]
            );

            res.set_content(
                json{{"user_id", id}}.dump(),
                "application/json"
            );
            res.status = 201;
        } catch (const std::exception& e) {
            res.status = 400;
            res.set_content(e.what(), "text/plain");
        }
    });

    server.Get(R"(/users/(\d+))",
        [this](const httplib::Request& req,
               httplib::Response& res) {
            try {
                int id = std::stoi(req.matches[1]);
                User user = userService->getUser(id);

                res.set_content(
                    json{
                        {"user_id", user.userId},
                        {"name", user.name},
                        {"email", user.email}
                    }.dump(),
                    "application/json"
                );
                res.status = 200;
            } catch (const std::exception& e) {
                res.status = 404;
                res.set_content(e.what(), "text/plain");
            }
        });
}
