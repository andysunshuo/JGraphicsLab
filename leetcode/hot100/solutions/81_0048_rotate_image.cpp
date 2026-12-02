// 48. 旋转图像
// https://leetcode.cn/problems/rotate-image/

#include "../../../data_structures/Vector.h"
#include "../StudyAlgorithms.h"

namespace ds = jgl::ds;
namespace study = jgl::study;

class Solution {
public:
    // 按层轮换四个点，逐圈完成旋转。
    void rotate1(ds::Vector<ds::Vector<int>>& matrix) {
        int n = static_cast<int>(matrix.size());
        for (int layer = 0; layer < n / 2; ++layer) {
            int end = n - 1 - layer;
            for (int col = layer; col < end; ++col) {
                int opposite = n - 1 - col;
                int top = matrix[layer][col];
                matrix[layer][col] = matrix[opposite][layer];
                matrix[opposite][layer] = matrix[end][opposite];
                matrix[end][opposite] = matrix[col][end];
                matrix[col][end] = top;
            }
        }
    }

    // 主对角线转置，再反转每一行。
    void rotate2(ds::Vector<ds::Vector<int>>& matrix) {
        int n = static_cast<int>(matrix.size());
        for (int r = 0; r < n; ++r)
            for (int c = r + 1; c < n; ++c) study::swapValues(matrix[r][c], matrix[c][r]);
        for (auto& row : matrix) study::reverse(row.begin(), row.end());
    }

    void rotate(ds::Vector<ds::Vector<int>>& matrix) {
        rotate2(matrix);
    }
};
