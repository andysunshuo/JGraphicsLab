// 152. 乘积最大子数组
// https://leetcode.cn/problems/maximum-product-subarray/

#include <cstddef>

#include "../../../data_structures/Vector.h"
#include "../StudyAlgorithms.h"

namespace ds = jgl::ds;
namespace study = jgl::study;

class Solution {
public:
    // 双向连乘。零分割区间，奇数个负数的区间要舍弃一侧的一段。
    int maxProduct1(ds::Vector<int>& nums) {
        long long fromLeft = 1, fromRight = 1, best = nums.front();
        auto n = nums.size();
        for (std::size_t i = 0; i < n; ++i) {
            fromLeft *= nums[i];
            fromRight *= nums[n - 1 - i];
            best = study::maxValue(best, study::maxValue(fromLeft, fromRight));
            if (!fromLeft) fromLeft = 1;
            if (!fromRight) fromRight = 1;
        }
        return static_cast<int>(best);
    }

    // 同时跟踪以当前位置结尾的最大和最小乘积，负数会翻转大小关系。
    int maxProduct2(ds::Vector<int>& nums) {
        long long high = nums.front(), low = high, best = high;
        for (std::size_t i = 1; i < nums.size(); ++i) {
            long long value = nums[i];
            if (value < 0) study::swapValues(high, low);
            high = study::maxValue(value, high * value);
            low = study::minValue(value, low * value);
            best = study::maxValue(best, high);
        }
        return static_cast<int>(best);
    }

    int maxProduct(ds::Vector<int>& nums) {
        return maxProduct2(nums);
    }
};
