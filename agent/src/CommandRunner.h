#pragma once

#include <string>

class CommandRunner {
public:
    static std::string execute(const std::string& bodyStr, const std::string& tokenHeader);
};
