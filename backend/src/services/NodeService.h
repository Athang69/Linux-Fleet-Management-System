#pragma once

#include "../models/Node.h"
#include <drogon/drogon.h>
#include <vector>
#include <optional>

class NodeService {
public:
    static void getNodes(const std::string& status_filter, std::function<void(std::vector<Node>)> callback);
    static void onboardNode(const std::string& hostname, const std::string& ip_address, int ssh_port, int agent_port, const Json::Value& labels, const std::string& user_id, const std::string& ip, std::function<void(std::optional<std::string>, std::optional<std::string>, std::optional<std::string>)> callback); // returns node_id, agent_token, error
    static void getNode(const std::string& node_id, std::function<void(std::optional<Node>)> callback);
    static void updateNode(const std::string& node_id, const std::string& hostname, const Json::Value& labels, const std::string& user_id, const std::string& ip, std::function<void(bool)> callback);
    static void deleteNode(const std::string& node_id, const std::string& user_id, const std::string& ip, std::function<void(bool)> callback);
    static void writeAuditLog(const std::string& user_id, const std::string& node_id, const std::string& action, const Json::Value& details, const std::string& ip);
};
