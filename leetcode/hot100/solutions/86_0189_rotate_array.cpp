// 189. 轮转数组
// https://leetcode.cn/problems/rotate-array/

#include "../../../data_structures/Vector.h"
#include "../StudyAlgorithms.h"

namespace ds = jgl::ds;
namespace study = jgl::study;

class Solution {
public:
    // 置换环。gcd(n,k) 给出环的数量。
    void rotate1(ds::Vector<int>& nums, int k) {
        if (nums.empty()) return;
        int n = static_cast<int>(nums.size());
        k %= n;
        int cycles = study::greatestCommonDivisor(n, k);
        for (int start = 0; start < cycles; ++start) {
            int index = start, carried = nums[index];
            do {
                int next = (index + k) % n;
                study::swapValues(carried, nums[next]);
                index = next;
            } while (index != start);
        }
    }

    // 整体反转之后，分别反转两段恢复它们的内部顺序。
    void rotate2(ds::Vector<int>& nums, int k) {
        if (nums.empty()) return;
        k %= static_cast<int>(nums.size());
        study::reverse(nums.begin(), nums.end());
        study::reverse(nums.begin(), nums.begin() + k);
        study::reverse(nums.begin() + k, nums.end());
    }

    void rotate(ds::Vector<int>& nums, int k) {
        rotate2(nums, k);
    }
};
