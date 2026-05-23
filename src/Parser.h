#pragma once
#include "Config.h"
#include "Types.h"
#include <string>
#include <map>
#include <optional>

class Parser {
public:
    using LocalResult = std::map<std::string, std::map<std::string, MinMax>>;

    // Парсинг одного файла (потокобезопасно)
    static LocalResult parse_file(const std::string& filepath, const Config& config);

private:
    static std::string strip(const std::string& str);
    static void apply_rule(const std::string& text_block, 
                       const RuleConfig& rule, 
                       const std::string& filename,
                       MinMax& local_minmax);
};