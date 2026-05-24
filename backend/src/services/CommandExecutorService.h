#pragma once

#include <drogon/drogon.h>
#include <string>
#include <vector>

class CommandExecutorService {
public:
    static void execute(const std::string& node_id, const std::string& command, const std::vector<std::string>& args, std::function<void(Json::Value)> callback);
};
