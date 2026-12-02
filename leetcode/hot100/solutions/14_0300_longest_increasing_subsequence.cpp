// 300. 最长递增子序列
// https://leetcode.cn/problems/longest-increasing-subsequence/

#include "../../../data_structures/Vector.h"
#include "../StudyAlgorithms.h"

namespace ds = jgl::ds;
namespace study = jgl::study;

class Solution {
public:
    // dp[i] 是以 i 结尾的最长严格递增子序列。O(n²)。
    int lengthOfLIS1(ds::Vector<int>& nums) {
        ds::Vector<int> dp(nums.size(), 1);
        int best = 0, n = static_cast<int>(nums.size());
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < i; ++j)
                if (nums[j] < nums[i]) dp[i] = study::maxValue(dp[i], dp[j] + 1);
            best = study::maxValue(best, dp[i]);
        }
        return best;
    }

    // tails[i] 记录长度 i+1 的子序列可用的最小末尾。O(n log n)。
    int lengthOfLIS2(ds::Vector<int>& nums) {
        ds::Vector<int> tails;
        for (int value : nums) {
            auto position = study::lowerBound(tails.begin(), tails.end(), value);
            if (position == tails.end()) tails.push_back(value);
            else *position = value;
        }
        return static_cast<int>(tails.size());
    }

    int lengthOfLIS(ds::Vector<int>& nums) {
        return lengthOfLIS2(nums);
    }
};
