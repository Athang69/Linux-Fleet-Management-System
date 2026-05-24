#include "CommandController.h"
#include "../services/CommandExecutorService.h"
#include "../services/NodeService.h"

void CommandController::executeCommand(const drogon::HttpRequestPtr& req, std::function<void(const drogon::HttpResponsePtr&)>&& callback, std::string id) {
    auto role = req->getAttributes()->get<std::string>("role");
    if (role != "operator" && role != "admin") {
        Json::Value ret;
        ret["error"] = "Forbidden";
        auto resp = drogon::HttpResponse::newHttpJsonResponse(ret);
        resp->setStatusCode(drogon::k403Forbidden);
        callback(resp);
        return;
    }

    auto jsonPtr = req->getJsonObject();
    if (!jsonPtr || !jsonPtr->isMember("command")) {
        Json::Value ret;
        ret["error"] = "Invalid request body";
        auto resp = drogon::HttpResponse::newHttpJsonResponse(ret);
        resp->setStatusCode(drogon::k400BadRequest);
        callback(resp);
        return;
    }

    std::string command = (*jsonPtr)["command"].asString();
    std::vector<std::string> args;
    if (jsonPtr->isMember("args") && (*jsonPtr)["args"].isArray()) {
        for (const auto& a : (*jsonPtr)["args"]) {
            args.push_back(a.asString());
        }
    }

    std::string user_id = req->getAttributes()->get<std::string>("user_id");
    std::string ip = req->peerAddr().toIp();

    CommandExecutorService::execute(id, command, args, [callback, user_id, id, ip, command](Json::Value ret) {
        // Audit log
        Json::Value details;
        details["command"] = command;
        if (ret.isMember("exit_code")) details["exit_code"] = ret["exit_code"].asInt();
        if (ret.isMember("duration_ms")) details["duration_ms"] = ret["duration_ms"].asInt();
        
        NodeService::writeAuditLog(user_id, id, "CMD_EXEC", details, ip);

        auto resp = drogon::HttpResponse::newHttpJsonResponse(ret);
        if (ret.isMember("error")) {
            resp->setStatusCode(drogon::k400BadRequest);
        }
        callback(resp);
    });
}
