#pragma once

#include <string>
#include <json/json.h>

class Node {
public:
    std::string id;
    std::string hostname;
    std::string ip_address;
    int ssh_port = 22;
    int agent_port = 9200;
    std::string agent_token;
    Json::Value os_info;
    Json::Value hardware_info;
    Json::Value labels;
    std::string status;
    std::string last_seen;
    std::string prometheus_job;
    std::string onboarded_by;
    std::string onboarded_at;

    // From JOIN
    double cpu_percent = 0.0;
    int64_t mem_used_bytes = 0;

    Json::Value toJson() const {
        Json::Value ret;
        ret["id"] = id;
        ret["hostname"] = hostname;
        ret["ip_address"] = ip_address;
        ret["ssh_port"] = ssh_port;
        ret["agent_port"] = agent_port;
        // Don't expose agent_token unless needed (like right after onboarding)
        // ret["agent_token"] = agent_token; 
        ret["os_info"] = os_info;
        ret["hardware_info"] = hardware_info;
        ret["labels"] = labels;
        ret["status"] = status;
        ret["last_seen"] = last_seen;
        ret["prometheus_job"] = prometheus_job;
        ret["onboarded_by"] = onboarded_by;
        ret["onboarded_at"] = onboarded_at;
        ret["cpu_percent"] = cpu_percent;
        ret["mem_used_bytes"] = (Json::Int64)mem_used_bytes;
        return ret;
    }
};
