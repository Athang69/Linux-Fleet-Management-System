#include "JwtFilter.h"
#include "../utils/JwtUtils.h"
#include "../config/AppConfig.h"
#include <drogon/drogon.h>

void JwtFilter::doFilter(const drogon::HttpRequestPtr& req,
                         drogon::FilterCallback&& fcb,
                         drogon::FilterChainCallback&& fccb) {
    // BYPASS FOR LOCAL DEV AS REQUESTED
    req->getAttributes()->insert("user_id", std::string("00000000-0000-0000-0000-000000000001"));
    req->getAttributes()->insert("username", std::string("admin"));
    req->getAttributes()->insert("role", std::string("admin"));
    fccb();
    return;
}
