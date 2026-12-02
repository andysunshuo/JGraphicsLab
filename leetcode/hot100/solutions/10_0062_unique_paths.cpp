// 62. 不同路径
// https://leetcode.cn/problems/unique-paths/

#include "../../../data_structures/Vector.h"
#include "../StudyAlgorithms.h"

namespace ds = jgl::ds;
namespace study = jgl::study;

class Solution {
public:
    // 任何路径都走 m-1 次向下和 n-1 次向右，用组合数计数。
    int uniquePaths1(int m, int n) {
        int steps = m + n - 2, chosen = study::minValue(m - 1, n - 1);
        long long ways = 1;
        for (int i = 1; i <= chosen; ++i) ways = ways * (steps - chosen + i) / i;
        return static_cast<int>(ways);
    }

    // dp[c] 在覆盖前是上方路径数，dp[c-1] 已更新为当前行左方。
    int uniquePaths2(int m, int n) {
        if (m < n) study::swapValues(m, n);
        ds::Vector<int> dp(n, 1);
        for (int row = 1; row < m; ++row)
            for (int col = 1; col < n; ++col)
                dp[col] += dp[col - 1];
        return dp.back();
    }

    int uniquePaths(int m, int n) {
        return uniquePaths2(m, n);
    }
};
