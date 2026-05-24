#include "NodeService.h"
#include "../utils/CryptoUtils.h"
#include "../config/AppConfig.h"
#include <chrono>
#include <iostream>

void NodeService::writeAuditLog(const std::string& user_id, const std::string& node_id, const std::string& action, const Json::Value& details, const std::string& ip) {
    auto dbClient = drogon::app().getDbClient();
    if (!dbClient) return;

    Json::StreamWriterBuilder writer;
    std::string detailsStr = Json::writeString(writer, details);

    dbClient->execSqlAsync(
        "INSERT INTO audit_logs (user_id, node_id, action, details, ip_address) VALUES ($1, $2, $3, $4, $5)",
        [](const drogon::orm::Result& result) {},
        [](const drogon::orm::DrogonDbException& e) {
            std::cerr << "Audit log error: " << e.base().what() << std::endl;
        },
        user_id, node_id, action, detailsStr, ip);
}

void NodeService::getNodes(const std::string& status_filter, std::function<void(std::vector<Node>)> callback) {
    auto dbClient = drogon::app().getDbClient();
    if (!dbClient) {
        callback({});
        return;
    }

    std::string sql = 
        "SELECT n.*, m.cpu_percent, m.mem_used_bytes "
        "FROM nodes n "
        "LEFT JOIN LATERAL ( "
        "  SELECT cpu_percent, mem_used_bytes "
        "  FROM metric_snapshots "
        "  WHERE node_id = n.id "
        "  ORDER BY collected_at DESC LIMIT 1 "
        ") m ON true";

    if (!status_filter.empty()) {
        sql += " WHERE n.status = $1";
    }

    auto cb = [callback](const drogon::orm::Result& result) {
        std::vector<Node> nodes;
        for (auto row : result) {
            Node n;
            n.id = row["id"].as<std::string>();
            n.hostname = row["hostname"].as<std::string>();
            n.ip_address = row["ip_address"].as<std::string>();
            n.ssh_port = row["ssh_port"].as<int>();
            n.agent_port = row["agent_port"].as<int>();
            n.status = row["status"].as<std::string>();
            if (!row["last_seen"].isNull()) n.last_seen = row["last_seen"].as<std::string>();
            
            if (!row["cpu_percent"].isNull()) n.cpu_percent = row["cpu_percent"].as<double>();
            if (!row["mem_used_bytes"].isNull()) n.mem_used_bytes = row["mem_used_bytes"].as<int64_t>();
            
            nodes.push_back(n);
        }
        callback(nodes);
    };

    auto errCb = [callback](const drogon::orm::DrogonDbException& e) {
        std::cerr << "Get nodes error: " << e.base().what() << std::endl;
        callback({});
    };

    if (!status_filter.empty()) {
        dbClient->execSqlAsync(sql, cb, errCb, status_filter);
    } else {
        dbClient->execSqlAsync(sql, cb, errCb);
    }
}

void NodeService::onboardNode(const std::string& hostname, const std::string& ip_address, int ssh_port, int agent_port, const Json::Value& labels, const std::string& user_id, const std::string& ip, std::function<void(std::optional<std::string>, std::optional<std::string>, std::optional<std::string>)> callback) {
    auto dbClient = drogon::app().getDbClient();
    if (!dbClient) {
        callback(std::nullopt, std::nullopt, "DB connection error");
        return;
    }

    std::string secret = AppConfig::getInstance().getJwtSecret();
    auto now = std::to_string(std::chrono::system_clock::now().time_since_epoch().count());
    std::string tokenData = hostname + ip_address + now;
    std::string agent_token = CryptoUtils::base64Encode(CryptoUtils::hmacSha256(tokenData, secret));

    Json::StreamWriterBuilder writer;
    std::string labelsStr = Json::writeString(writer, labels);

    dbClient->execSqlAsync(
        "INSERT INTO nodes (hostname, ip_address, ssh_port, agent_port, agent_token, labels, status, onboarded_by) "
        "VALUES ($1, $2, $3, $4, $5, $6, 'pending', $7) RETURNING id",
        [callback, agent_token, user_id, ip](const drogon::orm::Result& result) {
            if (result.empty()) {
                callback(std::nullopt, std::nullopt, "Failed to insert node");
                return;
            }
            std::string node_id = result[0]["id"].as<std::string>();
            
            Json::Value details;
            details["action"] = "NODE_ONBOARD";
            writeAuditLog(user_id, node_id, "NODE_ONBOARD", details, ip);
            
            callback(node_id, agent_token, std::nullopt);
        },
        [callback](const drogon::orm::DrogonDbException& e) {
            std::cerr << "Insert node error: " << e.base().what() << std::endl;
            callback(std::nullopt, std::nullopt, std::string(e.base().what()));
        },
        hostname, ip_address, ssh_port, agent_port, agent_token, labelsStr, user_id);
}

