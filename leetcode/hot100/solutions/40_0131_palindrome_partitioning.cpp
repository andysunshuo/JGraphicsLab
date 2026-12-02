// 131. 分割回文串
// https://leetcode.cn/problems/palindrome-partitioning/

#include <cstddef>
#include <utility>

#include "../../../data_structures/String.h"
#include "../../../data_structures/Vector.h"

namespace ds = jgl::ds;

class Solution {
public:
    // 枚举切分点，每次用双指针检查新片段。
    ds::Vector<ds::Vector<ds::String>> partition1(ds::String s) {
        ds::Vector<ds::Vector<ds::String>> result;
        ds::Vector<ds::String> path;
        const auto palindrome = [&](std::size_t left, std::size_t right) {
            while (left < right)
                if (s[left++] != s[right--]) return false;
            return true;
        };
        const auto visit = [&](const auto& self, std::size_t start) -> void {
            if (start == s.size()) {
                result.push_back(path);
                return;
            }
            for (std::size_t end = start; end < s.size(); ++end) {
                if (!palindrome(start, end)) continue;
                path.push_back(s.slice(start, end - start + 1));
                self(self, end + 1);
                path.pop_back();
            }
        };
        visit(visit, 0);
        return result;
    }

    // 预计算回文区间，回溯时 O(1) 判断是否可切。
    ds::Vector<ds::Vector<ds::String>> partition2(ds::String s) {
        int n = static_cast<int>(s.size());
        ds::Vector<ds::Vector<bool>> palindrome(n, ds::Vector<bool>(n));
        for (int left = n - 1; left >= 0; --left)
            for (int right = left; right < n; ++right)
                palindrome[left][right] = s[left] == s[right] &&
                                         (right - left < 2 || palindrome[left + 1][right - 1]);
        ds::Vector<ds::Vector<ds::String>> result;
        ds::Vector<ds::String> path;
        const auto visit = [&](const auto& self, int first) -> void {
            if (first == n) {
                result.push_back(path);
                return;
            }
            for (int right = first; right < n; ++right) {
                if (!palindrome[first][right]) continue;
                path.push_back(s.slice(first, right - first + 1));
                self(self, right + 1);
                path.pop_back();
            }
        };
        visit(visit, 0);
        return result;
    }

    ds::Vector<ds::Vector<ds::String>> partition(ds::String s) {
        return partition2(std::move(s));
    }
};
