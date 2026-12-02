// 34. 在排序数组中查找元素的第一个和最后一个位置
// https://leetcode.cn/problems/find-first-and-last-position-of-element-in-sorted-array/

#include "../../../data_structures/Vector.h"
#include "../StudyAlgorithms.h"

namespace ds = jgl::ds;
namespace study = jgl::study;

class Solution {
public:
    // 从两侧找同值段的边界。O(n) 对照版，大数据使用方法 2。
    ds::Vector<int> searchRange1(ds::Vector<int>& nums, int target) {
        int first = 0, last = static_cast<int>(nums.size()) - 1;
        while (first <= last && nums[first] < target) ++first;
        while (first <= last && nums[last] > target) --last;
        if (first > last || nums[first] != target) return {-1, -1};
        return {first, last};
    }

    // 两次二分得到第一个 >= target 和第一个 > target。O(log n)。
    ds::Vector<int> searchRange2(ds::Vector<int>& nums, int target) {
        auto first = study::lowerBound(nums.begin(), nums.end(), target);
        if (first == nums.end() || *first != target) return {-1, -1};
        auto after = study::upperBound(first, nums.end(), target);
        return {static_cast<int>(first - nums.begin()), static_cast<int>(after - nums.begin() - 1)};
    }

    ds::Vector<int> searchRange(ds::Vector<int>& nums, int target) {
        return searchRange2(nums, target);
    }
};
