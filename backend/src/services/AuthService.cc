#include "AuthService.h"
#include "../utils/CryptoUtils.h"
#include "../utils/JwtUtils.h"
#include "../config/AppConfig.h"

void AuthService::authenticate(const std::string& username, const std::string& password, std::function<void(std::optional<User>)> callback) {
    std::cout << "[DEBUG] AuthService::authenticate for " << username << std::endl;
    auto dbClient = drogon::app().getDbClient();
    if (!dbClient) {
        std::cerr << "[ERROR] DB client null" << std::endl;
        callback(std::nullopt);
        return;
    }

    dbClient->execSqlAsync(
        "SELECT id, username, email, password_hash, role FROM users WHERE username = $1",
        [password, callback, username](const drogon::orm::Result& result) {
            std::cout << "[DEBUG] DB query result size: " << result.size() << std::endl;
            if (result.empty()) {
                callback(std::nullopt);
                return;
            }

            auto row = result[0];
            User user;
            user.id = row["id"].as<std::string>();
            user.username = row["username"].as<std::string>();
            user.email = row["email"].as<std::string>();
            user.password_hash = row["password_hash"].as<std::string>();
            user.role = row["role"].as<std::string>();

            if (CryptoUtils::bcryptVerify(password, user.password_hash)) {
                callback(user);
            } else {
                callback(std::nullopt);
            }
        },
        [callback](const drogon::orm::DrogonDbException& e) {
            callback(std::nullopt);
        },
        username);
}

void AuthService::createSession(const User& user, std::function<void(std::string)> callback) {
    std::cout << "[DEBUG] AuthService::createSession for " << user.username << std::endl;
    auto token = JwtUtils::generateToken(user.id, user.username, user.role, AppConfig::getInstance().getJwtSecret());
    auto redisClient = drogon::app().getRedisClient();
    
    if (redisClient) {
        redisClient->execCommandAsync(
            [callback, token, user](const drogon::nosql::RedisResult &r) {
                std::cout << "[DEBUG] Redis session set" << std::endl;
                callback(token);
            },
            [callback, user](const std::exception &err) {
                std::cerr << "[ERROR] Redis failed: " << err.what() << std::endl;
                callback(""); // Error
            },
            "SET session:%s %s EX 28800", user.id.c_str(), token.c_str());
    } else {
        std::cerr << "[ERROR] Redis client null" << std::endl;
        callback(""); // Error
    }
}

void AuthService::removeSession(const std::string& userId, std::function<void(bool)> callback) {
    auto redisClient = drogon::app().getRedisClient();
    if (redisClient) {
        redisClient->execCommandAsync(
            [callback](const drogon::nosql::RedisResult &r) {
                callback(true);
            },
            [callback](const std::exception &err) {
                callback(false);
            },
            "DEL session:%s", userId.c_str());
    } else {
        callback(false);
    }
}
