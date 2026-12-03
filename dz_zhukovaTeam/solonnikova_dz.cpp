#include "solonnikova_dz.h"
#include <algorithm>
#include <limits>
#include <vector>

std::map<int, int> Solonnikova(const std::map<int, int>& coins, int target_sum) {
    if (target_sum < 0) return {};

    const int inf = std::numeric_limits<int>::max();

    
    std::vector<std::pair<int, int>> items;   
    for (const auto& [coin, available] : coins) {
        if (coin > 0 && available > 0 && coin <= target_sum)
            items.push_back({ coin, available });
    }
    int n = static_cast<int>(items.size());

    std::vector<std::vector<int>> dp(n + 1, std::vector<int>(target_sum + 1, inf));
    std::vector<std::vector<int>> used(n + 1, std::vector<int>(target_sum + 1, 0));

    dp[0][0] = 0;

    for (int i = 1; i <= n; ++i) {
        int coin = items[i - 1].first;
        int available = items[i - 1].second;

        for (int s = 0; s <= target_sum; ++s) {
            int max_k = std::min(available, s / coin);

            for (int k = 0; k <= max_k; ++k) {
                int prev = dp[i - 1][s - k * coin];
                if (prev == inf) continue;

                if (prev + k < dp[i][s]) {
                    dp[i][s] = prev + k;
                    used[i][s] = k;
                }
            }
        }
    }

    if (dp[n][target_sum] == inf) return {};

    std::map<int, int> result;
    int s = target_sum;
    for (int i = n; i >= 1; --i) {
        int k = used[i][s];
        if (k > 0) result[items[i - 1].first] += k;
        s -= k * items[i - 1].first;
    }
    return result;
}
