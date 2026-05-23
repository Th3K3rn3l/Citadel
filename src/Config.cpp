#include "Config.h"
#include <fstream>
#include <nlohmann/json.hpp>
#include <stdexcept>

Config Config::load(const std::string& filepath) {
    std::ifstream f(filepath);
    if (!f.is_open()) {
        throw std::runtime_error("Cannot open config file: " + filepath);
    }

    nlohmann::json j = nlohmann::json::parse(f);
    Config c;

    for (const auto& s : j["sensors"]) {
        c.sensors.push_back({s["name"], s["rule"]});
    }

    for (const auto& r : j["rules"]) {
        RuleConfig rc;
        rc.name = r["name"];
        rc.type = r["type"];
        rc.rule_regex = r["rule"];
        if (rc.type == "bool") {
            rc.true_val = r["true"];
            rc.false_val = r["false"];
        }
        c.rules[rc.name] = rc;
    }

    for (const auto& e : j["extractors"]) {
        ExtractorConfig ec;
        ec.sensor_name = e["sensor"];
        for (const auto& r : e["rules"]) {
            ec.rules.push_back(r);
        }
        c.extractors.push_back(ec);
    }

    return c;
}