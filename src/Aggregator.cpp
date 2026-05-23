#include "Aggregator.h"
#include <future>

Parser::LocalResult Aggregator::process(const std::vector<std::string>& files, const Config& config) {
    std::vector<std::future<Parser::LocalResult>> futures;

    // Парсим файлы параллельно
    for (const auto& file : files) {
        futures.push_back(std::async(std::launch::async, Parser::parse_file, file, std::cref(config)));
    }

    Parser::LocalResult global_result;

    // Агрегируем результаты
    for (auto& fut : futures) {
        Parser::LocalResult local = fut.get();
        
        for (const auto& [sensor, metrics] : local) {
            for (const auto& [metric_name, minmax] : metrics) {
                if (minmax.min) global_result[sensor][metric_name].update(*minmax.min);
                if (minmax.max) global_result[sensor][metric_name].update(*minmax.max);
            }
        }
    }

    return global_result;
}