// 1143. 最长公共子序列
// https://leetcode.cn/problems/longest-common-subsequence/

#include <cstddef>
#include <utility>

#include "../../../data_structures/String.h"
#include "../../../data_structures/Vector.h"
#include "../StudyAlgorithms.h"

namespace ds = jgl::ds;
namespace study = jgl::study;

class Solution {
public:
    // 从两个后缀开始记忆化求解，匹配时同时前进，否则尝试跳过一边。
    int longestCommonSubsequence1(ds::String text1, ds::String text2) {
        ds::Vector<ds::Vector<int>> memo(text1.size(), ds::Vector<int>(text2.size(), -1));
        const auto solve = [&](const auto& self, std::size_t i, std::size_t j) -> int {
            if (i == text1.size() || j == text2.size()) return 0;
            int& answer = memo[i][j];
            if (answer != -1) return answer;
            if (text1[i] == text2[j]) return answer = 1 + self(self, i + 1, j + 1);
            return answer = study::maxValue(self(self, i + 1, j), self(self, i, j + 1));
        };
        return solve(solve, 0, 0);
    }

    // 按前缀长度迭代并滚动一行，额外保存被覆盖的左上角。
    int longestCommonSubsequence2(ds::String text1, ds::String text2) {
        if (text1.size() < text2.size()) study::swapValues(text1, text2);
        ds::Vector<int> dp(text2.size() + 1);
        for (char current : text1) {
            int diagonal = 0;
            for (std::size_t j = 1; j <= text2.size(); ++j) {
                int above = dp[j];
                dp[j] = current == text2[j - 1] ? diagonal + 1 : study::maxValue(dp[j - 1], above);
                diagonal = above;
            }
        }
        return dp.back();
    }

    int longestCommonSubsequence(ds::String text1, ds::String text2) {
        return longestCommonSubsequence2(std::move(text1), std::move(text2));
    }
};
