#pragma once

#include "../models/User.h"
#include <drogon/drogon.h>
#include <optional>

class AuthService {
public:
    static void authenticate(const std::string& username, const std::string& password, std::function<void(std::optional<User>)> callback);
    static void createSession(const User& user, std::function<void(std::string)> callback);
    static void removeSession(const std::string& userId, std::function<void(bool)> callback);
};
