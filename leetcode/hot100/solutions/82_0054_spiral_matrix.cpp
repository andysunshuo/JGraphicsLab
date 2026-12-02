// 54. 螺旋矩阵
// https://leetcode.cn/problems/spiral-matrix/

#include "../../../data_structures/Vector.h"

namespace ds = jgl::ds;

class Solution {
public:
    // 模拟行走。撞到边界或已经访问的单元时转向。
    ds::Vector<int> spiralOrder1(ds::Vector<ds::Vector<int>>& matrix) {
        int rows = static_cast<int>(matrix.size()), cols = static_cast<int>(matrix[0].size());
        ds::Vector<ds::Vector<bool>> visited(rows, ds::Vector<bool>(cols));
        const int dr[]{0, 1, 0, -1}, dc[]{1, 0, -1, 0};
        int row = 0, col = 0, direction = 0;
        ds::Vector<int> result;
        for (int step = 0; step < rows * cols; ++step) {
            result.push_back(matrix[row][col]);
            visited[row][col] = true;
            int r = row + dr[direction], c = col + dc[direction];
            if (r < 0 || r >= rows || c < 0 || c >= cols || visited[r][c])
                direction = (direction + 1) % 4;
            row += dr[direction];
            col += dc[direction];
        }
        return result;
    }

    // 每走完一条边就收缩边界，避免额外访问表。
    ds::Vector<int> spiralOrder2(ds::Vector<ds::Vector<int>>& matrix) {
        int top = 0, bottom = static_cast<int>(matrix.size()) - 1;
        int left = 0, right = static_cast<int>(matrix[0].size()) - 1;
        ds::Vector<int> result;
        while (top <= bottom && left <= right) {
            for (int c = left; c <= right; ++c) result.push_back(matrix[top][c]);
            ++top;
            for (int r = top; r <= bottom; ++r) result.push_back(matrix[r][right]);
            --right;
            if (top <= bottom) {
                for (int c = right; c >= left; --c) result.push_back(matrix[bottom][c]);
                --bottom;
            }
            if (left <= right) {
                for (int r = bottom; r >= top; --r) result.push_back(matrix[r][left]);
                ++left;
            }
        }
        return result;
    }

    ds::Vector<int> spiralOrder(ds::Vector<ds::Vector<int>>& matrix) {
        return spiralOrder2(matrix);
    }
};
