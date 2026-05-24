#pragma once

#include <string>
#include <json/json.h>

class MetricSnapshot {
public:
    int64_t id;
    std::string node_id;
    std::string collected_at;
    double cpu_percent;
    int64_t mem_used_bytes;
    int64_t mem_total_bytes;
    int64_t disk_used_bytes;
    int64_t disk_total_bytes;
    int64_t net_rx_bytes;
    int64_t net_tx_bytes;
    double load_avg_1m;
    double load_avg_5m;
    double load_avg_15m;
    Json::Value raw_metrics;

    Json::Value toJson() const {
        Json::Value ret;
        ret["id"] = (Json::Int64)id;
        ret["node_id"] = node_id;
        ret["collected_at"] = collected_at;
        ret["cpu_percent"] = cpu_percent;
        ret["mem_used_bytes"] = (Json::Int64)mem_used_bytes;
        ret["mem_total_bytes"] = (Json::Int64)mem_total_bytes;
        ret["disk_used_bytes"] = (Json::Int64)disk_used_bytes;
        ret["disk_total_bytes"] = (Json::Int64)disk_total_bytes;
        ret["net_rx_bytes"] = (Json::Int64)net_rx_bytes;
        ret["net_tx_bytes"] = (Json::Int64)net_tx_bytes;
        ret["load_avg_1m"] = load_avg_1m;
        ret["load_avg_5m"] = load_avg_5m;
        ret["load_avg_15m"] = load_avg_15m;
        return ret;
    }
};
