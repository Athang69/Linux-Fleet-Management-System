#pragma once

#include <drogon/HttpController.h>

class NodeController : public drogon::HttpController<NodeController> {
public:
    METHOD_LIST_BEGIN
    ADD_METHOD_TO(NodeController::getNodes, "/api/v1/nodes", drogon::Get, "CorsFilter", "JwtFilter", "RateLimitFilter");
    ADD_METHOD_TO(NodeController::onboardNode, "/api/v1/nodes", drogon::Post, "CorsFilter", "JwtFilter", "RateLimitFilter");
    ADD_METHOD_TO(NodeController::getNode, "/api/v1/nodes/{id}", drogon::Get, "CorsFilter", "JwtFilter", "RateLimitFilter");
    ADD_METHOD_TO(NodeController::updateNode, "/api/v1/nodes/{id}", drogon::Patch, "CorsFilter", "JwtFilter", "RateLimitFilter");
    ADD_METHOD_TO(NodeController::deleteNode, "/api/v1/nodes/{id}", drogon::Delete, "CorsFilter", "JwtFilter", "RateLimitFilter");
    METHOD_LIST_END

    void getNodes(const drogon::HttpRequestPtr& req, std::function<void(const drogon::HttpResponsePtr&)>&& callback);
    void onboardNode(const drogon::HttpRequestPtr& req, std::function<void(const drogon::HttpResponsePtr&)>&& callback);
    void getNode(const drogon::HttpRequestPtr& req, std::function<void(const drogon::HttpResponsePtr&)>&& callback, std::string id);
    void updateNode(const drogon::HttpRequestPtr& req, std::function<void(const drogon::HttpResponsePtr&)>&& callback, std::string id);
    void deleteNode(const drogon::HttpRequestPtr& req, std::function<void(const drogon::HttpResponsePtr&)>&& callback, std::string id);
};
