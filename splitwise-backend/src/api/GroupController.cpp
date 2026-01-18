#include "GroupController.h"
#include "../../external/json.hpp"
using json = nlohmann::json;

GroupController::GroupController(GroupService* g, GroupMemberService* gm)
    : groupService(g), groupMemberService(gm) {}

void GroupController::registerRoutes(httplib::Server& server) {

    server.Post("/groups", [this](const httplib::Request& req,
                                  httplib::Response& res) {
        try {
            auto body = json::parse(req.body);
            int id = groupService->createGroup(body["name"]);

            res.set_content(json{{"group_id", id}}.dump(),
                            "application/json");
            res.status = 201;
        } catch (...) {
            res.status = 400;
        }
    });

    server.Post(R"(/groups/(\d+)/users/(\d+))",
        [this](const httplib::Request& req, httplib::Response& res) {
            try {
                int gid = std::stoi(req.matches[1]);
                int uid = std::stoi(req.matches[2]);

                groupMemberService->addUserToGroup(uid, gid);
                res.set_content("Member added", "text/plain");
                res.status = 201;
            } catch (const std::exception& e) {
                res.status = 400;
                res.set_content(e.what(), "text/plain");
            }
        });



    server.Delete(R"(/groups/(\d+)/users/(\d+))",
    [this](const httplib::Request& req, httplib::Response& res) {
        try {
            int gid = std::stoi(req.matches[1]);
            int uid = std::stoi(req.matches[2]);

            groupMemberService->removeUserFromGroup(uid, gid);
            res.status = 204;
        } catch (const std::exception& e) {
            res.status = 400;
            res.set_content(e.what(), "text/plain");
        }
    });


    server.Get(R"(/groups/(\d+)/members)",
    [this](const httplib::Request& req, httplib::Response& res) {
        try {
            int groupId = std::stoi(req.matches[1]);

            auto members = groupMemberService->getGroupMembers(groupId);

            nlohmann::json response;
            response["group_id"] = groupId;
            response["members"] = nlohmann::json::array();

            for (const auto& u : members) {
                response["members"].push_back({
                    {"user_id", u.userId},
                    {"name", u.name},
                    {"email", u.email}
                });
            }

            res.status = 200;
            res.set_content(response.dump(), "application/json");

        } catch (const std::exception& e) {
            res.status = 400;
            res.set_content(e.what(), "text/plain");
        }
    }
);


}