// 198. 打家劫舍
// https://leetcode.cn/problems/house-robber/

#include <cstddef>

#include "../../../data_structures/Vector.h"
#include "../StudyAlgorithms.h"

namespace ds = jgl::ds;
namespace study = jgl::study;

class Solution {
public:
    // 记忆化搜索。从第 i 家开始，可以跳过它或抢它并跳过下一家。
    int rob1(ds::Vector<int>& nums) {
        ds::Vector<int> memo(nums.size(), -1);
        const auto solve = [&](const auto& self, std::size_t i) -> int {
            if (i >= nums.size()) return 0;
            if (memo[i] != -1) return memo[i];
            return memo[i] = study::maxValue(self(self, i + 1), nums[i] + self(self, i + 2));
        };
        return solve(solve, 0);
    }

    // 滚动状态。加入当前房屋后，最优值只取决于前两段前缀。
    int rob2(ds::Vector<int>& nums) {
        int before = 0, current = 0;
        for (int value : nums) {
            int next = study::maxValue(current, before + value);
            before = current;
            current = next;
        }
        return current;
    }

    int rob(ds::Vector<int>& nums) {
        return rob2(nums);
    }
};
