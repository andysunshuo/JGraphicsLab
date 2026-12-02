// 560. 和为 K 的子数组
// https://leetcode.cn/problems/subarray-sum-equals-k/

#include "../../../data_structures/HashMap.h"
#include "../../../data_structures/Vector.h"

namespace ds = jgl::ds;

class Solution {
public:
    // 枚举起点，滚动相加。O(n²)，大输入可能超时。
    int subarraySum1(ds::Vector<int>& nums, int k) {
        int n = static_cast<int>(nums.size()), count = 0;
        for (int left = 0; left < n; ++left) {
            int sum = 0;
            for (int right = left; right < n; ++right) {
                sum += nums[right];
                count += sum == k;
            }
        }
        return count;
    }

    // 前缀和差为 k，哈希统计相应旧前缀出现了多少次。
    int subarraySum2(ds::Vector<int>& nums, int k) {
        ds::HashMap<int, int> frequencies;
        frequencies.insert(0, 1);
        int prefix = 0, count = 0;
        for (int value : nums) {
            prefix += value;
            if (const int* occurrences = frequencies.find(prefix - k)) {
                count += *occurrences;
            }
            ++frequencies[prefix];
        }
        return count;
    }

    int subarraySum(ds::Vector<int>& nums, int k) {
        return subarraySum2(nums, k);
    }
};
