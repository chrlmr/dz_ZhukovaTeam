#include "Khafizov.h"
#include <algorithm>
#include <unordered_map>
#include <vector>

namespace {
struct Choice {
    int minimum;  // -1, если остаток собрать нельзя
    int take;
};

struct Coin {
    int value;
    int stock;
};
}

std::map<int, int> Khafizov(const std::map<int, int>& coins, int target_sum) {
    if (target_sum <= 0) return {};
    std::vector<Coin> types;
    for (auto it = coins.rbegin(); it != coins.rend(); ++it) {
        const auto [value, stock] = *it;
        if (value > 0 && value <= target_sum && stock > 0)
            types.push_back({value, stock});
    }

    // У каждого номинала свой кеш: ключом служит оставшаяся сумма.
    std::vector<std::unordered_map<int, Choice>> memo(types.size());
    auto solve = [&](auto& self, size_t index, int remaining) -> int {
        if (remaining == 0) return 0;
        if (index == types.size()) return -1;
        auto& row = memo[index];
        auto found = row.find(remaining);
        if (found != row.end()) return found->second.minimum;

        Choice best{-1, 0};
        const auto [value, stock] = types[index];
        for (int take = std::min(stock, remaining / value); take >= 0; --take) {
            int rest = self(self, index + 1, remaining - take * value);
            if (rest >= 0 && (best.minimum < 0 || take + rest < best.minimum))
                best = {take + rest, take};
        }
        row.emplace(remaining, best);
        return best.minimum;
    };

    if (solve(solve, 0, target_sum) < 0) return {};
    std::map<int, int> result;
    int remaining = target_sum;
    for (size_t i = 0; remaining > 0; ++i) {
        int take = memo[i].at(remaining).take;
        if (take > 0) result[types[i].value] = take;
        remaining -= take * types[i].value;
    }
    return result;
}
