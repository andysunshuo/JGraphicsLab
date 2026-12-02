// 70. 爬楼梯
// https://leetcode.cn/problems/climbing-stairs/

#include "../StudyAlgorithms.h"

namespace study = jgl::study;

class Solution {
public:
    // 快速倍增。台阶答案是 F(n+1)，利用 F(2k) 与 F(2k+1) 的恒等式。
    int climbStairs1(int n) {
        const auto fib = [](const auto& self, int k) -> study::Pair<long long, long long> {
            if (k == 0) return {0, 1};
            auto [a, b] = self(self, k / 2);
            long long even = a * (2 * b - a);
            long long odd = a * a + b * b;
            if (k % 2) return {odd, even + odd};
            return {even, odd};
        };
        return static_cast<int>(fib(fib, n + 1).first);
    }

    // 每个状态只依赖前两个状态。时间 O(n)，额外空间 O(1)。
    int climbStairs2(int n) {
        int before = 1, current = 1;
        for (int i = 2; i <= n; ++i) {
            int next = current + before;
            before = current;
            current = next;
        }
        return current;
    }

    int climbStairs(int n) {
        return climbStairs2(n);
    }
};
