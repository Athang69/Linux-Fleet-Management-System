#include "PrometheusParser.h"
#include <sstream>
#include <iostream>

std::vector<PrometheusMetric> PrometheusParser::parse(const std::string& text) {
    std::vector<PrometheusMetric> metrics;
    std::istringstream stream(text);
    std::string line;

    while (std::getline(stream, line)) {
        if (line.empty() || line[0] == '#') {
            continue;
        }

        PrometheusMetric metric;
        size_t braceOpen = line.find('{');
        size_t braceClose = line.find('}');
        size_t spacePos = std::string::npos;

        if (braceOpen != std::string::npos && braceClose != std::string::npos && braceOpen < braceClose) {
            metric.name = line.substr(0, braceOpen);
            std::string labelsStr = line.substr(braceOpen + 1, braceClose - braceOpen - 1);
            spacePos = line.find(' ', braceClose);

            // Parse labels
            size_t start = 0;
            while (start < labelsStr.length()) {
                size_t eqPos = labelsStr.find('=', start);
                if (eqPos == std::string::npos) break;
                
                std::string key = labelsStr.substr(start, eqPos - start);
                
                size_t quoteOpen = labelsStr.find('"', eqPos);
                if (quoteOpen == std::string::npos) break;
                
                size_t quoteClose = quoteOpen + 1;
                while (quoteClose < labelsStr.length() && labelsStr[quoteClose] != '"') {
                    if (labelsStr[quoteClose] == '\\') {
                        quoteClose++; // Skip escaped char
                    }
                    quoteClose++;
                }

                if (quoteClose >= labelsStr.length()) break;

                std::string val = labelsStr.substr(quoteOpen + 1, quoteClose - quoteOpen - 1);
                
                // unescape val
                std::string unescapedVal;
                for (size_t i = 0; i < val.length(); ++i) {
                    if (val[i] == '\\' && i + 1 < val.length()) {
                        i++;
                    }
                    unescapedVal += val[i];
                }

                metric.labels[key] = unescapedVal;
                
                start = labelsStr.find(',', quoteClose);
                if (start == std::string::npos) break;
                start++; // Skip comma
            }
        } else {
            spacePos = line.find(' ');
            if (spacePos != std::string::npos) {
                metric.name = line.substr(0, spacePos);
            }
        }

        if (spacePos != std::string::npos) {
            // Find start of value (skip spaces)
            size_t valStart = line.find_first_not_of(" \t", spacePos);
            if (valStart != std::string::npos) {
                size_t valEnd = line.find_first_of(" \t", valStart);
                std::string valStr = line.substr(valStart, valEnd - valStart);
                try {
                    metric.value = std::stod(valStr);
                    metrics.push_back(metric);
                } catch (...) {
                    // Ignore parsing errors for individual values
                }
            }
        }
    }

    return metrics;
}
