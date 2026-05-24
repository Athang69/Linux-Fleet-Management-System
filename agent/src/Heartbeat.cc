#include "Heartbeat.h"
#include "AgentConfig.h"
#include "json.hpp"
#include <thread>
#include <chrono>
#include <curl/curl.h>
#include <sys/utsname.h>
#include <fstream>
#include <iostream>
#include <unistd.h>

using json = nlohmann::json;

void Heartbeat::start() {
    std::thread([]() {
        while (true) {
            json body;
            body["agent_token"] = AgentConfig::getInstance().getAgentToken();
            char hostname[256];
            gethostname(hostname, 256);
            body["hostname"] = std::string(hostname);
            body["agent_version"] = "1.0.0";
            
            struct utsname sys_info;
            uname(&sys_info);
            
            json os_info;
            os_info["kernel"] = std::string(sys_info.release);
            os_info["arch"] = std::string(sys_info.machine);
            
            std::ifstream os_rel("/etc/os-release");
            std::string line;
            std::string distro = "Linux";
            while (std::getline(os_rel, line)) {
                if (line.compare(0, 12, "PRETTY_NAME=") == 0) {
                    distro = line.substr(12);
                    if (distro.front() == '"') distro = distro.substr(1, distro.length() - 2);
                    break;
                }
            }
            os_info["distro"] = distro;
            body["os_info"] = os_info;

            std::string bodyStr = body.dump();
            
            std::string managerUrl = AgentConfig::getInstance().getManagerUrl() + "/api/v1/agent/heartbeat";
            
            CURL* curl = curl_easy_init();
            if (curl) {
                struct curl_slist* headers = NULL;
                headers = curl_slist_append(headers, "Content-Type: application/json");
                std::string headerToken = "X-Agent-Token: " + AgentConfig::getInstance().getAgentToken();
                headers = curl_slist_append(headers, headerToken.c_str());

                curl_easy_setopt(curl, CURLOPT_URL, managerUrl.c_str());
                curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
                curl_easy_setopt(curl, CURLOPT_POSTFIELDS, bodyStr.c_str());
                curl_easy_setopt(curl, CURLOPT_TIMEOUT, 10L);
                
                CURLcode res = curl_easy_perform(curl);
                if (res != CURLE_OK) {
                    std::cerr << "Heartbeat failed: " << curl_easy_strerror(res) << std::endl;
                }
                
                curl_slist_free_all(headers);
                curl_easy_cleanup(curl);
            }
            
            std::this_thread::sleep_for(std::chrono::seconds(AgentConfig::getInstance().getHeartbeatIntervalSeconds()));
        }
    }).detach();
}
