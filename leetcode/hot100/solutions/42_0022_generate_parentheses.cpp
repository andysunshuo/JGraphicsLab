// 22. 括号生成
// https://leetcode.cn/problems/generate-parentheses/

#include "../../../data_structures/String.h"
#include "../../../data_structures/Vector.h"

namespace ds = jgl::ds;

class Solution {
public:
    // Catalan 动态规划。按第一个左括号配对的位置拆成两个合法序列。
    ds::Vector<ds::String> generateParenthesis1(int n) {
        ds::Vector<ds::Vector<ds::String>> dp(n + 1);
        dp[0] = {""};
        for (int pairs = 1; pairs <= n; ++pairs) {
            for (int inside = 0; inside < pairs; ++inside) {
                int after = pairs - inside - 1;
                for (const auto& a : dp[inside])
                    for (const auto& b : dp[after]) dp[pairs].push_back("(" + a + ")" + b);
            }
        }
        return dp[n];
    }

    // 回溯始终保持前缀中左括号不少于右括号。
    ds::Vector<ds::String> generateParenthesis2(int n) {
        ds::Vector<ds::String> result;
        ds::String path;
        const auto visit = [&](const auto& self, int left, int right) -> void {
            if (right == n) {
                result.push_back(path);
                return;
            }
            if (left < n) {
                path += '(';
                self(self, left + 1, right);
                path.pop_back();
            }
            if (right < left) {
                path += ')';
                self(self, left, right + 1);
                path.pop_back();
            }
        };
        visit(visit, 0, 0);
        return result;
    }

    ds::Vector<ds::String> generateParenthesis(int n) {
        return generateParenthesis2(n);
    }
};
