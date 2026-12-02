// 75. 颜色分类
// https://leetcode.cn/problems/sort-colors/

#include "../../../data_structures/Vector.h"
#include "../StudyAlgorithms.h"

namespace ds = jgl::ds;
namespace study = jgl::study;

class Solution {
public:
    // 计数后重写数组。两次扫描，额外空间 O(1)。
    void sortColors1(ds::Vector<int>& nums) {
        int count[3]{};
        for (int value : nums) ++count[value];
        auto write = nums.begin();
        for (int color = 0; color < 3; ++color)
            for (int i = 0; i < count[color]; ++i)
                *write++ = color;
    }

    // 荷兰国旗，交换进来的未知值还需检查，因此换出 2 时不推进扫描下标。
    void sortColors2(ds::Vector<int>& nums) {
        int zero = 0, scan = 0, two = static_cast<int>(nums.size()) - 1;
        while (scan <= two) {
            if (nums[scan] == 0) study::swapValues(nums[zero++], nums[scan++]);
            else if (nums[scan] == 2) study::swapValues(nums[scan], nums[two--]);
            else ++scan;
        }
    }

    void sortColors(ds::Vector<int>& nums) {
        sortColors2(nums);
    }
};
