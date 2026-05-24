#include "NodeController.h"
#include "../services/NodeService.h"
#include "../config/AppConfig.h"

void NodeController::getNodes(const drogon::HttpRequestPtr& req, std::function<void(const drogon::HttpResponsePtr&)>&& callback) {
    std::string status = req->getParameter("status");
    NodeService::getNodes(status, [callback](std::vector<Node> nodes) {
        Json::Value ret(Json::arrayValue);
        for (const auto& n : nodes) {
            ret.append(n.toJson());
        }
        auto resp = drogon::HttpResponse::newHttpJsonResponse(ret);
        callback(resp);
    });
}

void NodeController::onboardNode(const drogon::HttpRequestPtr& req, std::function<void(const drogon::HttpResponsePtr&)>&& callback) {
    std::cout << "[DEBUG] NodeController::onboardNode" << std::endl;
    auto role = req->getAttributes()->get<std::string>("role");
    std::cout << "[DEBUG] Role: " << role << std::endl;
    if (role != "operator" && role != "admin") {
        std::cerr << "[ERROR] Forbidden role: " << role << std::endl;
        Json::Value ret;
        ret["error"] = "Forbidden";
        auto resp = drogon::HttpResponse::newHttpJsonResponse(ret);
        resp->setStatusCode(drogon::k403Forbidden);
        callback(resp);
        return;
    }

    auto jsonPtr = req->getJsonObject();
    if (!jsonPtr || !jsonPtr->isMember("hostname") || !jsonPtr->isMember("ip_address")) {
        std::cerr << "[ERROR] Invalid request body" << std::endl;
        Json::Value ret;
        ret["error"] = "Invalid request body";
        auto resp = drogon::HttpResponse::newHttpJsonResponse(ret);
        resp->setStatusCode(drogon::k400BadRequest);
        callback(resp);
        return;
    }

    std::string hostname = (*jsonPtr)["hostname"].asString();
    std::string ip_address = (*jsonPtr)["ip_address"].asString();
    int ssh_port = jsonPtr->isMember("ssh_port") ? (*jsonPtr)["ssh_port"].asInt() : 22;
    int agent_port = jsonPtr->isMember("agent_port") ? (*jsonPtr)["agent_port"].asInt() : 9200;
    Json::Value labels = jsonPtr->isMember("labels") ? (*jsonPtr)["labels"] : Json::Value(Json::objectValue);

    std::string user_id = req->getAttributes()->get<std::string>("user_id");
    std::string ip = req->peerAddr().toIp();

    std::cout << "[DEBUG] Calling NodeService::onboardNode for " << hostname << std::endl;
    NodeService::onboardNode(hostname, ip_address, ssh_port, agent_port, labels, user_id, ip, [callback, hostname, req](std::optional<std::string> node_id, std::optional<std::string> agent_token, std::optional<std::string> err) {
        if (err) {
            std::cerr << "[ERROR] NodeService::onboardNode failed: " << *err << std::endl;
            Json::Value ret;
            ret["error"] = *err;
            auto resp = drogon::HttpResponse::newHttpJsonResponse(ret);
            resp->setStatusCode(drogon::k500InternalServerError);
            callback(resp);
            return;
        }

        std::string host = req->getHeader("host");
        if (host.empty()) {
            host = AppConfig::getInstance().getAllowedIps()[0];
        }
        
        std::string command = "curl -fsSL http://" + host + "/onboard.sh | AGENT_TOKEN=" + *agent_token + " MANAGER_URL=http://" + host + " bash";

        std::cout << "[DEBUG] Onboarding command generated: " << command << std::endl;
        Json::Value ret;
        ret["node_id"] = *node_id;
        ret["agent_token"] = *agent_token;
        ret["onboarding_command"] = command;
        auto resp = drogon::HttpResponse::newHttpJsonResponse(ret);
        callback(resp);
    });
}

