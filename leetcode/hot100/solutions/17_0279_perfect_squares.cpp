// 279. 完全平方数
// https://leetcode.cn/problems/perfect-squares/

#include "../../../data_structures/Vector.h"
#include "../StudyAlgorithms.h"

namespace ds = jgl::ds;
namespace study = jgl::study;

class Solution {
public:
    // 完全背包。每次枚举最后一个平方数，选择最少项数。
    int numSquares1(int n) {
        ds::Vector<int> dp(n + 1, n);
        dp[0] = 0;
        for (int value = 1; value <= n; ++value)
            for (int root = 1; root * root <= value; ++root)
                dp[value] = study::minValue(dp[value], 1 + dp[value - root * root]);
        return dp[n];
    }

    // Lagrange 给出上界 4。Legendre 判定何时必须 4，再检查 1 或 2 项。
    int numSquares2(int n) {
        if (n == 0) return 0;
        const auto square = [](int value) {
            int first = 0;
            int last = value;
            while (first <= last) {
                const int middle = first + (last - first) / 2;
                const long long product = static_cast<long long>(middle) * middle;
                if (product == value) return true;
                if (product < value) first = middle + 1;
                else last = middle - 1;
            }
            return false;
        };
        if (square(n)) return 1;
        int reduced = n;
        while (reduced % 4 == 0) reduced /= 4;
        if (reduced % 8 == 7) return 4;
        for (int root = 1; root * root < n; ++root)
            if (square(n - root * root)) return 2;
        return 3;
    }

    int numSquares(int n) {
        return numSquares2(n);
    }
};
