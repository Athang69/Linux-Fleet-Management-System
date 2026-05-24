#include "MetricsBroadcaster.h"
#include <drogon/drogon.h>
#include <chrono>

std::map<drogon::WebSocketConnectionPtr, std::string> MetricsBroadcaster::connections_;
std::mutex MetricsBroadcaster::mutex_;

void MetricsBroadcaster::start() {
    drogon::app().getLoop()->runEvery(std::chrono::seconds(5), []() {
        broadcast();
    });
}

void MetricsBroadcaster::addConnection(const drogon::WebSocketConnectionPtr& conn) {
    std::lock_guard<std::mutex> lock(mutex_);
    connections_[conn] = ""; // default to fleet-wide
}

void MetricsBroadcaster::removeConnection(const drogon::WebSocketConnectionPtr& conn) {
    std::lock_guard<std::mutex> lock(mutex_);
    connections_.erase(conn);
}

void MetricsBroadcaster::subscribe(const drogon::WebSocketConnectionPtr& conn, const std::string& node_id) {
    std::lock_guard<std::mutex> lock(mutex_);
    if (connections_.find(conn) != connections_.end()) {
        connections_[conn] = node_id;
    }
}

void MetricsBroadcaster::broadcast() {
    std::lock_guard<std::mutex> lock(mutex_);
    if (connections_.empty()) return;

    auto dbClient = drogon::app().getDbClient();
    if (!dbClient) return;

    // Fetch latest for all nodes for fleet-wide
    dbClient->execSqlAsync(
        "SELECT n.id as node_id, n.hostname, n.status, m.cpu_percent, m.mem_used_bytes, m.mem_total_bytes, m.net_rx_bytes, m.net_tx_bytes, m.load_avg_1m "
        "FROM nodes n "
        "LEFT JOIN LATERAL ( "
        "  SELECT * FROM metric_snapshots "
        "  WHERE node_id = n.id "
        "  ORDER BY collected_at DESC LIMIT 1 "
        ") m ON true "
        "WHERE n.status != 'offline'",
        [](const drogon::orm::Result& result) {
            Json::Value payload;
            payload["type"] = "metrics_update";
            
            auto now = std::chrono::system_clock::now();
            auto in_time_t = std::chrono::system_clock::to_time_t(now);
            char buf[100];
            std::strftime(buf, sizeof(buf), "%Y-%m-%dT%H:%M:%SZ", std::gmtime(&in_time_t));
            payload["timestamp"] = std::string(buf);
            
            Json::Value nodes(Json::arrayValue);
            std::map<std::string, Json::Value> nodeDetails;

            for (auto row : result) {
                Json::Value n;
                std::string nodeId = row["node_id"].as<std::string>();
                n["node_id"] = nodeId;
                n["hostname"] = row["hostname"].as<std::string>();
                n["status"] = row["status"].as<std::string>();
                n["cpu_percent"] = row["cpu_percent"].isNull() ? 0.0 : row["cpu_percent"].as<double>();
                
                int64_t mem_used = row["mem_used_bytes"].isNull() ? 0 : row["mem_used_bytes"].as<int64_t>();
                int64_t mem_total = row["mem_total_bytes"].isNull() ? 0 : row["mem_total_bytes"].as<int64_t>();
                n["mem_percent"] = mem_total > 0 ? (double)mem_used / mem_total * 100.0 : 0.0;
                
                n["net_rx_rate"] = row["net_rx_bytes"].isNull() ? 0 : row["net_rx_bytes"].as<int64_t>();
                n["net_tx_rate"] = row["net_tx_bytes"].isNull() ? 0 : row["net_tx_bytes"].as<int64_t>();
                n["load_avg_1m"] = row["load_avg_1m"].isNull() ? 0.0 : row["load_avg_1m"].as<double>();
                
                nodes.append(n);
                nodeDetails[nodeId] = n;
            }
            payload["nodes"] = nodes;

            Json::StreamWriterBuilder writer;
            std::string fleetPayloadStr = Json::writeString(writer, payload);

            // Send to clients
            std::lock_guard<std::mutex> lock(mutex_);
            for (const auto& pair : connections_) {
                if (pair.second.empty()) {
                    pair.first->send(fleetPayloadStr);
                } else {
                    if (nodeDetails.find(pair.second) != nodeDetails.end()) {
                        Json::Value specificPayload;
                        specificPayload["type"] = "node_metrics_update";
                        specificPayload["timestamp"] = payload["timestamp"];
                        specificPayload["node"] = nodeDetails[pair.second];
                        pair.first->send(Json::writeString(writer, specificPayload));
                    }
                }
            }
        },
        [](const drogon::orm::DrogonDbException& e) {
            // handle err
        }
    );
}
