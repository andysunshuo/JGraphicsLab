// 322. 零钱兑换
// https://leetcode.cn/problems/coin-change/

#include "../../../data_structures/Queue.h"
#include "../../../data_structures/Vector.h"
#include "../StudyAlgorithms.h"

namespace ds = jgl::ds;
namespace study = jgl::study;

class Solution {
public:
    // 以金额为节点，选一枚硬币为一条边。BFS 首次到达就是最少硬币数。
    int coinChange1(ds::Vector<int>& coins, int amount) {
        ds::Vector<int> distance(amount + 1, -1);
        ds::Queue<int> pending;
        pending.enqueue(0);
        distance[0] = 0;
        while (!pending.empty()) {
            int current = pending.front();
            pending.dequeue();
            if (current == amount) return distance[current];
            for (int coin : coins) {
                if (coin > amount - current) continue;
                int next = current + coin;
                if (distance[next] != -1) continue;
                distance[next] = distance[current] + 1;
                pending.enqueue(next);
            }
        }
        return -1;
    }

    // 完全背包。金额递增更新，允许当前币种再次被使用。
    int coinChange2(ds::Vector<int>& coins, int amount) {
        ds::Vector<int> dp(amount + 1, amount + 1);
        dp[0] = 0;
        for (int coin : coins)
            for (int sum = coin; sum <= amount; ++sum)
                dp[sum] = study::minValue(dp[sum], dp[sum - coin] + 1);
        return dp[amount] > amount ? -1 : dp[amount];
    }

    int coinChange(ds::Vector<int>& coins, int amount) {
        return coinChange2(coins, amount);
    }
};
