// 72. 编辑距离
// https://leetcode.cn/problems/edit-distance/

#include <cstddef>
#include <utility>

#include "../../../data_structures/String.h"
#include "../../../data_structures/Vector.h"
#include "../StudyAlgorithms.h"

namespace ds = jgl::ds;
namespace study = jgl::study;

class Solution {
public:
    // 二维表 dp[i][j] 表示把长度 i 的前缀变为长度 j 的前缀的最少操作数。
    int minDistance1(ds::String word1, ds::String word2) {
        ds::Vector<ds::Vector<int>> dp(word1.size() + 1, ds::Vector<int>(word2.size() + 1));
        for (std::size_t i = 0; i <= word1.size(); ++i) dp[i][0] = static_cast<int>(i);
        for (std::size_t j = 0; j <= word2.size(); ++j) dp[0][j] = static_cast<int>(j);
        for (std::size_t i = 1; i <= word1.size(); ++i) {
            for (std::size_t j = 1; j <= word2.size(); ++j) {
                if (word1[i - 1] == word2[j - 1]) dp[i][j] = dp[i - 1][j - 1];
                else dp[i][j] = 1 + study::minValue(dp[i - 1][j], study::minValue(dp[i][j - 1], dp[i - 1][j - 1]));
            }
        }
        return dp.back().back();
    }

    // 通过上方、左方和单独保存的左上角更新，空间 O(min(m,n))。
    int minDistance2(ds::String word1, ds::String word2) {
        if (word1.size() < word2.size()) study::swapValues(word1, word2);
        ds::Vector<int> dp(word2.size() + 1);
        study::writeSequence(dp.begin(), dp.end(), 0);
        for (std::size_t i = 1; i <= word1.size(); ++i) {
            int diagonal = dp[0];
            dp[0] = static_cast<int>(i);
            for (std::size_t j = 1; j <= word2.size(); ++j) {
                int above = dp[j];
                dp[j] = word1[i - 1] == word2[j - 1] ? diagonal :
                        1 + study::minValue(above, study::minValue(dp[j - 1], diagonal));
                diagonal = above;
            }
        }
        return dp.back();
    }

    int minDistance(ds::String word1, ds::String word2) {
        return minDistance2(std::move(word1), std::move(word2));
    }
};
