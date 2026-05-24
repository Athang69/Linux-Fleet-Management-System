#pragma once

#include <string>
#include <json/json.h>

class AuditLog {
public:
    int64_t id;
    std::string user_id;
    std::string node_id;
    std::string action;
    Json::Value details;
    std::string ip_address;
    std::string created_at;

    Json::Value toJson() const {
        Json::Value ret;
        ret["id"] = (Json::Int64)id;
        ret["user_id"] = user_id;
        ret["node_id"] = node_id;
        ret["action"] = action;
        ret["details"] = details;
        ret["ip_address"] = ip_address;
        ret["created_at"] = created_at;
        return ret;
    }
};
