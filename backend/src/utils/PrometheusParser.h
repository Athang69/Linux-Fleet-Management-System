#pragma once

#include <string>
#include <vector>
#include <map>

struct PrometheusMetric {
    std::string name;
    std::map<std::string, std::string> labels;
    double value;
};

class PrometheusParser {
public:
    static std::vector<PrometheusMetric> parse(const std::string& text);
};
