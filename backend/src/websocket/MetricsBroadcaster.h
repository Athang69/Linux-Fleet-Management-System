#pragma once

#include <drogon/WebSocketConnection.h>
#include <string>
#include <map>
#include <mutex>

class MetricsBroadcaster {
public:
    static void start();
    static void addConnection(const drogon::WebSocketConnectionPtr& conn);
    static void removeConnection(const drogon::WebSocketConnectionPtr& conn);
    static void subscribe(const drogon::WebSocketConnectionPtr& conn, const std::string& node_id);

private:
    static std::map<drogon::WebSocketConnectionPtr, std::string> connections_;
    static std::mutex mutex_;
    static void broadcast();
};
