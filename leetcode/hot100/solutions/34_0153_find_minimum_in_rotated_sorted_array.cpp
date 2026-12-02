// 153. 寻找旋转排序数组中的最小值
// https://leetcode.cn/problems/find-minimum-in-rotated-sorted-array/

#include "../../../data_structures/Vector.h"

namespace ds = jgl::ds;

class Solution {
public:
    // 若发生旋转，原首元素把较大值和较小值分为两个连续段。
    int findMin1(ds::Vector<int>& nums) {
        if (nums.front() <= nums.back()) return nums.front();
        int left = 1, right = static_cast<int>(nums.size()) - 1;
        while (left < right) {
            int middle = left + (right - left) / 2;
            if (nums[middle] >= nums.front()) left = middle + 1;
            else right = middle;
        }
        return nums[left];
    }

    // 与当前右端点比较。中点比右端大时，最小值必在中点右侧。
    int findMin2(ds::Vector<int>& nums) {
        int left = 0, right = static_cast<int>(nums.size()) - 1;
        while (left < right) {
            int middle = left + (right - left) / 2;
            if (nums[middle] > nums[right]) left = middle + 1;
            else right = middle;
        }
        return nums[left];
    }

    int findMin(ds::Vector<int>& nums) {
        return findMin2(nums);
    }
};
