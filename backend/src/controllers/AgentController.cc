#include "AgentController.h"
#include <drogon/drogon.h>

void AgentController::heartbeat(const drogon::HttpRequestPtr& req, std::function<void(const drogon::HttpResponsePtr&)>&& callback) {
    std::string token = req->getHeader("X-Agent-Token");
    if (token.empty()) {
        auto resp = drogon::HttpResponse::newHttpResponse();
        resp->setStatusCode(drogon::k401Unauthorized);
        callback(resp);
        return;
    }

    auto jsonPtr = req->getJsonObject();
    if (!jsonPtr) {
        auto resp = drogon::HttpResponse::newHttpResponse();
        resp->setStatusCode(drogon::k400BadRequest);
        callback(resp);
        return;
    }

    auto dbClient = drogon::app().getDbClient();
    if (!dbClient) {
        auto resp = drogon::HttpResponse::newHttpResponse();
        resp->setStatusCode(drogon::k500InternalServerError);
        callback(resp);
        return;
    }

    Json::StreamWriterBuilder writer;
    std::string osInfoStr = "{}";
    if (jsonPtr->isMember("os_info")) {
        osInfoStr = Json::writeString(writer, (*jsonPtr)["os_info"]);
    }

    dbClient->execSqlAsync(
        "UPDATE nodes SET status = 'online', last_seen = NOW(), os_info = $1 WHERE agent_token = $2 RETURNING id",
        [callback](const drogon::orm::Result& result) {
            if (result.empty()) {
                auto resp = drogon::HttpResponse::newHttpResponse();
                resp->setStatusCode(drogon::k401Unauthorized);
                callback(resp);
                return;
            }
            auto resp = drogon::HttpResponse::newHttpResponse();
            resp->setStatusCode(drogon::k200OK);
            callback(resp);
        },
        [callback](const drogon::orm::DrogonDbException& e) {
            auto resp = drogon::HttpResponse::newHttpResponse();
            resp->setStatusCode(drogon::k500InternalServerError);
            callback(resp);
        },
        osInfoStr, token
    );
}
