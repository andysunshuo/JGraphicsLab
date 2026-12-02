// 41. 缺失的第一个正数
// https://leetcode.cn/problems/first-missing-positive/

#include "../../../data_structures/HashSet.h"
#include "../../../data_structures/Vector.h"
#include "../StudyAlgorithms.h"

namespace ds = jgl::ds;
namespace study = jgl::study;

class Solution {
public:
    // 哈希集合对照版。额外 O(n) 空间超出题目约束。
    int firstMissingPositive1(ds::Vector<int>& nums) {
        ds::HashSet<int> seen;
        for (int value : nums) seen.insert(value);
        int first = 1;
        while (seen.contains(first)) ++first;
        return first;
    }

    // 原地归位。把合法值 x 交换到下标 x - 1。
    int firstMissingPositive2(ds::Vector<int>& nums) {
        int n = static_cast<int>(nums.size());
        for (int i = 0; i < n; ++i) {
            while (nums[i] >= 1 && nums[i] <= n && nums[nums[i] - 1] != nums[i]) {
                study::swapValues(nums[i], nums[nums[i] - 1]);
            }
        }
        for (int i = 0; i < n; ++i) {
            if (nums[i] != i + 1) return i + 1;
        }
        return n + 1;
    }

    int firstMissingPositive(ds::Vector<int>& nums) {
        return firstMissingPositive2(nums);
    }
};
