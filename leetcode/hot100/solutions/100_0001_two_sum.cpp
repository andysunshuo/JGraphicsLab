// 1. 两数之和
// https://leetcode.cn/problems/two-sum/

#include "../../../data_structures/HashMap.h"
#include "../../../data_structures/Vector.h"
#include "../StudyAlgorithms.h"

namespace ds = jgl::ds;
namespace study = jgl::study;

class Solution {
public:
    // 暴力枚举。O(n²) 时间，O(1) 空间。
    ds::Vector<int> twoSum1(ds::Vector<int>& nums, int target) {
        int n = static_cast<int>(nums.size());
        for (int i = 0; i < n; ++i) {
            for (int j = i + 1; j < n; ++j)
                if (nums[i] + nums[j] == target) return {i, j};
        }
        return {};
    }

    // 补数哈希。先查找，再记录当前元素，避免重复使用同一个位置。
    ds::Vector<int> twoSum2(ds::Vector<int>& nums, int target) {
        ds::HashMap<int, int> positions;
        for (int i = 0; i < static_cast<int>(nums.size()); ++i) {
            if (const int* index = positions.find(target - nums[i])) {
                return {*index, i};
            }
            positions[nums[i]] = i;
        }
        return {};
    }

    // 排序后双指针，排序时保留原下标。O(n log n)。
    ds::Vector<int> twoSum3(ds::Vector<int>& nums, int target) {
        ds::Vector<study::Pair<int, int>> ordered;
        for (int i = 0; i < static_cast<int>(nums.size()); ++i) ordered.emplace_back(nums[i], i);
        study::mergeSort(ordered.begin(), ordered.end());
        int left = 0, right = static_cast<int>(ordered.size()) - 1;
        while (left < right) {
            long long sum = static_cast<long long>(ordered[left].first) + ordered[right].first;
            if (sum == target) return {ordered[left].second, ordered[right].second};
            if (sum < target) ++left;
            else --right;
        }
        return {};
    }

    ds::Vector<int> twoSum(ds::Vector<int>& nums, int target) {
        return twoSum2(nums, target);
    }
};
