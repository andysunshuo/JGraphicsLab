// 53. 最大子数组和
// https://leetcode.cn/problems/maximum-subarray/

#include "../../../data_structures/Vector.h"
#include "../StudyAlgorithms.h"

namespace ds = jgl::ds;
namespace study = jgl::study;

class Solution {
public:
    // 用最小旧前缀和来构造以当前位置结尾的最大子数组和。
    int maxSubArray1(ds::Vector<int>& nums) {
        int prefix = 0, smallest = 0, best = nums.front();
        for (int value : nums) {
            prefix += value;
            best = study::maxValue(best, prefix - smallest);
            smallest = study::minValue(smallest, prefix);
        }
        return best;
    }

    // Kadane。选择续接上一个子数组，或从当前位置重新开始。
    int maxSubArray2(ds::Vector<int>& nums) {
        int ending = nums.front(), best = ending;
        for (int i = 1; i < static_cast<int>(nums.size()); ++i) {
            ending = study::maxValue(nums[i], ending + nums[i]);
            best = study::maxValue(best, ending);
        }
        return best;
    }

    int maxSubArray(ds::Vector<int>& nums) {
        return maxSubArray2(nums);
    }
};