void NodeService::getNode(const std::string& node_id, std::function<void(std::optional<Node>)> callback) {
    auto dbClient = drogon::app().getDbClient();
    if (!dbClient) {
        callback(std::nullopt);
        return;
    }

    dbClient->execSqlAsync(
        "SELECT * FROM nodes WHERE id = $1",
        [callback](const drogon::orm::Result& result) {
            if (result.empty()) {
                callback(std::nullopt);
                return;
            }
            auto row = result[0];
            Node n;
            n.id = row["id"].as<std::string>();
            n.hostname = row["hostname"].as<std::string>();
            n.ip_address = row["ip_address"].as<std::string>();
            n.ssh_port = row["ssh_port"].as<int>();
            n.agent_port = row["agent_port"].as<int>();
            n.status = row["status"].as<std::string>();
            if (!row["last_seen"].isNull()) n.last_seen = row["last_seen"].as<std::string>();
            
            Json::CharReaderBuilder reader;
            std::string errs;
            if (!row["os_info"].isNull()) {
                std::string osStr = row["os_info"].as<std::string>();
                std::istringstream s(osStr);
                Json::parseFromStream(reader, s, &n.os_info, &errs);
            }
            if (!row["hardware_info"].isNull()) {
                std::string hwStr = row["hardware_info"].as<std::string>();
                std::istringstream s(hwStr);
                Json::parseFromStream(reader, s, &n.hardware_info, &errs);
            }
            if (!row["labels"].isNull()) {
                std::string lblStr = row["labels"].as<std::string>();
                std::istringstream s(lblStr);
                Json::parseFromStream(reader, s, &n.labels, &errs);
            }
            
            callback(n);
        },
        [callback](const drogon::orm::DrogonDbException& e) {
            callback(std::nullopt);
        },
        node_id);
}

void NodeService::updateNode(const std::string& node_id, const std::string& hostname, const Json::Value& labels, const std::string& user_id, const std::string& ip, std::function<void(bool)> callback) {
    auto dbClient = drogon::app().getDbClient();
    if (!dbClient) {
        callback(false);
        return;
    }

    Json::StreamWriterBuilder writer;
    std::string labelsStr = Json::writeString(writer, labels);

    dbClient->execSqlAsync(
        "UPDATE nodes SET hostname = $1, labels = $2 WHERE id = $3",
        [callback, user_id, node_id, ip](const drogon::orm::Result& result) {
            Json::Value details;
            details["action"] = "NODE_UPDATE";
            writeAuditLog(user_id, node_id, "NODE_UPDATE", details, ip);
            callback(true);
        },
        [callback](const drogon::orm::DrogonDbException& e) {
            callback(false);
        },
        hostname, labelsStr, node_id);
}

void NodeService::deleteNode(const std::string& node_id, const std::string& user_id, const std::string& ip, std::function<void(bool)> callback) {
    auto dbClient = drogon::app().getDbClient();
    if (!dbClient) {
        callback(false);
        return;
    }

    dbClient->execSqlAsync(
        "UPDATE nodes SET status = 'offline' WHERE id = $1",
        [callback, user_id, node_id, ip](const drogon::orm::Result& result) {
            Json::Value details;
            details["action"] = "NODE_DELETE";
            writeAuditLog(user_id, node_id, "NODE_DELETE", details, ip);
            callback(true);
        },
        [callback](const drogon::orm::DrogonDbException& e) {
            callback(false);
        },
        node_id);
}
