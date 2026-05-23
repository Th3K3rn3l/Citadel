#pragma once
#include <string>
#include <vector>
#include <unordered_map>

struct SensorConfig {
    std::string name;
    std::string rule;
};

struct RuleConfig {
    std::string name;
    std::string type;
    std::string rule_regex;
    std::string true_val;
    std::string false_val;
};

struct ExtractorConfig {
    std::string sensor_name;
    std::vector<std::string> rules;
};

class Config {
public:
    std::vector<SensorConfig> sensors;
    std::unordered_map<std::string, RuleConfig> rules;
    std::vector<ExtractorConfig> extractors;

    static Config load(const std::string& filepath);
};