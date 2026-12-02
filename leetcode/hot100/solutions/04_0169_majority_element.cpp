// 169. 多数元素
// https://leetcode.cn/problems/majority-element/

#include "../../../data_structures/HashMap.h"
#include "../../../data_structures/Vector.h"
#include "../StudyAlgorithms.h"

namespace ds = jgl::ds;
namespace study = jgl::study;

class Solution {
public:
    // 哈希计数，某个值的次数超过 n/2 时立即返回。
    int majorityElement1(ds::Vector<int>& nums) {
        ds::HashMap<int, int> frequency;
        int threshold = static_cast<int>(nums.size() / 2);
        for (int value : nums)
            if (++frequency[value] > threshold) return value;
        return 0;
    }

    // Boyer–Moore 投票。不同值两两抵消，多数元素最终仍在剩余项中。
    int majorityElement2(ds::Vector<int>& nums) {
        int candidate = 0, votes = 0;
        for (int value : nums) {
            if (!votes) candidate = value;
            votes += value == candidate ? 1 : -1;
        }
        return candidate;
    }

    // 自己实现的归并排序。多数值在排序后必然覆盖中位下标。
    int majorityElement3(ds::Vector<int>& nums) {
        study::mergeSort(nums.begin(), nums.end());
        return nums[nums.size() / 2];
    }

    int majorityElement(ds::Vector<int>& nums) {
        return majorityElement2(nums);
    }
};
