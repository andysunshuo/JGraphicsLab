// 136. 只出现一次的数字
// https://leetcode.cn/problems/single-number/

#include "../../../data_structures/HashMap.h"
#include "../../../data_structures/Vector.h"

namespace ds = jgl::ds;

class Solution {
public:
    // 哈希计数对照版。使用了 O(n) 额外空间，超出题目的空间要求。
    int singleNumber1(ds::Vector<int>& nums) {
        ds::HashMap<int, int> frequency;
        for (int value : nums) ++frequency[value];
        int result = 0;
        frequency.forEach([&](int value, int count) {
            if (count == 1) result = value;
        });
        return result;
    }

    // x ^ x = 0，所有成对出现的值相互抵消。O(n) 时间、O(1) 空间。
    int singleNumber2(ds::Vector<int>& nums) {
        int result = 0;
        for (int value : nums) result ^= value;
        return result;
    }

    int singleNumber(ds::Vector<int>& nums) {
        return singleNumber2(nums);
    }
};
