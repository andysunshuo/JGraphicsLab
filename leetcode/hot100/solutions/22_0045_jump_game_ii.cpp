// 45. 跳跃游戏 II
// https://leetcode.cn/problems/jump-game-ii/

#include "../../../data_structures/Vector.h"
#include "../StudyAlgorithms.h"

namespace ds = jgl::ds;
namespace study = jgl::study;

class Solution {
public:
    // 动态规划从每个可达位置向后松弛。最坏 O(n²)。
    int jump1(ds::Vector<int>& nums) {
        int n = static_cast<int>(nums.size());
        ds::Vector<int> jumps(n, n);
        jumps[0] = 0;
        for (int i = 0; i < n; ++i) {
            if (jumps[i] == n) continue;
            int end = study::minValue(n - 1, i + nums[i]);
            for (int j = i + 1; j <= end; ++j) jumps[j] = study::minValue(jumps[j], jumps[i] + 1);
        }
        return jumps.back();
    }

    // 贪心按层扩大范围。走到本层边界时必须多跳一步。
    int jump2(ds::Vector<int>& nums) {
        int n = static_cast<int>(nums.size());
        int jumps = 0, boundary = 0, farthest = 0;
        for (int i = 0; i + 1 < n; ++i) {
            farthest = study::maxValue(farthest, i + nums[i]);
            if (i == boundary) {
                ++jumps;
                boundary = farthest;
                if (boundary >= n - 1) break;
            }
        }
        return jumps;
    }

    int jump(ds::Vector<int>& nums) {
        return jump2(nums);
    }
};
