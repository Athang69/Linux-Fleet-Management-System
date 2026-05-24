#include "AgentConfig.h"
#include "MetricsCollector.h"
#include "CommandRunner.h"
#include "Heartbeat.h"
#include "httplib.h"
#include "json.hpp"
#include <iostream>
#include <chrono>

using namespace httplib;
using json = nlohmann::json;

auto start_time = std::chrono::steady_clock::now();

int main() {
    auto& config = AgentConfig::getInstance();

    Server svr;

    svr.Get("/metrics", [](const Request& req, Response& res) {
        std::string metrics = MetricsCollector::collect();
        res.set_content(metrics, "text/plain; version=0.0.4");
    });

    svr.Post("/execute", [](const Request& req, Response& res) {
        std::string tokenHeader = req.get_header_value("X-Agent-Token");
        std::string result = CommandRunner::execute(req.body, tokenHeader);
        
        try {
            json j = json::parse(result);
            if (j.contains("error")) {
                if (j["error"] == "Unauthorized") res.status = 401;
                else res.status = 400;
            }
        } catch (...) {}

        res.set_content(result, "application/json");
    });

    svr.Get("/health", [](const Request& req, Response& res) {
        auto now = std::chrono::steady_clock::now();
        int uptime = std::chrono::duration_cast<std::chrono::seconds>(now - start_time).count();
        json j = {{"status", "ok"}, {"uptime_seconds", uptime}};
        res.set_content(j.dump(), "application/json");
    });

    Heartbeat::start();

    std::cout << "Agent started on port " << config.getAgentPort() << std::endl;
    svr.listen("0.0.0.0", config.getAgentPort());

    return 0;
}
