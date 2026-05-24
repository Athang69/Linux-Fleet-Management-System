#include "CorsFilter.h"
#include <drogon/HttpResponse.h>

void CorsFilter::doFilter(const drogon::HttpRequestPtr& req,
                         drogon::FilterCallback&& fcb,
                         drogon::FilterChainCallback&& fccb) {
    std::cout << "[DEBUG] CorsFilter: " << req->methodString() << " " << req->path() << std::endl;
    if (req->method() == drogon::Options) {
        auto resp = drogon::HttpResponse::newHttpResponse();
        resp->addHeader("Access-Control-Allow-Origin", "*");
        resp->addHeader("Access-Control-Allow-Methods", "GET, POST, PUT, DELETE, PATCH, OPTIONS");
        resp->addHeader("Access-Control-Allow-Headers", "Content-Type, Authorization, X-Agent-Token");
        resp->addHeader("Access-Control-Max-Age", "3600");
        fcb(resp);
        return;
    }
    
    fccb();
}
