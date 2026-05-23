#pragma once
#include "Config.h"
#include "Parser.h"
#include <vector>
#include <string>

class Aggregator {
public:
    static Parser::LocalResult process(const std::vector<std::string>& files, const Config& config);
};