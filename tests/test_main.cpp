#include <iostream>
#include <vector>
#include <functional>
#include <string>
#include <fstream>
#include <filesystem>
#include <cmath>
#include "../src/Config.h"
#include "../src/Parser.h"
#include "../src/Aggregator.h"

#ifdef _MSC_VER
#pragma execution_character_set("utf-8")
#endif

// Minimal test framework
struct TestRun { std::string name; std::function<void()> func; };
static std::vector<TestRun>& GetRegistry() { static std::vector<TestRun> registry; return registry; }

#define TEST_F(Fixture, name) \
    struct Fixture##_##name : public Fixture { \
        void TestBody(); \
        static void Run() { Fixture##_##name t; t.SetUp(); t.TestBody(); t.TearDown(); } \
    }; \
    struct Fixture##_##name##_Registrar { \
        Fixture##_##name##_Registrar() { GetRegistry().push_back({#Fixture "." #name, &Fixture##_##name::Run}); } \
    } Fixture##_##name##_instance; \
    void Fixture##_##name::TestBody()

#define EXPECT_EQ(a, b) \
    if (!((a) == (b))) { std::cerr << "  [ FAIL ] Ожидалось: " << (b) << ", Получено: " << (a) << "\n"; }

#define EXPECT_TRUE(cond) \
    if (!(cond)) { std::cerr << "  [ FAIL ] Ожидалось true: " << #cond << "\n"; }

#define EXPECT_FALSE(cond) \
    if (cond) { std::cerr << "  [ FAIL ] Ожидалось false: " << #cond << "\n"; }

#define ASSERT_TRUE(cond) \
    if (!(cond)) { std::cerr << "  [ FATAL] Критическая ошибка проверки: " << #cond << "\n"; return; }

#define EXPECT_THROW(stmt, exc) \
    do { \
        bool threw = false; \
        try { stmt; } catch (const exc&) { threw = true; } catch (...) {} \
        if (!threw) { std::cerr << "  [ FAIL ] Ожидалось исключение " << #exc << "\n"; } \
    } while(false)

int RUN_ALL_TESTS() {
    int passed = 0;
    std::cout << "[==========] Запуск " << GetRegistry().size() << " тестов.\n";
    for (const auto& test : GetRegistry()) {
        std::cout << "[ RUN      ] " << test.name << "\n";
        try {
            test.func();
            std::cout << "[       OK ] " << test.name << "\n";
            passed++;
        } catch (const std::exception& e) {
            std::cerr << "  [ ERROR  ] Исключение: " << e.what() << "\n";
        }
    }
    std::cout << "[==========] Успешно пройдено: " << passed << " из " << GetRegistry().size() << ".\n";
    return (passed == GetRegistry().size()) ? 0 : 1;
}


void write_file(const std::string& path, const std::string& content) {
    std::ofstream f(path); f << content;
}

// Пустой класс для быстрых юнит-тестов (без файлов)
struct BaseTest {
    virtual void SetUp() {}
    virtual void TearDown() {}
};

// Класс с генерацией файлов из ТЗ для интеграционных тестов
struct ParserTest : public BaseTest {
    void SetUp() override {
        std::string config_content = "{\n  \"sensors\": [\n    { \"name\": \"sensor1\", \"rule\": \"Датчик 1\" },\n    { \"name\": \"sensor2\", \"rule\": \"Датчик 2\" }\n  ],\n  \"rules\": [\n    { \"name\": \"state\", \"type\": \"bool\", \"rule\": \"Состояние: (.*)\", \"true\": \"включен\", \"false\": \"выключен\" },\n    { \"name\": \"temp\", \"type\": \"value\", \"rule\": \"Температура: (.*)\" },\n    { \"name\": \"speed\", \"type\": \"speed\", \"rule\": \"Скорость: (.*) (.*)/s\" }\n  ],\n  \"extractors\": [\n    { \"sensor\": \"sensor1\", \"rules\": [ \"temp\", \"speed\" ] },\n    { \"sensor\": \"sensor2\", \"rules\": [ \"state\", \"speed\" ] }\n  ]\n}";
        write_file("test_config.json", config_content);
        write_file("file1.txt", "// Показания датчика 1\nДатчик 1: \n    Состояние: включен\n    Температура: 36.6\n    Скорость: 765 Mbit/s\n\n// Показания датчика 2\nДатчик 2:\n    Состояние: выключен\n    Температура: 0\n    Скорость: 1.5 Kbit/s\n");
        write_file("file2.txt", "// Показания датчика 1\nДатчик 1:\n    Состояние: включен\n  Температура: 42\n    Скорость: 1.4 Gbit/s\n\n// Показания датчика 2\nДатчик 2:\n    Состояние: включен\n    Температура: 37\n   Скорость: 0 bit/s\n");
    }
    void TearDown() override {
        std::filesystem::remove("test_config.json");
        std::filesystem::remove("file1.txt");
        std::filesystem::remove("file2.txt");
    }
};


TEST_F(BaseTest, MeasurementBasicComparison) {
    Measurement m1{10.0, "10", "f1.txt"};
    Measurement m2{20.0, "20", "f1.txt"};
    EXPECT_TRUE(m1 < m2);
    EXPECT_FALSE(m1 > m2);
}

TEST_F(BaseTest, MinMaxEmptyInitialization) {
    MinMax m;
    EXPECT_FALSE(m.min.has_value());
    EXPECT_FALSE(m.max.has_value());
}

TEST_F(BaseTest, MinMaxUpdateTracking) {
    MinMax m;
    m.update({5.0, "5", "file.txt"});
    m.update({10.0, "10", "file.txt"});
    m.update({1.0, "1", "file.txt"});
    ASSERT_TRUE(m.min.has_value());
    EXPECT_TRUE(m.min->numeric_value == 1.0);
    EXPECT_TRUE(m.max->numeric_value == 10.0);
}


TEST_F(BaseTest, ConfigMissingFileThrows) {
    EXPECT_THROW(Config::load("definitely_missing_file_123.json"), std::exception);
}

TEST_F(BaseTest, ConfigInvalidJsonThrows) {
    write_file("bad.json", "{ \"broken_json\": ");
    EXPECT_THROW(Config::load("bad.json"), std::exception);
    std::filesystem::remove("bad.json");
}

TEST_F(ParserTest, ConfigValidStructureLoaded) {
    Config c = Config::load("test_config.json");
    EXPECT_TRUE(c.sensors.size() == 2);
    EXPECT_TRUE(c.rules.size() == 3);
    EXPECT_TRUE(c.extractors.size() == 2);
}

TEST_F(ParserTest, ParserEmptyFileHandling) {
    Config c = Config::load("test_config.json");
    write_file("empty.txt", "");
    auto result = Parser::parse_file("empty.txt", c);
    EXPECT_TRUE(result.empty());
    std::filesystem::remove("empty.txt");
}

TEST_F(ParserTest, ParserWhitespaceResilience) {
    Config c = Config::load("test_config.json");
    // Грязная строка с кучей табуляций и пробелов
    write_file("messy.txt", "Датчик 1:\n\t  Температура: \t 36.6 \r\n");
    auto result = Parser::parse_file("messy.txt", c);
    ASSERT_TRUE(result["sensor1"]["temp"].max.has_value());
    EXPECT_EQ(result["sensor1"]["temp"].max->original_text, std::string("36.6"));
    std::filesystem::remove("messy.txt");
}

TEST_F(ParserTest, ParserNegativeNumbers) {
    Config c = Config::load("test_config.json");
    write_file("neg.txt", "Датчик 1:\nТемпература: -42.5\n");
    auto result = Parser::parse_file("neg.txt", c);
    ASSERT_TRUE(result["sensor1"]["temp"].min.has_value());
    EXPECT_TRUE(result["sensor1"]["temp"].min->numeric_value == -42.5);
    std::filesystem::remove("neg.txt");
}

TEST_F(ParserTest, ParserSpeedUnitsMath) {
    Config c = Config::load("test_config.json");
    write_file("speed.txt", "Датчик 1:\nСкорость: 1 Kbit/s\nСкорость: 2 Mbit/s\nСкорость: 500 bit/s\n");
    auto result = Parser::parse_file("speed.txt", c);
    ASSERT_TRUE(result["sensor1"]["speed"].max.has_value());
    EXPECT_TRUE(result["sensor1"]["speed"].max->numeric_value == 2e6); // 2 Mbits
    EXPECT_TRUE(result["sensor1"]["speed"].min->numeric_value == 500.0);
    std::filesystem::remove("speed.txt");
}


TEST_F(ParserTest, ParserIgnoresNaN) {
    Config c = Config::load("test_config.json");
    write_file("nan.txt", "Датчик 1:\nТемпература: NaN\nТемпература: 10.0\n");
    auto result = Parser::parse_file("nan.txt", c);
    ASSERT_TRUE(result["sensor1"]["temp"].min.has_value());
    EXPECT_EQ(result["sensor1"]["temp"].min->original_text, std::string("10.0"));
    std::filesystem::remove("nan.txt");
}

TEST_F(ParserTest, ParserIgnoresBadUnit) {
    Config c = Config::load("test_config.json");
    write_file("bad_unit.txt", "Датчик 1:\nСкорость: 100 BadUnit/s\nСкорость: 5 Kbit/s\n");
    auto result = Parser::parse_file("bad_unit.txt", c);
    ASSERT_TRUE(result["sensor1"]["speed"].min.has_value());
    EXPECT_EQ(result["sensor1"]["speed"].min->original_text, std::string("5 Kbit/s"));
    std::filesystem::remove("bad_unit.txt");
}

TEST_F(ParserTest, ParserIgnoresUnknownBool) {
    Config c = Config::load("test_config.json");
    write_file("bad_bool.txt", "Датчик 2:\nСостояние: сломан\nСостояние: включен\n");
    auto result = Parser::parse_file("bad_bool.txt", c);
    ASSERT_TRUE(result["sensor2"]["state"].min.has_value());
    EXPECT_EQ(result["sensor2"]["state"].min->original_text, std::string("включен"));
    std::filesystem::remove("bad_bool.txt");
}


TEST_F(ParserTest, AggregatorEmptyFileList) {
    Config c = Config::load("test_config.json");
    std::vector<std::string> files = {}; // Нет файлов
    auto results = Aggregator::process(files, c);
    EXPECT_TRUE(results.empty());
}

TEST_F(ParserTest, AggregatorMapReduceEndToEnd) {
    Config c = Config::load("test_config.json");
    std::vector<std::string> files = {"file1.txt", "file2.txt"};
    auto results = Aggregator::process(files, c);

    // Датчик 1
    ASSERT_TRUE(results["sensor1"]["temp"].min.has_value());
    EXPECT_EQ(results["sensor1"]["temp"].min->original_text, std::string("36.6"));
    EXPECT_EQ(results["sensor1"]["temp"].max->original_text, std::string("42"));
    
    // Датчик 2
    EXPECT_EQ(results["sensor2"]["state"].min->original_text, std::string("выключен"));
    EXPECT_EQ(results["sensor2"]["speed"].max->original_text, std::string("1.5 Kbit/s"));
}

int main() {
    #ifdef _WIN32
    system("chcp 65001 > nul");
    #endif
    return RUN_ALL_TESTS();
}