#include <drogon/drogon.h>
#include "config/AppConfig.h"
#include "websocket/MetricsBroadcaster.h"
#include "services/PrometheusService.h"
#include <iostream>
#include <exception>

int main() {
    try {
        auto& config = AppConfig::getInstance();

        // 1. Load basic framework configuration
        drogon::app().loadConfigFile("config/drogon_config.json");

        // 2. Set Log Level to DEBUG for troubleshooting
        drogon::app().setLogLevel(trantor::Logger::kDebug);

        // 3. Register background tasks
        drogon::app().registerBeginningAdvice([]() {
            MetricsBroadcaster::start();
            PrometheusService::start();
        });

        // 4. ULTIMATE CORS FIX: Intercept ALL requests at the very beginning
        drogon::app().registerPreRoutingAdvice([](const drogon::HttpRequestPtr &req, drogon::AdviceCallback &&acb, drogon::AdviceChainCallback &&accb) {
            std::cout << "Incoming request: " << req->methodString() << " " << req->path() << " from " << req->peerAddr().toIp() << std::endl;
            if (req->method() == drogon::Options) {
                auto resp = drogon::HttpResponse::newHttpResponse();
                resp->addHeader("Access-Control-Allow-Origin", "*");
                resp->addHeader("Access-Control-Allow-Methods", "GET, POST, PUT, DELETE, PATCH, OPTIONS");
                resp->addHeader("Access-Control-Allow-Headers", "*");
                resp->addHeader("Access-Control-Max-Age", "3600");
                acb(resp);
                return;
            }
            accb();
        });

        // Ensure EVERY response has the origin header
        drogon::app().registerPostHandlingAdvice([](const drogon::HttpRequestPtr &req, const drogon::HttpResponsePtr &resp) {
            resp->addHeader("Access-Control-Allow-Origin", "*");
        });

        // 5. Initialize Clients manually from environment variables
        std::cerr << "Configuring DB client: " << config.getDbHost() << ":" << config.getDbPort() << std::endl;
        drogon::app().createDbClient(
            "postgresql",
            config.getDbHost(),
            (unsigned short)config.getDbPort(),
            config.getDbName(),
            config.getDbUser(),
            config.getDbPassword(),
            10, "", "default", false, "", -1.0, false
        );

        std::cerr << "Configuring Redis client: " << config.getRedisHost() << ":" << config.getRedisPort() << std::endl;
        drogon::app().createRedisClient(
            config.getRedisHost(),
            (unsigned short)config.getRedisPort(),
            "default",
            "",
            1,
            false
        );

        std::cerr << "Server starting on 0.0.0.0:8080" << std::endl;
        
        // 6. Static File Serving for Onboarding
        drogon::app().setDocumentRoot("/app/html");

        // EXPLICIT HANDLERS FOR ONBOARDING (failsafe)
        drogon::app().registerHandler("/onboard.sh", [](const drogon::HttpRequestPtr& req, std::function<void(const drogon::HttpResponsePtr&)>&& callback) {
            auto resp = drogon::HttpResponse::newFileResponse("/app/html/onboard.sh", "onboard.sh", drogon::CT_TEXT_PLAIN);
            callback(resp);
        });

        drogon::app().registerHandler("/downloads/fleet-agent", [](const drogon::HttpRequestPtr& req, std::function<void(const drogon::HttpResponsePtr&)>&& callback) {
            auto resp = drogon::HttpResponse::newFileResponse("/app/html/downloads/fleet-agent", "fleet-agent", drogon::CT_APPLICATION_OCTET_STREAM);
            callback(resp);
        });

        // 7. Start the application
        drogon::app().run();
    } catch (const std::exception& e) {
        std::cerr << "FATAL ERROR: " << e.what() << std::endl;
        return 1;
    } catch (...) {
        std::cerr << "FATAL ERROR: Unknown exception" << std::endl;
        return 1;
    }

    return 0;
}
