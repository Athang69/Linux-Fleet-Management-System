#include "RateLimitFilter.h"
#include <drogon/drogon.h>

void RateLimitFilter::doFilter(const drogon::HttpRequestPtr& req,
                               drogon::FilterCallback&& fcb,
                               drogon::FilterChainCallback&& fccb) {
    // TEMPORARILY DISABLED: CAUSING TIMEOUTS
    fccb();
}
