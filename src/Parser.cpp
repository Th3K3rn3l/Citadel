#include "Parser.h"
#include <fstream>
#include <regex>
#include <iostream>
#include <filesystem>
#include <cmath>

std::string Parser::strip(const std::string& str) {
    size_t first = str.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) return "";
    size_t last = str.find_last_not_of(" \t\r\n");
    return str.substr(first, last - first + 1);
}

void Parser::apply_rule(const std::string& text_block, const RuleConfig& rule, const std::string& filename, MinMax& local_minmax) {
    try {
        std::regex reg(rule.rule_regex);
        auto words_begin = std::sregex_iterator(text_block.begin(), text_block.end(), reg);
        auto words_end = std::sregex_iterator();

        for (std::sregex_iterator i = words_begin; i != words_end; ++i) {
            std::smatch match = *i;
            try {
                Measurement m;
                m.file_name = std::filesystem::path(filename).filename().string();

                if (rule.type == "bool") {
                    std::string val_str = strip(match[1].str());
                    if (val_str == rule.true_val) m.numeric_value = 1.0;
                    else if (val_str == rule.false_val) m.numeric_value = 0.0;
                    else throw std::runtime_error("Unknown bool value: " + val_str);
                    m.original_text = val_str;

                } else if (rule.type == "value") {
                    double val = std::stod(match[1].str());
                    
                    if (std::isnan(val)) throw std::runtime_error("Parsed value is NaN");
                    
                    m.numeric_value = val;
                    m.original_text = strip(match[1].str());

                } else if (rule.type == "speed") {
                    double val = std::stod(match[1].str());
                    
                    if (std::isnan(val)) throw std::runtime_error("Parsed value is NaN");

                    std::string unit = strip(match[2].str());
                    
                    double multiplier = 1.0;
                    if (unit == "Kbit") multiplier = 1e3;
                    else if (unit == "Mbit") multiplier = 1e6;
                    else if (unit == "Gbit") multiplier = 1e9;
                    else if (unit != "bit") throw std::runtime_error("Unknown unit: " + unit);
                    
                    m.numeric_value = val * multiplier;
                    m.original_text = strip(match[1].str()) + " " + unit + "/s";
                }
                
                local_minmax.update(m);

            } catch (const std::exception& e) {
                std::cerr << "[Warning] Error parsing match for rule '" << rule.name << "' in " << filename << ": " << e.what() << "\n";
            }
        }
    } catch (const std::regex_error& e) {
        std::cerr << "[Warning] Invalid regex in config for rule '" << rule.name << "': " << e.what() << "\n";
    }
}

Parser::LocalResult Parser::parse_file(const std::string& filepath, const Config& config) {
    LocalResult result;
    std::ifstream file(filepath);
    if (!file.is_open()) {
        std::cerr << "[Error] Cannot open file: " << filepath << "\n";
        return result;
    }

    std::string line, active_sensor;
    std::map<std::string, std::string> sensor_blocks;

    while (std::getline(file, line)) {
        bool is_header = false;
        for (const auto& s : config.sensors) {
            if (line.find(s.rule) != std::string::npos) {
                active_sensor = s.name;
                is_header = true;
                break;
            }
        }
        if (!is_header && !active_sensor.empty()) {
            sensor_blocks[active_sensor] += line + "\n";
        }
    }

    for (const auto& ext : config.extractors) {
        if (sensor_blocks.count(ext.sensor_name) == 0) continue;
        
        const std::string& block = sensor_blocks[ext.sensor_name];
        for (const auto& rule_name : ext.rules) {
            if (config.rules.count(rule_name) == 0) continue;
            apply_rule(block, config.rules.at(rule_name), filepath, result[ext.sensor_name][rule_name]);
        }
    }
    return result;
}