// 3. 无重复字符的最长子串
// https://leetcode.cn/problems/longest-substring-without-repeating-characters/

#include <utility>

#include "../../../data_structures/Array.h"
#include "../../../data_structures/HashSet.h"
#include "../../../data_structures/String.h"
#include "../StudyAlgorithms.h"

namespace ds = jgl::ds;
namespace study = jgl::study;

class Solution {
public:
    // 集合表示窗口。重复时逐个排除左端元素。
    int lengthOfLongestSubstring1(ds::String s) {
        ds::HashSet<char> active;
        int left = 0, best = 0;
        for (int right = 0; right < static_cast<int>(s.size()); ++right) {
            while (active.contains(s[right])) active.erase(s[left++]);
            active.insert(s[right]);
            best = study::maxValue(best, right - left + 1);
        }
        return best;
    }

    // 记录字节的上次出现位置，一步跳过重复项。
    int lengthOfLongestSubstring2(ds::String s) {
        ds::Array<int, 256> last;
        last.fill(-1);
        int left = 0, best = 0;
        for (int right = 0; right < static_cast<int>(s.size()); ++right) {
            auto byte = static_cast<unsigned char>(s[right]);
            left = study::maxValue(left, last[byte] + 1);
            last[byte] = right;
            best = study::maxValue(best, right - left + 1);
        }
        return best;
    }

    int lengthOfLongestSubstring(ds::String s) {
        return lengthOfLongestSubstring2(std::move(s));
    }
};
