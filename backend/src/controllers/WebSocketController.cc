#include "WebSocketController.h"
#include "../websocket/MetricsBroadcaster.h"
#include <json/json.h>

void WebSocketController::handleNewMessage(const drogon::WebSocketConnectionPtr& wsConnPtr, std::string&& message, const drogon::WebSocketMessageType& type) {
    if (type == drogon::WebSocketMessageType::Text) {
        Json::CharReaderBuilder reader;
        Json::Value req;
        std::string errs;
        std::istringstream s(message);
        if (Json::parseFromStream(reader, s, &req, &errs)) {
            if (req.isMember("subscribe")) {
                MetricsBroadcaster::subscribe(wsConnPtr, req["subscribe"].asString());
            } else if (req.isMember("unsubscribe")) {
                MetricsBroadcaster::subscribe(wsConnPtr, ""); // empty means fleet-wide
            }
        }
    }
}

void WebSocketController::handleNewConnection(const drogon::HttpRequestPtr& req, const drogon::WebSocketConnectionPtr& wsConnPtr) {
    MetricsBroadcaster::addConnection(wsConnPtr);
}

void WebSocketController::handleConnectionClosed(const drogon::WebSocketConnectionPtr& wsConnPtr) {
    MetricsBroadcaster::removeConnection(wsConnPtr);
}
