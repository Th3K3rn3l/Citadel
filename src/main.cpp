#include "Config.h"
#include "Aggregator.h"
#include <iostream>
#include <vector>
#include <filesystem>

int main(int argc, char* argv[]) {
    #ifdef _WIN32
    system("chcp 65001 > nul");
    #endif  
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <file1.txt> <file2.txt> ...\n";
        return 1;
    }

    try {
        std::string config_path = "config.json";
        if (!std::filesystem::exists(config_path)) {
            config_path = "../config.json"; // fallback для запуска из папки build
            if (!std::filesystem::exists(config_path)) {
                std::cerr << "[Fatal Error] config.json not found!\n";
                return 1;
            }
        }
        Config config = Config::load(config_path);
        
        std::vector<std::string> files;
        for (int i = 1; i < argc; ++i) {
            files.push_back(argv[i]);
        }

        auto results = Aggregator::process(files, config);

        for (const auto& [sensor, metrics] : results) {
            std::cout << sensor << ":\n";
            for (const auto& [metric, minmax] : metrics) {
                std::cout << "  " << metric << ": ";
                if (minmax.max && minmax.min) {
                    std::cout << "max=" << minmax.max->original_text << "(" << minmax.max->file_name << "), "
                              << "min=" << minmax.min->original_text << "(" << minmax.min->file_name << ")\n";
                }
            }
        }

    } catch (const std::exception& e) {
        std::cerr << "[Fatal Error] " << e.what() << "\n";
        return 1;
    }

    return 0;
}