// 35. 搜索插入位置
// https://leetcode.cn/problems/search-insert-position/

#include "../../../data_structures/Vector.h"

namespace ds = jgl::ds;

class Solution {
public:
    // 线性扫描对照版。首次达到 target 就是插入位置。
    int searchInsert1(ds::Vector<int>& nums, int target) {
        int index = 0;
        while (index < static_cast<int>(nums.size()) && nums[index] < target) ++index;
        return index;
    }

    // 左闭右开二分，查找第一个不小于 target 的位置。
    int searchInsert2(ds::Vector<int>& nums, int target) {
        int left = 0, right = static_cast<int>(nums.size());
        while (left < right) {
            int middle = left + (right - left) / 2;
            if (nums[middle] < target) left = middle + 1;
            else right = middle;
        }
        return left;
    }

    int searchInsert(ds::Vector<int>& nums, int target) {
        return searchInsert2(nums, target);
    }
};
