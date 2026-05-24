#pragma once

#include <drogon/HttpController.h>

class CommandController : public drogon::HttpController<CommandController> {
public:
    METHOD_LIST_BEGIN
    ADD_METHOD_TO(CommandController::executeCommand, "/api/v1/nodes/{id}/commands", drogon::Post, "CorsFilter", "JwtFilter", "RateLimitFilter");
    METHOD_LIST_END

    void executeCommand(const drogon::HttpRequestPtr& req, std::function<void(const drogon::HttpResponsePtr&)>&& callback, std::string id);
};
