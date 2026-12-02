// 76. 最小覆盖子串
// https://leetcode.cn/problems/minimum-window-substring/

#include <utility>

#include "../../../data_structures/Array.h"
#include "../../../data_structures/HashMap.h"
#include "../../../data_structures/String.h"
#include "../../../data_structures/Vector.h"

namespace ds = jgl::ds;

class Solution {
public:
    // 先过滤不属于 t 的位置，再在相关位置上做窗口收缩。
    ds::String minWindow1(ds::String s, ds::String t) {
        if (t.empty()) return {};
        ds::HashMap<char, int> need;
        for (char c : t) ++need[c];
        ds::Vector<int> relevant;
        for (int i = 0; i < static_cast<int>(s.size()); ++i)
            if (need.contains(s[i])) relevant.push_back(i);
        int missing = static_cast<int>(t.size());
        int left = 0, start = 0, best = static_cast<int>(s.size()) + 1;
        for (int right : relevant) {
            if (need[s[right]]-- > 0) --missing;
            while (!missing) {
                int first = relevant[left++];
                if (right - first + 1 < best) {
                    start = first;
                    best = right - first + 1;
                }
                if (++need[s[first]] > 0) ++missing;
            }
        }
        return best > static_cast<int>(s.size()) ? "" : s.slice(start, best);
    }

    // 用字节计数表维护窗口，空间与字符集大小有关。
    ds::String minWindow2(ds::String s, ds::String t) {
        if (t.empty()) return {};
        ds::Array<int, 256> deficit{};
        for (unsigned char c : t) ++deficit[c];
        int missing = static_cast<int>(t.size());
        int left = 0, start = 0, best = static_cast<int>(s.size()) + 1;
        for (int right = 0; right < static_cast<int>(s.size()); ++right) {
            if (deficit[static_cast<unsigned char>(s[right])]-- > 0) --missing;
            while (!missing) {
                if (right - left + 1 < best) {
                    start = left;
                    best = right - left + 1;
                }
                if (++deficit[static_cast<unsigned char>(s[left++])] > 0) ++missing;
            }
        }
        return best > static_cast<int>(s.size()) ? "" : s.slice(start, best);
    }

    ds::String minWindow(ds::String s, ds::String t) {
        return minWindow2(std::move(s), std::move(t));
    }
};
