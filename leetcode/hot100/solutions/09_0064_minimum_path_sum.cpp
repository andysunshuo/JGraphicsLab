// 64. 最小路径和
// https://leetcode.cn/problems/minimum-path-sum/

#include <limits>

#include "../../../data_structures/Vector.h"
#include "../StudyAlgorithms.h"

namespace ds = jgl::ds;
namespace study = jgl::study;

class Solution {
public:
    // 自顶向下记忆化。到达当前位置只能来自上方或左方。
    int minPathSum1(ds::Vector<ds::Vector<int>>& grid) {
        int rows = static_cast<int>(grid.size()), cols = static_cast<int>(grid[0].size());
        ds::Vector<ds::Vector<int>> memo(rows, ds::Vector<int>(cols, -1));
        const auto solve = [&](const auto& self, int row, int col) -> int {
            if (row == 0 && col == 0) return grid[0][0];
            int& answer = memo[row][col];
            if (answer != -1) return answer;
            int before = std::numeric_limits<int>::max();
            if (row > 0) before = self(self, row - 1, col);
            if (col > 0) before = study::minValue(before, self(self, row, col - 1));
            return answer = before + grid[row][col];
        };
        return solve(solve, rows - 1, cols - 1);
    }

    // 自底向上滚动一行。第一行和第一列各只有一个可用前驱。
    int minPathSum2(ds::Vector<ds::Vector<int>>& grid) {
        int rows = static_cast<int>(grid.size()), cols = static_cast<int>(grid[0].size());
        ds::Vector<int> dp(cols);
        dp[0] = grid[0][0];
        for (int c = 1; c < cols; ++c) dp[c] = dp[c - 1] + grid[0][c];
        for (int r = 1; r < rows; ++r) {
            dp[0] += grid[r][0];
            for (int c = 1; c < cols; ++c) dp[c] = grid[r][c] + study::minValue(dp[c], dp[c - 1]);
        }
        return dp.back();
    }

    int minPathSum(ds::Vector<ds::Vector<int>>& grid) {
        return minPathSum2(grid);
    }
};
