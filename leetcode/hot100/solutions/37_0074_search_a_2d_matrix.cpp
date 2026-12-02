// 74. 搜索二维矩阵
// https://leetcode.cn/problems/search-a-2d-matrix/

#include "../../../data_structures/Vector.h"
#include "../StudyAlgorithms.h"

namespace ds = jgl::ds;
namespace study = jgl::study;

class Solution {
public:
    // 先按照各行首元素找行，再在该行二分。
    bool searchMatrix1(ds::Vector<ds::Vector<int>>& matrix, int target) {
        int left = 0, right = static_cast<int>(matrix.size());
        while (left < right) {
            int middle = left + (right - left) / 2;
            if (matrix[middle][0] <= target) left = middle + 1;
            else right = middle;
        }
        if (left == 0) return false;
        const auto& row = matrix[left - 1];
        auto found = study::lowerBound(row.begin(), row.end(), target);
        return found != row.end() && *found == target;
    }

    // 把矩阵当成一维有序数组，用除法和取模还原位置。
    bool searchMatrix2(ds::Vector<ds::Vector<int>>& matrix, int target) {
        int cols = static_cast<int>(matrix[0].size());
        int left = 0, right = static_cast<int>(matrix.size()) * cols - 1;
        while (left <= right) {
            int index = left + (right - left) / 2;
            int value = matrix[index / cols][index % cols];
            if (value == target) return true;
            if (value < target) left = index + 1;
            else right = index - 1;
        }
        return false;
    }

    bool searchMatrix(ds::Vector<ds::Vector<int>>& matrix, int target) {
        return searchMatrix2(matrix, target);
    }
};
