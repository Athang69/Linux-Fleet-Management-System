#pragma once

#include <drogon/HttpController.h>

class AuditController : public drogon::HttpController<AuditController> {
public:
    METHOD_LIST_BEGIN
    ADD_METHOD_TO(AuditController::getAuditLogs, "/api/v1/audit", drogon::Get, "CorsFilter", "JwtFilter", "RateLimitFilter");
    METHOD_LIST_END

    void getAuditLogs(const drogon::HttpRequestPtr& req, std::function<void(const drogon::HttpResponsePtr&)>&& callback);
};
