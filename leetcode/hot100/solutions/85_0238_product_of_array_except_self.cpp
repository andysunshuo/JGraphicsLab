// 238. 除自身以外数组的乘积
// https://leetcode.cn/problems/product-of-array-except-self/

#include "../../../data_structures/Vector.h"

namespace ds = jgl::ds;

class Solution {
public:
    // 分别预计算各位置两侧的乘积。
    ds::Vector<int> productExceptSelf1(ds::Vector<int>& nums) {
        int n = static_cast<int>(nums.size());
        ds::Vector<int> left(n, 1), right(n, 1);
        for (int i = 1; i < n; ++i) left[i] = left[i - 1] * nums[i - 1];
        for (int i = n - 2; i >= 0; --i) right[i] = right[i + 1] * nums[i + 1];
        for (int i = 0; i < n; ++i) left[i] *= right[i];
        return left;
    }

    // 输出先存前缀，后缀积只用一个变量滚动。
    ds::Vector<int> productExceptSelf2(ds::Vector<int>& nums) {
        int n = static_cast<int>(nums.size());
        ds::Vector<int> result(n, 1);
        for (int i = 1; i < n; ++i) result[i] = result[i - 1] * nums[i - 1];
        int suffix = 1;
        for (int i = n - 1; i >= 0; --i) {
            result[i] *= suffix;
            if (i > 0) suffix *= nums[i];
        }
        return result;
    }

    ds::Vector<int> productExceptSelf(ds::Vector<int>& nums) {
        return productExceptSelf2(nums);
    }
};
