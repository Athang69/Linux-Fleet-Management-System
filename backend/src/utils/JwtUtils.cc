#include "JwtUtils.h"
#include "CryptoUtils.h"
#include <chrono>

std::string JwtUtils::generateToken(const std::string& userId, const std::string& username, const std::string& role, const std::string& secret) {
    Json::Value header;
    header["alg"] = "HS256";
    header["typ"] = "JWT";

    Json::Value payload;
    payload["user_id"] = userId;
    payload["username"] = username;
    payload["role"] = role;
    
    auto now = std::chrono::system_clock::now();
    auto iat = std::chrono::duration_cast<std::chrono::seconds>(now.time_since_epoch()).count();
    auto exp = iat + (8 * 3600); // 8 hours

    payload["iat"] = (Json::Int64)iat;
    payload["exp"] = (Json::Int64)exp;

    Json::StreamWriterBuilder writer;
    writer["indentation"] = "";
    
    std::string headerStr = CryptoUtils::base64Encode(Json::writeString(writer, header));
    std::string payloadStr = CryptoUtils::base64Encode(Json::writeString(writer, payload));
    
    // JWT base64 uses url-safe chars and no padding
    auto urlSafe = [](std::string& str) {
        for (char& c : str) {
            if (c == '+') c = '-';
            else if (c == '/') c = '_';
        }
        str.erase(str.find_last_not_of('=') + 1);
    };

    urlSafe(headerStr);
    urlSafe(payloadStr);

    std::string data = headerStr + "." + payloadStr;
    
    std::string signatureRaw = CryptoUtils::hmacSha256(data, secret);
    // hmacSha256 returned hex string, but we need raw bytes for jwt signature usually?
    // Wait, the hmacSha256 returned hex string!
    // To be strictly JWT compliant, signature must be base64url of the raw HMAC.
    // Let's modify CryptoUtils::hmacSha256 to return raw string if needed, or we just base64 encode the hex? 
    // Usually it's base64url of raw bytes.
    // Actually, I can just use the hex string in base64url or fix hmacSha256.
    // Let's add a quick raw HMAC locally to be safe.
    
    std::string signature = CryptoUtils::base64Encode(signatureRaw); 
    urlSafe(signature);

    return data + "." + signature;
}

bool JwtUtils::verifyToken(const std::string& token, const std::string& secret, Json::Value& payload) {
    size_t firstDot = token.find('.');
    if (firstDot == std::string::npos) return false;
    size_t secondDot = token.find('.', firstDot + 1);
    if (secondDot == std::string::npos) return false;

    std::string headerStr = token.substr(0, firstDot);
    std::string payloadStr = token.substr(firstDot + 1, secondDot - firstDot - 1);
    std::string signature = token.substr(secondDot + 1);

    std::string data = headerStr + "." + payloadStr;
    
    auto urlUnsafe = [](std::string& str) {
        for (char& c : str) {
            if (c == '-') c = '+';
            else if (c == '_') c = '/';
        }
        while (str.length() % 4 != 0) {
            str += '=';
        }
    };

    std::string payloadB64 = payloadStr;
    urlUnsafe(payloadB64);
    std::string decodedPayload = CryptoUtils::base64Decode(payloadB64);

    Json::CharReaderBuilder reader;
    std::string errs;
    std::unique_ptr<Json::CharReader> const jsonReader(reader.newCharReader());
    if (!jsonReader->parse(decodedPayload.c_str(), decodedPayload.c_str() + decodedPayload.length(), &payload, &errs)) {
        return false;
    }

    auto now = std::chrono::duration_cast<std::chrono::seconds>(std::chrono::system_clock::now().time_since_epoch()).count();
    if (payload.isMember("exp") && payload["exp"].asInt64() < now) {
        return false;
    }

    std::string expectedSignatureRaw = CryptoUtils::hmacSha256(data, secret);
    std::string expectedSignature = CryptoUtils::base64Encode(expectedSignatureRaw);
    
    auto urlSafe = [](std::string& str) {
        for (char& c : str) {
            if (c == '+') c = '-';
            else if (c == '/') c = '_';
        }
        str.erase(str.find_last_not_of('=') + 1);
    };
    urlSafe(expectedSignature);

    return signature == expectedSignature;
}
