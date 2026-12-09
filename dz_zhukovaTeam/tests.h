#pragma once
#include <map>
#include <vector>
#include <string>
#include <fstream>
#include <iostream>

struct TestCase {
    int target_sum;
    std::map<int, int> coins;
};

inline const std::vector<std::string> testPaths = {
    "test/Khafizov_01.txt",
    "test/Khafizov_02.txt",
    "test/Khafizov_03.txt",
    "test/Khafizov_04.txt",
    "test/Khafizov_05.txt",
    "test/Nesterkov_light.txt",
    "test/Nesterkov_medium.txt",
    "test/Nesterkov_hard.txt",
    "test/Mirzabalaev_best.txt",
    "test/Mirzabalaev_average.txt",
    "test/Mirzabalaev_worst.txt",
    "test/Solonnikova_best.txt",
    "test/Solonnikova_average.txt",
    "test/Solonnikova_worst.txt",
    "test/Undritsova_best.txt",
    "test/Undritsova_average.txt",
    "test/Undritsova_worst.txt",
};

inline TestCase readTestCase(const std::string& filepath) {
    int target_sum;
    std::map<int, int> coins;
    std::ifstream file(filepath);

    if (!file.is_open()) {
        std::cerr << "Не удалось открыть файл: " << filepath << '\n';
        return { -1, {} };
    }

    if (!(file >> target_sum) || target_sum < 0) {
        std::cerr << "Ошибка чтения суммы: " << filepath << '\n';
        return { -1, {} };
    }

    int coin_value, coin_count;

    file >> std::ws;

    while (!file.eof()) {
        if (!(file >> coin_value >> coin_count) || coin_value <= 0 || coin_count < 0 || coins.count(coin_value)) {
            std::cerr << "Ошибка чтения монет: " << filepath << '\n';
            return { -1, {} };
        }
        coins[coin_value] = coin_count;
        file >> std::ws;
    }
    return { target_sum, coins };
}

inline std::vector<TestCase> readAllTestCases() {
    std::vector<TestCase> result;
    result.reserve(testPaths.size());

    for (const auto& path : testPaths) {
        auto test = readTestCase(path);
        if (test.target_sum < 0) return {};
        result.push_back(test);
    }
    return result;
}
