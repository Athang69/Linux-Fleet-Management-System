#include "AuthController.h"
#include "../services/AuthService.h"
#include <iostream>

void AuthController::login(const drogon::HttpRequestPtr& req, std::function<void(const drogon::HttpResponsePtr&)>&& callback) {
    auto jsonPtr = req->getJsonObject();
    if (!jsonPtr || !jsonPtr->isMember("username") || !jsonPtr->isMember("password")) {
        std::cerr << "[AUTH] Login failed: Invalid request body" << std::endl;
        Json::Value ret;
        ret["error"] = "Invalid request body";
        auto resp = drogon::HttpResponse::newHttpJsonResponse(ret);
        resp->setStatusCode(drogon::k400BadRequest);
        callback(resp);
        return;
    }

    std::string username = (*jsonPtr)["username"].asString();
    std::string password = (*jsonPtr)["password"].asString();
    
    std::cout << "[AUTH] Login attempt for user: " << username << std::endl;

    AuthService::authenticate(username, password, [callback, username](std::optional<User> userOpt) {
        if (!userOpt) {
            std::cerr << "[AUTH] Authentication failed for user: " << username << std::endl;
            Json::Value ret;
            ret["error"] = "Invalid username or password";
            auto resp = drogon::HttpResponse::newHttpJsonResponse(ret);
            resp->setStatusCode(drogon::k401Unauthorized);
            callback(resp);
            return;
        }

        User user = *userOpt;
        std::cout << "[AUTH] Authenticated successfully: " << username << " (" << user.id << ")" << std::endl;

        AuthService::createSession(user, [callback, user](std::string token) {
            if (token.empty()) {
                std::cerr << "[AUTH] Redis session creation failed for user: " << user.username << std::endl;
                Json::Value ret;
                ret["error"] = "Session creation failed";
                auto resp = drogon::HttpResponse::newHttpJsonResponse(ret);
                resp->setStatusCode(drogon::k500InternalServerError);
                callback(resp);
                return;
            }

            Json::Value ret;
            ret["token"] = token;
            ret["user"] = user.toJson();
            auto resp = drogon::HttpResponse::newHttpJsonResponse(ret);
            std::cout << "[AUTH] Session created and token returned for user: " << user.username << std::endl;
            callback(resp);
        });
    });
}

void AuthController::logout(const drogon::HttpRequestPtr& req, std::function<void(const drogon::HttpResponsePtr&)>&& callback) {
    std::string userId = req->getAttributes()->get<std::string>("user_id");
    AuthService::removeSession(userId, [callback](bool success) {
        auto resp = drogon::HttpResponse::newHttpResponse();
        resp->setStatusCode(drogon::k200OK);
        callback(resp);
    });
}

void AuthController::me(const drogon::HttpRequestPtr& req, std::function<void(const drogon::HttpResponsePtr&)>&& callback) {
    std::string userId = req->getAttributes()->get<std::string>("user_id");
    std::string username = req->getAttributes()->get<std::string>("username");
    std::string role = req->getAttributes()->get<std::string>("role");
    Json::Value ret;
    ret["id"] = userId;
    ret["username"] = username;
    ret["role"] = role;
    auto resp = drogon::HttpResponse::newHttpJsonResponse(ret);
    callback(resp);
}
