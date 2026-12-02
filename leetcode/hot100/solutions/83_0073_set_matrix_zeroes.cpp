// 73. 矩阵置零
// https://leetcode.cn/problems/set-matrix-zeroes/

#include "../../../data_structures/Vector.h"
#include "../StudyAlgorithms.h"

namespace ds = jgl::ds;
namespace study = jgl::study;

class Solution {
public:
    // 记录每一行和每一列是否出现零。
    void setZeroes1(ds::Vector<ds::Vector<int>>& matrix) {
        int rows = static_cast<int>(matrix.size()), cols = static_cast<int>(matrix[0].size());
        ds::Vector<bool> zeroRow(rows), zeroCol(cols);
        for (int r = 0; r < rows; ++r)
            for (int c = 0; c < cols; ++c)
                if (matrix[r][c] == 0) zeroRow[r] = zeroCol[c] = true;
        for (int r = 0; r < rows; ++r)
            for (int c = 0; c < cols; ++c)
                if (zeroRow[r] || zeroCol[c]) matrix[r][c] = 0;
    }

    // 复用第一行和第一列存标记，最后再处理这两个边界。
    void setZeroes2(ds::Vector<ds::Vector<int>>& matrix) {
        int rows = static_cast<int>(matrix.size()), cols = static_cast<int>(matrix[0].size());
        bool zeroRow = false, zeroCol = false;
        for (int c = 0; c < cols; ++c) zeroRow |= matrix[0][c] == 0;
        for (int r = 0; r < rows; ++r) zeroCol |= matrix[r][0] == 0;
        for (int r = 1; r < rows; ++r)
            for (int c = 1; c < cols; ++c)
                if (matrix[r][c] == 0) matrix[r][0] = matrix[0][c] = 0;
        for (int r = 1; r < rows; ++r)
            for (int c = 1; c < cols; ++c)
                if (matrix[r][0] == 0 || matrix[0][c] == 0) matrix[r][c] = 0;
        if (zeroRow) study::fill(matrix[0].begin(), matrix[0].end(), 0);
        if (zeroCol)
            for (auto& row : matrix) row[0] = 0;
    }

    void setZeroes(ds::Vector<ds::Vector<int>>& matrix) {
        setZeroes2(matrix);
    }
};
