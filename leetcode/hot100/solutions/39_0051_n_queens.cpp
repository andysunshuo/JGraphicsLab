// 51. N 皇后
// https://leetcode.cn/problems/n-queens/

#include "../../../data_structures/String.h"
#include "../../../data_structures/Vector.h"

namespace ds = jgl::ds;

class Solution {
public:
    // 三个标记表分别保护列、主对角线和副对角线。
    ds::Vector<ds::Vector<ds::String>> solveNQueens1(int n) {
        ds::Vector<ds::Vector<ds::String>> result;
        ds::Vector<ds::String> board(n, ds::String(n, '.'));
        ds::Vector<bool> columns(n), diagonal(2 * n - 1), antiDiagonal(2 * n - 1);
        const auto place = [&](const auto& self, int row) -> void {
            if (row == n) {
                result.push_back(board);
                return;
            }
            for (int col = 0; col < n; ++col) {
                int main = row - col + n - 1, anti = row + col;
                if (columns[col] || diagonal[main] || antiDiagonal[anti]) continue;
                columns[col] = diagonal[main] = antiDiagonal[anti] = true;
                board[row][col] = 'Q';
                self(self, row + 1);
                board[row][col] = '.';
                columns[col] = diagonal[main] = antiDiagonal[anti] = false;
            }
        };
        place(place, 0);
        return result;
    }

    // 位掩码枚举可用列，对角线威胁移位后传给下一行。
    ds::Vector<ds::Vector<ds::String>> solveNQueens2(int n) {
        unsigned int mask = (1u << n) - 1;
        ds::Vector<ds::Vector<ds::String>> result;
        ds::Vector<ds::String> board(n, ds::String(n, '.'));
        const auto place = [&](const auto& self, int row, unsigned int columns,
                               unsigned int downward, unsigned int upward) -> void {
            if (row == n) {
                result.push_back(board);
                return;
            }
            unsigned int choices = mask & ~(columns | downward | upward);
            while (choices) {
                unsigned int bit = choices & (0u - choices);
                choices ^= bit;
                int col = 0;
                for (auto bits = bit; bits > 1; bits >>= 1) ++col;
                board[row][col] = 'Q';
                self(self, row + 1, columns | bit, (downward | bit) << 1, (upward | bit) >> 1);
                board[row][col] = '.';
            }
        };
        place(place, 0, 0, 0, 0);
        return result;
    }

    ds::Vector<ds::Vector<ds::String>> solveNQueens(int n) {
        return solveNQueens2(n);
    }
};
