#include "PrometheusService.h"
#include "../utils/PrometheusParser.h"
#include <drogon/drogon.h>
#include <iostream>
#include <chrono>

void scrapeNode(const std::string& node_id, const std::string& ip_address, int agent_port, const std::string& last_seen_str) {
    auto client = drogon::HttpClient::newHttpClient("http://" + ip_address + ":" + std::to_string(agent_port));
    auto req = drogon::HttpRequest::newHttpRequest();
    req->setPath("/metrics");
    req->setMethod(drogon::Get);

    client->sendRequest(req, [node_id, last_seen_str](drogon::ReqResult result, const drogon::HttpResponsePtr& response) {
        auto dbClient = drogon::app().getDbClient();
        if (!dbClient) return;

        if (result == drogon::ReqResult::Ok && response && response->getStatusCode() == 200) {
            std::string body(response->getBody());
            auto metrics = PrometheusParser::parse(body);

            double cpu_percent = 0.0;
            int64_t mem_used = 0, mem_total = 0;
            int64_t disk_used = 0, disk_total = 0;
            int64_t net_rx = 0, net_tx = 0;
            double load1 = 0, load5 = 0, load15 = 0;

            double mem_avail = 0;

            for (const auto& m : metrics) {
                if (m.name == "node_memory_MemTotal_bytes") mem_total = m.value;
                else if (m.name == "node_memory_MemAvailable_bytes") mem_avail = m.value;
                else if (m.name == "node_filesystem_size_bytes") disk_total += m.value;
                else if (m.name == "node_filesystem_avail_bytes") disk_used += m.value;
                else if (m.name == "node_network_receive_bytes_total") net_rx += m.value;
                else if (m.name == "node_network_transmit_bytes_total") net_tx += m.value;
                else if (m.name == "node_load1") load1 = m.value;
                else if (m.name == "node_load5") load5 = m.value;
                else if (m.name == "node_load15") load15 = m.value;
            }

            mem_used = mem_total - mem_avail;
            disk_used = disk_total - disk_used;

            Json::Value raw_json(Json::objectValue);
            Json::StreamWriterBuilder writer;
            std::string rawStr = Json::writeString(writer, raw_json);

            dbClient->execSqlAsync(
                "INSERT INTO metric_snapshots (node_id, collected_at, cpu_percent, mem_used_bytes, mem_total_bytes, disk_used_bytes, disk_total_bytes, net_rx_bytes, net_tx_bytes, load_avg_1m, load_avg_5m, load_avg_15m, raw_metrics) "
                "VALUES ($1, NOW(), $2, $3, $4, $5, $6, $7, $8, $9, $10, $11, $12)",
                [node_id](const drogon::orm::Result&) {
                    drogon::app().getDbClient()->execSqlAsync("UPDATE nodes SET status = 'online', last_seen = NOW() WHERE id = $1", [](const drogon::orm::Result&){}, [](const drogon::orm::DrogonDbException&){}, node_id);
                },
                [](const drogon::orm::DrogonDbException& e) {
                    std::cerr << "Metric insert error: " << e.base().what() << std::endl;
                },
                node_id, cpu_percent, mem_used, mem_total, disk_used, disk_total, net_rx, net_tx, load1, load5, load15, rawStr
            );

        } else {
            if (!last_seen_str.empty()) {
                dbClient->execSqlAsync("UPDATE nodes SET status = 'offline' WHERE id = $1 AND last_seen < NOW() - INTERVAL '2 minutes'", [](const drogon::orm::Result&){}, [](const drogon::orm::DrogonDbException&){}, node_id);
            }
        }
    });
}

void PrometheusService::start() {
    drogon::app().getLoop()->runEvery(std::chrono::seconds(15), []() {
        auto dbClient = drogon::app().getDbClient();
        if (!dbClient) return;

        dbClient->execSqlAsync(
            "SELECT id, ip_address, agent_port, CAST(last_seen AS TEXT) as last_seen_str FROM nodes WHERE status = 'online' OR status = 'pending'",
            [](const drogon::orm::Result& result) {
                for (auto row : result) {
                    std::string node_id = row["id"].as<std::string>();
                    std::string ip_address = row["ip_address"].as<std::string>();
                    int agent_port = row["agent_port"].as<int>();
                    std::string last_seen_str = row["last_seen_str"].isNull() ? "" : row["last_seen_str"].as<std::string>();

                    scrapeNode(node_id, ip_address, agent_port, last_seen_str);
                }
            },
            [](const drogon::orm::DrogonDbException& e) {
                std::cerr << "Scrape nodes query error: " << e.base().what() << std::endl;
            }
        );
    });
}
