#include "AuditController.h"
#include <drogon/drogon.h>

void AuditController::getAuditLogs(const drogon::HttpRequestPtr& req, std::function<void(const drogon::HttpResponsePtr&)>&& callback) {
    auto dbClient = drogon::app().getDbClient();
    if (!dbClient) {
        Json::Value ret;
        ret["error"] = "DB Error";
        auto resp = drogon::HttpResponse::newHttpJsonResponse(ret);
        resp->setStatusCode(drogon::k500InternalServerError);
        callback(resp);
        return;
    }

    dbClient->execSqlAsync(
        "SELECT a.*, u.username, n.hostname FROM audit_logs a LEFT JOIN users u ON a.user_id = u.id LEFT JOIN nodes n ON a.node_id = n.id ORDER BY a.created_at DESC LIMIT 50",
        [callback](const drogon::orm::Result& result) {
            Json::Value ret(Json::arrayValue);
            for (auto row : result) {
                Json::Value log;
                log["id"] = (Json::Int64)row["id"].as<int64_t>();
                log["user"] = row["username"].isNull() ? "unknown" : row["username"].as<std::string>();
                log["node"] = row["hostname"].isNull() ? "unknown" : row["hostname"].as<std::string>();
                log["action"] = row["action"].as<std::string>();
                log["ip_address"] = row["ip_address"].isNull() ? "" : row["ip_address"].as<std::string>();
                log["timestamp"] = row["created_at"].as<std::string>();
                
                Json::CharReaderBuilder reader;
                std::string errs;
                if (!row["details"].isNull()) {
                    std::istringstream s(row["details"].as<std::string>());
                    Json::parseFromStream(reader, s, &log["details"], &errs);
                } else {
                    log["details"] = Json::Value(Json::objectValue);
                }
                
                ret.append(log);
            }
            auto resp = drogon::HttpResponse::newHttpJsonResponse(ret);
            callback(resp);
        },
        [callback](const drogon::orm::DrogonDbException& e) {
            Json::Value ret;
            ret["error"] = "DB query error";
            auto resp = drogon::HttpResponse::newHttpJsonResponse(ret);
            resp->setStatusCode(drogon::k500InternalServerError);
            callback(resp);
        }
    );
}
