// 118. 杨辉三角
// https://leetcode.cn/problems/pascals-triangle/

#include <utility>

#include "../../../data_structures/Vector.h"

namespace ds = jgl::ds;

class Solution {
public:
    // 逐行使用二项式系数递推 C(i,k+1) = C(i,k)*(i-k)/(k+1)。
    ds::Vector<ds::Vector<int>> generate1(int numRows) {
        ds::Vector<ds::Vector<int>> result;
        for (int row = 0; row < numRows; ++row) {
            result.emplace_back();
            long long coefficient = 1;
            for (int col = 0; col <= row; ++col) {
                result.back().push_back(static_cast<int>(coefficient));
                coefficient = coefficient * (row - col) / (col + 1);
            }
        }
        return result;
    }

    // 每个非边界元素等于上一行的左上和右上之和。
    ds::Vector<ds::Vector<int>> generate2(int numRows) {
        ds::Vector<ds::Vector<int>> result;
        for (int i = 0; i < numRows; ++i) {
            ds::Vector<int> row(i + 1, 1);
            for (int j = 1; j < i; ++j) row[j] = result.back()[j - 1] + result.back()[j];
            result.push_back(std::move(row));
        }
        return result;
    }

    ds::Vector<ds::Vector<int>> generate(int numRows) {
        return generate2(numRows);
    }
};
