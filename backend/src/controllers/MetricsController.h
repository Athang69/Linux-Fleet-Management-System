#pragma once

#include <drogon/HttpController.h>

class MetricsController : public drogon::HttpController<MetricsController> {
public:
    METHOD_LIST_BEGIN
    ADD_METHOD_TO(MetricsController::getFleetSummary, "/api/v1/metrics/fleet/summary", drogon::Get, "CorsFilter", "JwtFilter", "RateLimitFilter");
    ADD_METHOD_TO(MetricsController::getFleetHistory, "/api/v1/metrics/fleet/history", drogon::Get, "CorsFilter", "JwtFilter", "RateLimitFilter");
    ADD_METHOD_TO(MetricsController::getPrometheusTargetsInternal, "/api/v1/internal/prometheus-targets", drogon::Get, "CorsFilter");
    ADD_METHOD_TO(MetricsController::getPrometheusTargetsProxy, "/api/v1/metrics/prometheus/targets", drogon::Get, "CorsFilter", "JwtFilter", "RateLimitFilter");
    METHOD_LIST_END

    void getFleetSummary(const drogon::HttpRequestPtr& req, std::function<void(const drogon::HttpResponsePtr&)>&& callback);
    void getFleetHistory(const drogon::HttpRequestPtr& req, std::function<void(const drogon::HttpResponsePtr&)>&& callback);
    void getPrometheusTargetsInternal(const drogon::HttpRequestPtr& req, std::function<void(const drogon::HttpResponsePtr&)>&& callback);
    void getPrometheusTargetsProxy(const drogon::HttpRequestPtr& req, std::function<void(const drogon::HttpResponsePtr&)>&& callback);
};
