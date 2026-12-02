// 240. 搜索二维矩阵 II
// https://leetcode.cn/problems/search-a-2d-matrix-ii/

#include "../../../data_structures/Vector.h"
#include "../StudyAlgorithms.h"

namespace ds = jgl::ds;
namespace study = jgl::study;

class Solution {
public:
    // 每一行分别做二分。O(m log n)。
    bool searchMatrix1(ds::Vector<ds::Vector<int>>& matrix, int target) {
        for (const auto& row : matrix) {
            auto found = study::lowerBound(row.begin(), row.end(), target);
            if (found != row.end() && *found == target) return true;
        }
        return false;
    }

    // 从右上角搜索，每一步排除一整行或一整列。
    bool searchMatrix2(ds::Vector<ds::Vector<int>>& matrix, int target) {
        int row = 0, col = static_cast<int>(matrix[0].size()) - 1;
        while (row < static_cast<int>(matrix.size()) && col >= 0) {
            int value = matrix[row][col];
            if (value == target) return true;
            if (value < target) ++row;
            else --col;
        }
        return false;
    }

    bool searchMatrix(ds::Vector<ds::Vector<int>>& matrix, int target) {
        return searchMatrix2(matrix, target);
    }
};
