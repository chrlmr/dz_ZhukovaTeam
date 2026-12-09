#include <chrono>
#include <iostream>
#include <map>
#include <string>
#include <format>
#include <algorithm>
#include <vector>
#include <fstream>

#include "coins.h"
#include "tests.h"
#include "Khafizov.h"
#include "Nesterkov.h"
#include "Mirzabalaev.h"
#include "Solonnikova.h"
#include "undritsova.h"

#ifdef _WIN32
    #include <windows.h>
#endif

void run(const std::string& name, CoinChangeFunc func) {
    auto tests = readAllTestCases();
    if (tests.empty()) return;

    std::ofstream csv("results.csv", std::ios::app);
    if (!csv.is_open()) {
        std::cerr << "Не удалось открыть results.csv\n";
        return;
    }

    const int repeats = 21;
    std::cout << std::format("\nАлгоритм: {} ({} замеров)\n", name, repeats);
    std::cout << std::format("{:<26}{:>8}{:>16}{:>10}  {:<15}{}\n", "Тест", "Сумма", "Время (мс)", "Монет", "Статус", "Набор монет");

    for (std::size_t i = 0; i < tests.size(); ++i) {
        const auto& test = tests[i];
        std::vector<double> times;
        std::map<int, int> result;

        for (int j = 0; j < repeats; ++j) {
            auto start = std::chrono::steady_clock::now();
            auto current = func(test.coins, test.target_sum);
            auto end = std::chrono::steady_clock::now();

            times.push_back(std::chrono::duration<double, std::milli>(end - start).count());
            result = current;
        }

        std::sort(times.begin(), times.end());
        double ms = times[repeats / 2];
        std::string test_name = testPaths[i].substr(5);

        long long total = 0, sum = 0;
        bool valid = true;
        std::string coins;

        for (const auto& [coin, count] : result) {
            if (!test.coins.count(coin) || count <= 0 || count > test.coins.at(coin))
                 valid = false;
            total += count;

            sum += static_cast<long long>(coin) * count;

            if (!coins.empty())
             coins += " ";

            coins += std::format("{}x{}", coin, count);
        }

        std::string status = "correct";
        if (result.empty() && test.target_sum > 0) status = "error";
        else if (!valid || sum != test.target_sum) status = "uncorrect";

        std::string count_text = status == "correct" ? std::to_string(total) : "-";
        std::cout << std::format("{:<26}{:>8}{:>16.6f}{:>10}  {:<15}{}\n", test_name, test.target_sum, ms,
                                 count_text, status, coins.empty() ? "-" : coins);

        csv << std::format("{},{},{},{:.6f},{},{},{}\n", name, test_name, test.target_sum, ms, total, status, coins);
    }
}

#define RUN(func) run(#func, func)

int main() {
    #ifdef _WIN32
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    #endif

    std::ofstream csv("results.csv");
    if (!csv.is_open()) {
        std::cerr << "Не удалось создать results.csv\n";
        return 1;
    }
    csv << "Алгоритм,Тест,Цел. сумма,Время (мс),Монет,Статус,Набор монеты\n";

    csv.close();
    if (!csv) {
        std::cerr << "Ошибка сохранения results.csv\n";
        return 1;
    }

    // RUN(ваше имя_функции);
    RUN(Khafizov);
    RUN(Nesterkov);
    RUN(Mirzabalaev);
    RUN(Solonnikova);
    RUN(Undritsova);

    // Если в VS Code, то раскомментируйте
    std::cout << "Нажмите enter для продолжения...";
    std::cin.get();

    return 0;
}
