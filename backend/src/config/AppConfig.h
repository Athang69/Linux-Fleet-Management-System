#pragma once

#include <string>
#include <vector>

class AppConfig {
public:
    static AppConfig& getInstance() {
        static AppConfig instance;
        return instance;
    }

    // Getters
    const std::string& getDbHost() const { return dbHost; }
    int getDbPort() const { return dbPort; }
    const std::string& getDbName() const { return dbName; }
    const std::string& getDbUser() const { return dbUser; }
    const std::string& getDbPassword() const { return dbPassword; }
    const std::string& getRedisHost() const { return redisHost; }
    int getRedisPort() const { return redisPort; }
    const std::string& getJwtSecret() const { return jwtSecret; }
    const std::string& getPrometheusUrl() const { return prometheusUrl; }
    const std::vector<std::string>& getAllowedIps() const { return allowedIps; }
    int getListenPort() const { return listenPort; }

private:
    AppConfig();
    ~AppConfig() = default;
    AppConfig(const AppConfig&) = delete;
    AppConfig& operator=(const AppConfig&) = delete;

    std::string getEnvVar(const std::string& key, const std::string& default_val = "");
    int getEnvVarInt(const std::string& key, int default_val = 0);
    std::vector<std::string> parseAllowedIps(const std::string& ips);

    std::string dbHost;
    int dbPort;
    std::string dbName;
    std::string dbUser;
    std::string dbPassword;
    std::string redisHost;
    int redisPort;
    std::string jwtSecret;
    std::string prometheusUrl;
    std::vector<std::string> allowedIps;
    int listenPort;
};
