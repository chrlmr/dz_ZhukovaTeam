
#include "undritsova.h"
#include <climits>
#include <vector>
#include <algorithm>

void перебор(
    const std::vector<std::pair<int, int>>& coins,
    int pos,
    int remaining,
    int count,
    std::vector<int>& current,
    std::vector<int>& best,
    int& min_count
)
{
    if (pos >= coins.size())
    {
        if (remaining == 0 && count < min_count)
        {
            min_count = count;
            best = current;
        }
        return;
    }
    else
    {
        if (remaining < 0 || count >= min_count)
            return;

        int coin = coins[pos].first;
        int available = coins[pos].second;

        int max_count = std::min(available, remaining / coin);

        for (int i = 0; i <= max_count; i++)
        {
            current[pos] = i;

            перебор(
                coins,
                pos + 1,
                remaining - i * coin,
                count + i,
                current,
                best,
                min_count
            );
        }

        current[pos] = 0;
    }
}

std::map<int, int> Undritsova(
    const std::map<int, int>& coins,
    int target_sum
)
{
    std::vector<std::pair<int, int>> data;

    for (const auto& coin : coins)
    {
        if (coin.first > 0 && coin.second > 0)
            data.push_back(coin);
    }

    std::vector<int> current(data.size(), 0);
    std::vector<int> best;

    int min_count = INT_MAX;

    перебор(
        data, 0, target_sum, 0,
        current, best, min_count
    );

    std::map<int, int> result;

    if (min_count == INT_MAX)
        return result;

    for (int i = 0; i < best.size(); i++)
    {
        if (best[i] > 0)
            result[data[i].first] = best[i];
    }

    return result;
}
