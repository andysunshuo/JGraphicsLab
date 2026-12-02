// 33. 搜索旋转排序数组
// https://leetcode.cn/problems/search-in-rotated-sorted-array/

#include "../../../data_structures/Vector.h"
#include "../StudyAlgorithms.h"

namespace ds = jgl::ds;
namespace study = jgl::study;

class Solution {
public:
    // 先找旋转点，再对所属的有序段做普通二分。
    int search1(ds::Vector<int>& nums, int target) {
        int left = 0, right = static_cast<int>(nums.size()) - 1;
        while (left < right) {
            int middle = left + (right - left) / 2;
            if (nums[middle] > nums[right]) left = middle + 1;
            else right = middle;
        }
        auto first = nums.begin(), last = nums.end();
        if (target <= nums.back()) first += left;
        else last = nums.begin() + left;
        auto found = study::lowerBound(first, last, target);
        return found != last && *found == target ? static_cast<int>(found - nums.begin()) : -1;
    }

    // 一次二分。每轮至少有一侧有序，用端点判断目标是否在这一侧。
    int search2(ds::Vector<int>& nums, int target) {
        int left = 0, right = static_cast<int>(nums.size()) - 1;
        while (left <= right) {
            int middle = left + (right - left) / 2;
            if (nums[middle] == target) return middle;
            if (nums[left] <= nums[middle]) {
                if (nums[left] <= target && target < nums[middle]) right = middle - 1;
                else left = middle + 1;
            } else {
                if (nums[middle] < target && target <= nums[right]) left = middle + 1;
                else right = middle - 1;
            }
        }
        return -1;
    }

    int search(ds::Vector<int>& nums, int target) {
        return search2(nums, target);
    }
};
