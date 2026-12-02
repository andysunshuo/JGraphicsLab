// 5. 最长回文子串
// https://leetcode.cn/problems/longest-palindromic-substring/

#include <utility>

#include "../../../data_structures/String.h"
#include "../../../data_structures/Vector.h"

namespace ds = jgl::ds;

class Solution {
public:
    // 区间 DP。两端相同且内部为回文时，外层区间也是回文。
    ds::String longestPalindrome1(ds::String s) {
        int n = static_cast<int>(s.size());
        ds::Vector<ds::Vector<bool>> dp(n, ds::Vector<bool>(n));
        int start = 0, best = 0;
        for (int left = n - 1; left >= 0; --left) {
            for (int right = left; right < n; ++right) {
                dp[left][right] = s[left] == s[right] &&
                                  (right - left < 2 || dp[left + 1][right - 1]);
                if (dp[left][right] && right - left + 1 > best) {
                    start = left;
                    best = right - left + 1;
                }
            }
        }
        return s.slice(start, best);
    }

    // 从字符中心和两个字符之间的中心扩张。O(n²) 时间，O(1) 额外空间。
    ds::String longestPalindrome2(ds::String s) {
        int n = static_cast<int>(s.size());
        int start = 0, best = 0;
        const auto expand = [&](int left, int right) {
            while (left >= 0 && right < n && s[left] == s[right]) {
                --left;
                ++right;
            }
            if (right - left - 1 > best) {
                start = left + 1;
                best = right - left - 1;
            }
        };
        for (int i = 0; i < n; ++i) {
            expand(i, i);
            expand(i, i + 1);
        }
        return s.slice(start, best);
    }

    ds::String longestPalindrome(ds::String s) {
        return longestPalindrome2(std::move(s));
    }
};
