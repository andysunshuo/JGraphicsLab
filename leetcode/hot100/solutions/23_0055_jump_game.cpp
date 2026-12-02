// 55. 跳跃游戏
// https://leetcode.cn/problems/jump-game/

#include "../../../data_structures/Vector.h"
#include "../StudyAlgorithms.h"

namespace ds = jgl::ds;
namespace study = jgl::study;

class Solution {
public:
    // 逆向找能直接跳到当前目标的最早位置。
    bool canJump1(ds::Vector<int>& nums) {
        int goal = static_cast<int>(nums.size()) - 1;
        for (int i = goal - 1; i >= 0; --i)
            if (i + nums[i] >= goal) goal = i;
        return goal == 0;
    }

    // 正向扩大最远可达下标，遇到超出范围的位置就失败。
    bool canJump2(ds::Vector<int>& nums) {
        int farthest = 0, last = static_cast<int>(nums.size()) - 1;
        for (int i = 0; i <= last && i <= farthest; ++i) {
            farthest = study::maxValue(farthest, i + nums[i]);
            if (farthest >= last) return true;
        }
        return false;
    }

    bool canJump(ds::Vector<int>& nums) {
        return canJump2(nums);
    }
};
