#pragma once
#include <string>
#include <optional>

// Единая структура для хранения любого распарсенного значения
struct Measurement {
    double numeric_value = 0.0;     // Для математического сравнения
    std::string original_text;      // Исходный текст (например, "1.5 Kbit/s" или "включен")
    std::string file_name;          // Имя файла источника

    bool operator<(const Measurement& other) const {
        return numeric_value < other.numeric_value;
    }
    bool operator>(const Measurement& other) const {
        return numeric_value > other.numeric_value;
    }
};

// Хранилище экстремумов
struct MinMax {
    std::optional<Measurement> min;
    std::optional<Measurement> max;

    void update(const Measurement& m) {
        if (!min || m < min.value()) min = m;
        if (!max || m > max.value()) max = m;
    }
};