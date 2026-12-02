// 128. 最长连续序列
// https://leetcode.cn/problems/longest-consecutive-sequence/

#include "../../../data_structures/HashSet.h"
#include "../../../data_structures/Vector.h"
#include "../StudyAlgorithms.h"

namespace ds = jgl::ds;
namespace study = jgl::study;

class Solution {
public:
    // 排序后统计连续区间，忽略相同的值。会修改输入。
    int longestConsecutive1(ds::Vector<int>& nums) {
        study::mergeSort(nums.begin(), nums.end());
        int best = 0, length = 0;
        for (int i = 0; i < static_cast<int>(nums.size()); ++i) {
            if (i && nums[i] == nums[i - 1]) continue;
            length = i && static_cast<long long>(nums[i]) - nums[i - 1] == 1 ? length + 1 : 1;
            best = study::maxValue(best, length);
        }
        return best;
    }

    // 只从缺少前驱的数开始扫描。期望 O(n)。
    int longestConsecutive2(ds::Vector<int>& nums) {
        ds::HashSet<long long> values;
        for (int value : nums) values.insert(value);

        int best = 0;
        values.forEach([&](long long start) {
            if (values.contains(start - 1)) return;
            auto next = start + 1;
            while (values.contains(next)) ++next;
            best = study::maxValue(best, static_cast<int>(next - start));
        });
        return best;
    }

    int longestConsecutive(ds::Vector<int>& nums) {
        return longestConsecutive2(nums);
    }
};
