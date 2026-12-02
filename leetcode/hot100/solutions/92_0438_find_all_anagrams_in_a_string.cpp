// 438. 找到字符串中所有字母异位词
// https://leetcode.cn/problems/find-all-anagrams-in-a-string/

#include <utility>

#include "../../../data_structures/Array.h"
#include "../../../data_structures/String.h"
#include "../../../data_structures/Vector.h"

namespace ds = jgl::ds;

class Solution {
public:
    // 固定窗口，比较两张字母计数表。
    ds::Vector<int> findAnagrams1(ds::String s, ds::String p) {
        ds::Array<int, 26> target{}, window{};
        for (char c : p) ++target[c - 'a'];
        int length = static_cast<int>(p.size());
        ds::Vector<int> result;
        for (int i = 0; i < static_cast<int>(s.size()); ++i) {
            ++window[s[i] - 'a'];
            if (i >= length) --window[s[i - length] - 'a'];
            if (i + 1 >= length && window == target) result.push_back(i + 1 - length);
        }
        return result;
    }

    // 窗口每次增删一个字母，维护频次差的非零项数。
    ds::Vector<int> findAnagrams2(ds::String s, ds::String p) {
        ds::Array<int, 26> difference{};
        int mismatches = 0;
        const auto update = [&](char letter, int change) {
            int& count = difference[letter - 'a'];
            mismatches -= count != 0;
            count += change;
            mismatches += count != 0;
        };
        for (char c : p) update(c, -1);
        int length = static_cast<int>(p.size());
        ds::Vector<int> result;
        for (int i = 0; i < static_cast<int>(s.size()); ++i) {
            update(s[i], 1);
            if (i >= length) update(s[i - length], -1);
            if (i + 1 >= length && !mismatches) result.push_back(i + 1 - length);
        }
        return result;
    }

    ds::Vector<int> findAnagrams(ds::String s, ds::String p) {
        return findAnagrams2(std::move(s), std::move(p));
    }
};
