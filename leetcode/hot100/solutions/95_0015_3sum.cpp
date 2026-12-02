// 15. 三数之和
// https://leetcode.cn/problems/3sum/

#include <cstddef>

#include "../../../data_structures/HashSet.h"
#include "../../../data_structures/Vector.h"
#include "../StudyAlgorithms.h"

namespace ds = jgl::ds;
namespace study = jgl::study;

class Solution {
public:
    // 每轮固定一项，用哈希表求两数之和，排序后的三元组用于去重。
    ds::Vector<ds::Vector<int>> threeSum1(ds::Vector<int>& nums) {
        struct Triple {
            int first;
            int second;
            int third;
            bool operator==(const Triple&) const = default;
        };
        struct TripleHash {
            std::size_t operator()(const Triple& triple) const {
                std::size_t hash = 2166136261u;
                const int values[]{triple.first, triple.second, triple.third};
                for (int value : values) {
                    hash ^= static_cast<std::size_t>(value);
                    hash *= 16777619u;
                }
                return hash;
            }
        };

        ds::HashSet<Triple, TripleHash> unique;
        ds::Vector<ds::Vector<int>> result;
        int n = static_cast<int>(nums.size());
        for (int first = 0; first < n; ++first) {
            ds::HashSet<int> seen;
            for (int i = first + 1; i < n; ++i) {
                int other = -nums[first] - nums[i];
                if (seen.contains(other)) {
                    int a = nums[first], b = nums[i], c = other;
                    if (b < a) study::swapValues(a, b);
                    if (c < b) study::swapValues(b, c);
                    if (b < a) study::swapValues(a, b);
                    if (unique.insert({a, b, c})) result.push_back({a, b, c});
                }
                seen.insert(nums[i]);
            }
        }
        return result;
    }

    // 排序 + 双指针。找到一个解之后跳过两端相同的值。O(n²)。
    ds::Vector<ds::Vector<int>> threeSum2(ds::Vector<int>& nums) {
        study::mergeSort(nums.begin(), nums.end());
        ds::Vector<ds::Vector<int>> result;
        int n = static_cast<int>(nums.size());
        for (int first = 0; first + 2 < n && nums[first] <= 0; ++first) {
            if (first && nums[first] == nums[first - 1]) continue;
            int left = first + 1, right = n - 1;
            while (left < right) {
                int sum = nums[first] + nums[left] + nums[right];
                if (sum < 0) ++left;
                else if (sum > 0) --right;
                else {
                    result.push_back({nums[first], nums[left], nums[right]});
                    int low = nums[left], high = nums[right];
                    while (left < right && nums[left] == low) ++left;
                    while (left < right && nums[right] == high) --right;
                }
            }
        }
        return result;
    }

    ds::Vector<ds::Vector<int>> threeSum(ds::Vector<int>& nums) {
        return threeSum2(nums);
    }
};
