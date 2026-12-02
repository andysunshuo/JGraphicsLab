// 287. 寻找重复数
// https://leetcode.cn/problems/find-the-duplicate-number/

#include "../../../data_structures/Vector.h"

namespace ds = jgl::ds;

class Solution {
public:
    // 值域二分。若 <= mid 的元素数量超过 mid，重复值就在左半。
    int findDuplicate1(ds::Vector<int>& nums) {
        int left = 1, right = static_cast<int>(nums.size()) - 1;
        while (left < right) {
            int middle = left + (right - left) / 2;
            int count = 0;
            for (int value : nums) count += value <= middle;
            if (count > middle) right = middle;
            else left = middle + 1;
        }
        return left;
    }

    // Floyd 判环。把 nums[i] 视为 i 的后继，从 0 出发，环入口就是重复值。
    int findDuplicate2(ds::Vector<int>& nums) {
        int slow = 0, fast = 0;
        do {
            slow = nums[slow];
            fast = nums[nums[fast]];
        } while (slow != fast);
        int entry = 0;
        while (entry != slow) {
            entry = nums[entry];
            slow = nums[slow];
        }
        return entry;
    }

    int findDuplicate(ds::Vector<int>& nums) {
        return findDuplicate2(nums);
    }
};
