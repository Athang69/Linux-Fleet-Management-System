#pragma once

#include <drogon/HttpController.h>

class AuthController : public drogon::HttpController<AuthController> {
public:
    METHOD_LIST_BEGIN
    ADD_METHOD_TO(AuthController::login, "/api/v1/auth/login", drogon::Post, "CorsFilter", "RateLimitFilter");
    ADD_METHOD_TO(AuthController::logout, "/api/v1/auth/logout", drogon::Post, "CorsFilter", "JwtFilter", "RateLimitFilter");
    ADD_METHOD_TO(AuthController::me, "/api/v1/auth/me", drogon::Get, "CorsFilter", "JwtFilter", "RateLimitFilter");
    METHOD_LIST_END

    void login(const drogon::HttpRequestPtr& req, std::function<void(const drogon::HttpResponsePtr&)>&& callback);
    void logout(const drogon::HttpRequestPtr& req, std::function<void(const drogon::HttpResponsePtr&)>&& callback);
    void me(const drogon::HttpRequestPtr& req, std::function<void(const drogon::HttpResponsePtr&)>&& callback);
};
