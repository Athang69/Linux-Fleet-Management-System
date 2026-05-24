#pragma once

#include <string>
#include <json/json.h>

class User {
public:
    std::string id;
    std::string username;
    std::string email;
    std::string password_hash;
    std::string role;

    Json::Value toJson() const {
        Json::Value ret;
        ret["id"] = id;
        ret["username"] = username;
        ret["email"] = email;
        ret["role"] = role;
        return ret;
    }
};
