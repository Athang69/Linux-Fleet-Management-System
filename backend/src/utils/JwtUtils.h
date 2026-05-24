#pragma once

#include <string>
#include <json/json.h>

class JwtUtils {
public:
    static std::string generateToken(const std::string& userId, const std::string& username, const std::string& role, const std::string& secret);
    static bool verifyToken(const std::string& token, const std::string& secret, Json::Value& payload);
};