void NodeController::getNode(const drogon::HttpRequestPtr& req, std::function<void(const drogon::HttpResponsePtr&)>&& callback, std::string id) {
    NodeService::getNode(id, [callback](std::optional<Node> node) {
        if (!node) {
            Json::Value ret;
            ret["error"] = "Node not found";
            auto resp = drogon::HttpResponse::newHttpJsonResponse(ret);
            resp->setStatusCode(drogon::k404NotFound);
            callback(resp);
            return;
        }
        
        // Detailed fetch should also include last 100 metric snapshots according to prompt,
        // but it says "GET /:id - Full node object + os_info + hardware_info + Last 100 metric snapshots ordered by collected_at DESC".
        // Wait, fetching 100 snapshots inside this endpoint.
        auto dbClient = drogon::app().getDbClient();
        std::string nodeId = node->id;
        Json::Value ret = node->toJson();
        
        if (dbClient) {
            dbClient->execSqlAsync(
                "SELECT * FROM metric_snapshots WHERE node_id = $1 ORDER BY collected_at DESC LIMIT 100",
                [callback, ret](const drogon::orm::Result& result) mutable {
                    Json::Value snapshots(Json::arrayValue);
                    for (auto row : result) {
                        Json::Value snap;
                        snap["cpu_percent"] = row["cpu_percent"].as<double>();
                        snap["mem_used_bytes"] = (Json::Int64)row["mem_used_bytes"].as<int64_t>();
                        snap["mem_total_bytes"] = (Json::Int64)row["mem_total_bytes"].as<int64_t>();
                        snap["collected_at"] = row["collected_at"].as<std::string>();
                        snapshots.append(snap);
                    }
                    ret["metrics"] = snapshots;
                    auto resp = drogon::HttpResponse::newHttpJsonResponse(ret);
                    callback(resp);
                },
                [callback, ret](const drogon::orm::DrogonDbException& e) mutable {
                    ret["metrics"] = Json::Value(Json::arrayValue);
                    auto resp = drogon::HttpResponse::newHttpJsonResponse(ret);
                    callback(resp);
                },
                nodeId
            );
        } else {
            ret["metrics"] = Json::Value(Json::arrayValue);
            auto resp = drogon::HttpResponse::newHttpJsonResponse(ret);
            callback(resp);
        }
    });
}

void NodeController::updateNode(const drogon::HttpRequestPtr& req, std::function<void(const drogon::HttpResponsePtr&)>&& callback, std::string id) {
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
    if (!jsonPtr) {
        Json::Value ret;
        ret["error"] = "Invalid request body";
        auto resp = drogon::HttpResponse::newHttpJsonResponse(ret);
        resp->setStatusCode(drogon::k400BadRequest);
        callback(resp);
        return;
    }

    std::string user_id = req->getAttributes()->get<std::string>("user_id");
    std::string ip = req->peerAddr().toIp();

    NodeService::getNode(id, [callback, jsonPtr, id, user_id, ip](std::optional<Node> node) {
        if (!node) {
            Json::Value ret;
            ret["error"] = "Node not found";
            auto resp = drogon::HttpResponse::newHttpJsonResponse(ret);
            resp->setStatusCode(drogon::k404NotFound);
            callback(resp);
            return;
        }

        std::string hostname = jsonPtr->isMember("hostname") ? (*jsonPtr)["hostname"].asString() : node->hostname;
        Json::Value labels = jsonPtr->isMember("labels") ? (*jsonPtr)["labels"] : node->labels;

        NodeService::updateNode(id, hostname, labels, user_id, ip, [callback](bool success) {
            if (success) {
                Json::Value ret;
                ret["status"] = "success";
                auto resp = drogon::HttpResponse::newHttpJsonResponse(ret);
                callback(resp);
            } else {
                Json::Value ret;
                ret["error"] = "Failed to update node";
                auto resp = drogon::HttpResponse::newHttpJsonResponse(ret);
                resp->setStatusCode(drogon::k500InternalServerError);
                callback(resp);
            }
        });
    });
}

void NodeController::deleteNode(const drogon::HttpRequestPtr& req, std::function<void(const drogon::HttpResponsePtr&)>&& callback, std::string id) {
    auto role = req->getAttributes()->get<std::string>("role");
    if (role != "admin") {
        Json::Value ret;
        ret["error"] = "Forbidden";
        auto resp = drogon::HttpResponse::newHttpJsonResponse(ret);
        resp->setStatusCode(drogon::k403Forbidden);
        callback(resp);
        return;
    }

    std::string user_id = req->getAttributes()->get<std::string>("user_id");
    std::string ip = req->peerAddr().toIp();

    NodeService::deleteNode(id, user_id, ip, [callback](bool success) {
        if (success) {
            auto resp = drogon::HttpResponse::newHttpResponse();
            resp->setStatusCode(drogon::k200OK);
            callback(resp);
        } else {
            Json::Value ret;
            ret["error"] = "Failed to delete node";
            auto resp = drogon::HttpResponse::newHttpJsonResponse(ret);
            resp->setStatusCode(drogon::k500InternalServerError);
            callback(resp);
        }
    });
}
