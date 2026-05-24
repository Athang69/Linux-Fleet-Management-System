#include "CommandExecutorService.h"
#include "../utils/CryptoUtils.h"
#include <set>

void CommandExecutorService::execute(const std::string& node_id, const std::string& command, const std::vector<std::string>& args, std::function<void(Json::Value)> callback) {
    std::set<std::string> whitelist = {
        "top_snapshot", "df", "free", "ps_aux", "netstat", "dmesg_tail", "systemctl_status"
    };

    if (whitelist.find(command) == whitelist.end()) {
        Json::Value err;
        err["error"] = "Command not in whitelist";
        callback(err);
        return;
    }

    auto dbClient = drogon::app().getDbClient();
    if (!dbClient) {
        Json::Value err;
        err["error"] = "DB error";
        callback(err);
        return;
    }

    dbClient->execSqlAsync(
        "SELECT ip_address, agent_port, agent_token FROM nodes WHERE id = $1",
        [command, args, callback](const drogon::orm::Result& result) {
            if (result.empty()) {
                Json::Value err;
                err["error"] = "Node not found";
                callback(err);
                return;
            }

            auto row = result[0];
            std::string ip = row["ip_address"].as<std::string>();
            int port = row["agent_port"].as<int>();
            std::string token = row["agent_token"].as<std::string>();

            Json::Value body;
            body["command"] = command;
            Json::Value argsJson(Json::arrayValue);
            for (const auto& a : args) argsJson.append(a);
            body["args"] = argsJson;

            Json::StreamWriterBuilder writer;
            std::string bodyStr = Json::writeString(writer, body);

            std::string signature = CryptoUtils::hmacSha256(bodyStr, token);

            auto client = drogon::HttpClient::newHttpClient("http://" + ip + ":" + std::to_string(port));
            auto req = drogon::HttpRequest::newHttpRequest();
            req->setPath("/execute");
            req->setMethod(drogon::Post);
            req->addHeader("X-Agent-Token", signature);
            req->setBody(bodyStr);
            req->setContentTypeCode(drogon::CT_APPLICATION_JSON);

            client->sendRequest(req, [callback](drogon::ReqResult res, const drogon::HttpResponsePtr& resp) {
                if (res == drogon::ReqResult::Ok && resp) {
                    Json::Value ret;
                    Json::CharReaderBuilder reader;
                    std::string errs;
                    std::istringstream s(std::string(resp->getBody()));
                    Json::parseFromStream(reader, s, &ret, &errs);
                    callback(ret);
                } else {
                    Json::Value err;
                    err["error"] = "Agent request failed";
                    callback(err);
                }
            });
        },
        [callback](const drogon::orm::DrogonDbException& e) {
            Json::Value err;
            err["error"] = "DB query error";
            callback(err);
        },
        node_id
    );
}
