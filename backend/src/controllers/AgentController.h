#pragma once

#include <drogon/HttpController.h>

class AgentController : public drogon::HttpController<AgentController> {
public:
    METHOD_LIST_BEGIN
    ADD_METHOD_TO(AgentController::heartbeat, "/api/v1/agent/heartbeat", drogon::Post, "CorsFilter");
    METHOD_LIST_END

    void heartbeat(const drogon::HttpRequestPtr& req, std::function<void(const drogon::HttpResponsePtr&)>&& callback);
};
