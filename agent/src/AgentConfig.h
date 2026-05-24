#pragma once

#include <string>

class AgentConfig {
public:
    static AgentConfig& getInstance() {
        static AgentConfig instance;
        return instance;
    }

    const std::string& getManagerUrl() const { return manager_url; }
    const std::string& getAgentToken() const { return agent_token; }
    int getAgentPort() const { return agent_port; }
    int getCollectIntervalSeconds() const { return collect_interval_seconds; }
    int getHeartbeatIntervalSeconds() const { return heartbeat_interval_seconds; }

private:
    AgentConfig();
    std::string getEnv(const std::string& key, const std::string& def);

    std::string manager_url;
    std::string agent_token;
    int agent_port;
    int collect_interval_seconds;
    int heartbeat_interval_seconds;
};
