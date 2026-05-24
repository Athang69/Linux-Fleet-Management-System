#include "AgentConfig.h"
#include "json.hpp"
#include <fstream>
#include <cstdlib>

using json = nlohmann::json;

AgentConfig::AgentConfig() {
    std::string configPath = "/etc/fleet-agent/config.json";
    std::ifstream f(configPath);
    if (f.is_open()) {
        try {
            json data = json::parse(f);
            manager_url = data.value("manager_url", "");
            agent_token = data.value("agent_token", "");
            agent_port = data.value("agent_port", 9200);
            collect_interval_seconds = data.value("collect_interval_seconds", 15);
            heartbeat_interval_seconds = data.value("heartbeat_interval_seconds", 30);
        } catch (...) {
            // fallback to env
        }
    }

    if (manager_url.empty()) manager_url = getEnv("MANAGER_URL", "http://localhost:8080");
    if (agent_token.empty()) agent_token = getEnv("AGENT_TOKEN", "");
    if (agent_port == 0) agent_port = std::stoi(getEnv("AGENT_PORT", "9200"));
    if (collect_interval_seconds == 0) collect_interval_seconds = 15;
    if (heartbeat_interval_seconds == 0) heartbeat_interval_seconds = 30;
}

std::string AgentConfig::getEnv(const std::string& key, const std::string& def) {
    const char* v = std::getenv(key.c_str());
    return v ? std::string(v) : def;
}
