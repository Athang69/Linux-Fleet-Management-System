#include "AppConfig.h"
#include <cstdlib>
#include <sstream>

AppConfig::AppConfig() {
    dbHost = getEnvVar("FLEET_DB_HOST", "postgres");
    dbPort = getEnvVarInt("FLEET_DB_PORT", 5432);
    dbName = getEnvVar("FLEET_DB_NAME", "fleetdb");
    dbUser = getEnvVar("FLEET_DB_USER", "fleet");
    dbPassword = getEnvVar("FLEET_DB_PASSWORD", "fleetpass");
    redisHost = getEnvVar("FLEET_REDIS_HOST", "redis");
    redisPort = getEnvVarInt("FLEET_REDIS_PORT", 6379);
    jwtSecret = getEnvVar("FLEET_JWT_SECRET", "change-this-to-a-random-32-char-string");
    prometheusUrl = getEnvVar("FLEET_PROMETHEUS_URL", "http://prometheus:9090");
    allowedIps = parseAllowedIps(getEnvVar("FLEET_ALLOWED_IPS", "172.0.0.0/8"));
    listenPort = getEnvVarInt("FLEET_LISTEN_PORT", 8080);
}

std::string AppConfig::getEnvVar(const std::string& key, const std::string& default_val) {
    const char* val = std::getenv(key.c_str());
    return val ? std::string(val) : default_val;
}

int AppConfig::getEnvVarInt(const std::string& key, int default_val) {
    const char* val = std::getenv(key.c_str());
    return val ? std::stoi(val) : default_val;
}

std::vector<std::string> AppConfig::parseAllowedIps(const std::string& ips) {
    std::vector<std::string> result;
    std::stringstream ss(ips);
    std::string item;
    while (std::getline(ss, item, ',')) {
        if (!item.empty()) {
            result.push_back(item);
        }
    }
    return result;
}
