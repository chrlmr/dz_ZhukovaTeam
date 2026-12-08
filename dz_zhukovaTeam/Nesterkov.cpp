#include "Nesterkov.h"
#include <cstddef>
#include <vector>


std::map<int, int> Nesterkov(const std::map<int, int>& coins, int target_sum) {
    if (target_sum <= 0) return {};

    std::vector<int> value;   // номиналы по возрастанию
    std::vector<int> limit;   // сколько монет номинала реально можно взять
    for (const auto& [coin, available] : coins) {
        if (coin <= 0 || available <= 0 || coin > target_sum) continue;
        value.push_back(coin);
        limit.push_back(available < target_sum / coin ? available : target_sum / coin);
    }
    const int types = static_cast<int>(value.size());
    if (types == 0) return {};

    // лучшая (недоминируемая) пара (type, used), уже добавленная для каждой суммы
    std::vector<int> best_type(static_cast<std::size_t>(target_sum) + 1, types);
    std::vector<int> best_used(static_cast<std::size_t>(target_sum) + 1, 0);

    struct State {
        int sum;
        int type;
        int used;
        int id;   // индекс в истории (для nxt - индекс родителя)
    };

    // История для восстановления ответа: для каждого раскрытого состояния
    // хранится только родитель и тип последней монеты.
    std::vector<int> parent_of{ -1 };
    std::vector<int> type_of{ -1 };

    std::vector<State> cur{ { 0, -1, 0, 0 } };   // текущий слой
    std::vector<State> nxt;                      // следующий слой
    int found = -1;

    while (!cur.empty() && found < 0) {
        nxt.clear();

        for (const State& s : cur) {
            // first == s.type - ещё одна монета того же типа, иначе новый тип
            const int first = s.type >= 0 && s.used < limit[s.type] ? s.type : s.type + 1;

            for (int t = first; t < types; ++t) {
                const int sum = s.sum + value[t];
                if (sum > target_sum) break;   // дальше номиналы только больше

                const int used = (t == s.type) ? s.used + 1 : 1;
                if (t > best_type[sum] || (t == best_type[sum] && used >= best_used[sum])) continue;
                best_type[sum] = t;
                best_used[sum] = used;

                if (sum == target_sum) {   // этот слой - минимальное число монет
                    parent_of.push_back(s.id);
                    type_of.push_back(t);
                    found = static_cast<int>(parent_of.size()) - 1;
                    break;
                }
                nxt.push_back({ sum, t, used, s.id });
            }
            if (found >= 0) break;
        }

        // Состояние могло быть вытеснено более сильным с той же суммой,
        // добавленным позже в этом же слое, - такие не раскрываем.
        cur.clear();
        if (found >= 0) break;
        for (const State& s : nxt) {
            if (s.type != best_type[s.sum] || s.used != best_used[s.sum]) continue;
            parent_of.push_back(s.id);
            type_of.push_back(s.type);
            cur.push_back({ s.sum, s.type, s.used, static_cast<int>(parent_of.size()) - 1 });
        }
    }

    if (found < 0) return {};

    std::map<int, int> result;
    for (int i = found; i > 0; i = parent_of[i]) {
        result[value[type_of[i]]] += 1;
    }
    return result;
}
