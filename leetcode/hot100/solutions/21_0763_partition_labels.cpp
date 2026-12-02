// 763. 划分字母区间
// https://leetcode.cn/problems/partition-labels/

#include <utility>

#include "../../../data_structures/Array.h"
#include "../../../data_structures/String.h"
#include "../../../data_structures/Vector.h"
#include "../StudyAlgorithms.h"

namespace ds = jgl::ds;
namespace study = jgl::study;

class Solution {
public:
    // 先构造字母的出现区间，再合并相交区间。
    ds::Vector<int> partitionLabels1(ds::String s) {
        int n = static_cast<int>(s.size());
        ds::Array<int, 26> first, last;
        first.fill(n);
        last.fill(-1);
        for (int i = 0; i < n; ++i) {
            int letter = s[i] - 'a';
            first[letter] = study::minValue(first[letter], i);
            last[letter] = i;
        }
        ds::Vector<study::Pair<int, int>> ranges;
        for (int letter = 0; letter < 26; ++letter)
            if (last[letter] >= 0) ranges.emplace_back(first[letter], last[letter]);
        study::mergeSort(ranges.begin(), ranges.end());
        ds::Vector<int> result;
        int start = 0, end = -1;
        for (const auto& [firstPosition, lastPosition] : ranges) {
            if (firstPosition > end) {
                if (end >= start) result.push_back(end - start + 1);
                start = firstPosition;
            }
            end = study::maxValue(end, lastPosition);
        }
        if (end >= start) result.push_back(end - start + 1);
        return result;
    }

    // 持续扩展当前段右端点，扫描到该位置即可切分。
    ds::Vector<int> partitionLabels2(ds::String s) {
        ds::Array<int, 26> last{};
        for (int i = 0; i < static_cast<int>(s.size()); ++i) last[s[i] - 'a'] = i;
        ds::Vector<int> result;
        int start = 0, end = 0;
        for (int i = 0; i < static_cast<int>(s.size()); ++i) {
            end = study::maxValue(end, last[s[i] - 'a']);
            if (i == end) {
                result.push_back(end - start + 1);
                start = i + 1;
            }
        }
        return result;
    }

    ds::Vector<int> partitionLabels(ds::String s) {
        return partitionLabels2(std::move(s));
    }
};
