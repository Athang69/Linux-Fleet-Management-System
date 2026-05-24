#pragma once

#include <drogon/drogon.h>

class MetricsService {
public:
    static void getFleetSummary(std::function<void(Json::Value)> callback);
    static void getFleetHistory(std::function<void(Json::Value)> callback);
    static void getPrometheusTargets(std::function<void(Json::Value)> callback);
};
