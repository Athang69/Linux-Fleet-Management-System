#pragma once

#include <string>
#include <vector>

class CryptoUtils {
public:
    static std::string hmacSha256(const std::string& data, const std::string& key);
    
    // bcrypt operations
    static std::string bcryptHash(const std::string& password);
    static bool bcryptVerify(const std::string& password, const std::string& hash);

    // base64
    static std::string base64Encode(const std::string& data);
    static std::string base64Decode(const std::string& encoded);
};
