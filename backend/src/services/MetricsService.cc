#include "MetricsService.h"
#include "../config/AppConfig.h"

void MetricsService::getFleetSummary(std::function<void(Json::Value)> callback) {
    auto dbClient = drogon::app().getDbClient();
    if (!dbClient) {
        callback(Json::Value());
        return;
    }

    std::string sql = 
        "SELECT "
        "COUNT(*) as total_nodes, "
        "SUM(CASE WHEN n.status = 'online' THEN 1 ELSE 0 END) as online_count, "
        "SUM(CASE WHEN n.status = 'offline' THEN 1 ELSE 0 END) as offline_count, "
        "AVG(m.cpu_percent) as avg_cpu_percent, "
        "AVG(CAST(m.mem_used_bytes AS FLOAT) / NULLIF(m.mem_total_bytes, 0)) * 100 as avg_mem_percent "
        "FROM nodes n "
        "LEFT JOIN LATERAL ( "
        "  SELECT cpu_percent, mem_used_bytes, mem_total_bytes "
        "  FROM metric_snapshots "
        "  WHERE node_id = n.id "
        "  ORDER BY collected_at DESC LIMIT 1 "
        ") m ON true";

    dbClient->execSqlAsync(
        sql,
        [callback](const drogon::orm::Result& result) {
            Json::Value ret;
            if (result.empty()) {
                ret["total_nodes"] = 0;
                ret["online_count"] = 0;
                ret["offline_count"] = 0;
                ret["avg_cpu_percent"] = 0.0;
                ret["avg_mem_percent"] = 0.0;
            } else {
                auto row = result[0];
                ret["total_nodes"] = row["total_nodes"].as<int>();
                ret["online_count"] = row["online_count"].as<int>();
                ret["offline_count"] = row["offline_count"].as<int>();
                ret["avg_cpu_percent"] = row["avg_cpu_percent"].isNull() ? 0.0 : row["avg_cpu_percent"].as<double>();
                ret["avg_mem_percent"] = row["avg_mem_percent"].isNull() ? 0.0 : row["avg_mem_percent"].as<double>();
            }
            callback(ret);
        },
        [callback](const drogon::orm::DrogonDbException& e) {
            callback(Json::Value());
        }
    );
}

void MetricsService::getFleetHistory(std::function<void(Json::Value)> callback) {
    auto dbClient = drogon::app().getDbClient();
    if (!dbClient) {
        callback(Json::Value(Json::arrayValue));
        return;
    }

    std::string sql = 
        "SELECT "
        "date_trunc('minute', collected_at) - (EXTRACT(MINUTE FROM collected_at)::int % 5) * interval '1 minute' as bucket, "
        "AVG(cpu_percent) as avg_cpu, "
        "AVG(CAST(mem_used_bytes AS FLOAT) / NULLIF(mem_total_bytes, 0)) * 100 as avg_mem "
        "FROM metric_snapshots "
        "WHERE collected_at >= NOW() - interval '24 hours' "
        "GROUP BY bucket "
        "ORDER BY bucket ASC";

    dbClient->execSqlAsync(
        sql,
        [callback](const drogon::orm::Result& result) {
            Json::Value ret(Json::arrayValue);
            for (auto row : result) {
                Json::Value pt;
                pt["timestamp"] = row["bucket"].as<std::string>();
                pt["cpu"] = row["avg_cpu"].isNull() ? 0.0 : row["avg_cpu"].as<double>();
                pt["mem"] = row["avg_mem"].isNull() ? 0.0 : row["avg_mem"].as<double>();
                ret.append(pt);
            }
            callback(ret);
        },
        [callback](const drogon::orm::DrogonDbException& e) {
            callback(Json::Value(Json::arrayValue));
        }
    );
}

void MetricsService::getPrometheusTargets(std::function<void(Json::Value)> callback) {
    auto dbClient = drogon::app().getDbClient();
    if (!dbClient) {
        callback(Json::Value(Json::arrayValue));
        return;
    }

    dbClient->execSqlAsync(
        "SELECT id, hostname, ip_address, agent_port FROM nodes WHERE status != 'offline'",
        [callback](const drogon::orm::Result& result) {
            Json::Value ret(Json::arrayValue);
            for (auto row : result) {
                Json::Value target;
                target["targets"] = Json::Value(Json::arrayValue);
                target["targets"].append(row["ip_address"].as<std::string>() + ":" + std::to_string(row["agent_port"].as<int>()));
                
                Json::Value labels;
                labels["__metrics_path__"] = "/metrics";
                labels["hostname"] = row["hostname"].as<std::string>();
                labels["node_id"] = row["id"].as<std::string>();
                target["labels"] = labels;
                
                ret.append(target);
            }
            callback(ret);
        },
        [callback](const drogon::orm::DrogonDbException& e) {
            callback(Json::Value(Json::arrayValue));
        }
    );
}
