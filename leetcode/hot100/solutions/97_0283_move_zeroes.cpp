// 283. 移动零
// https://leetcode.cn/problems/move-zeroes/

#include "../../../data_structures/Vector.h"
#include "../StudyAlgorithms.h"

namespace ds = jgl::ds;
namespace study = jgl::study;

class Solution {
public:
    // 将非零项压紧，然后填充尾部零。
    void moveZeroes1(ds::Vector<int>& nums) {
        int write = 0;
        for (int value : nums) {
            if (value) nums[write++] = value;
        }
        study::fill(nums.begin() + write, nums.end(), 0);
    }

    // 扫到非零项时与最前面的空位交换，维护非零项的顺序。
    void moveZeroes2(ds::Vector<int>& nums) {
        int write = 0;
        for (int read = 0; read < static_cast<int>(nums.size()); ++read) {
            if (!nums[read]) continue;
            if (read != write) study::swapValues(nums[read], nums[write]);
            ++write;
        }
    }

    void moveZeroes(ds::Vector<int>& nums) {
        moveZeroes2(nums);
    }
};
