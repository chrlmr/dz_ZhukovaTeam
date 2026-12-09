#include "undritsova.h"
#include <algorithm>
#include <limits>
#include <vector>

void enumeration(
    const std::vector<std::pair<int, int>>& coins, std::size_t pos, int remaining, int count,
    std::vector<int>& current, std::vector<int>& best, int& min_count
) {
    if (pos >= coins.size()) {
        if (remaining == 0 && count < min_count) {
            min_count = count;
            best = current;
        }
        return;
    }

    if (remaining < 0 || count >= min_count) return;

    int coin = coins[pos].first;
    int available = coins[pos].second;
    int max_count = std::min(available, remaining / coin);

    for (int i = 0; i <= max_count; ++i) {
        current[pos] = i;
        enumeration(coins, pos + 1, remaining - i * coin, count + i, current, best, min_count);
    }
    current[pos] = 0;
}

std::map<int, int> Undritsova(const std::map<int, int>& coins, int target_sum) {
    if (target_sum < 0) return {};

    std::vector<std::pair<int, int>> data;
    for (const auto& [coin, available] : coins) {
        if (coin > 0 && available > 0 && coin <= target_sum)
            data.push_back({ coin, available });
    }

    std::vector<int> current(data.size(), 0);
    std::vector<int> best;
    int min_count = std::numeric_limits<int>::max();

    enumeration(data, 0, target_sum, 0, current, best, min_count);

    if (min_count == std::numeric_limits<int>::max()) return {};

    std::map<int, int> result;
    for (std::size_t i = 0; i < best.size(); ++i) {
        if (best[i] > 0) result[data[i].first] = best[i];
    }
    return result;
}
