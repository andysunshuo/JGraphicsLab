// 79. 单词搜索
// https://leetcode.cn/problems/word-search/

#include <cstddef>
#include <cstdint>
#include <utility>

#include "../../../data_structures/Array.h"
#include "../../../data_structures/String.h"
#include "../../../data_structures/Vector.h"
#include "../StudyAlgorithms.h"

namespace ds = jgl::ds;
namespace study = jgl::study;

class Solution {
public:
    // 题目最多 36 个格子，可用一个位掩码按值传递已访问位置。
    bool exist1(ds::Vector<ds::Vector<char>>& board, ds::String word) {
        int rows = static_cast<int>(board.size()), cols = static_cast<int>(board[0].size());
        const int dr[]{1, 0, -1, 0}, dc[]{0, 1, 0, -1};
        const auto visit = [&](const auto& self, int r, int c, std::size_t i, std::uint64_t used) -> bool {
            if (r < 0 || r >= rows || c < 0 || c >= cols || board[r][c] != word[i]) return false;
            auto bit = std::uint64_t{1} << (r * cols + c);
            if (used & bit) return false;
            if (i + 1 == word.size()) return true;
            for (int d = 0; d < 4; ++d)
                if (self(self, r + dr[d], c + dc[d], i + 1, used | bit)) return true;
            return false;
        };
        for (int r = 0; r < rows; ++r)
            for (int c = 0; c < cols; ++c)
                if (visit(visit, r, c, 0, 0)) return true;
        return false;
    }

    // 先做频次剪枝并选择更少见的端点开始，搜索时原地标记并恢复网格。
    bool exist2(ds::Vector<ds::Vector<char>>& board, ds::String word) {
        ds::Array<int, 256> count{};
        for (const auto& row : board)
            for (unsigned char c : row) ++count[c];
        ds::Array<int, 256> need{};
        for (unsigned char c : word)
            if (++need[c] > count[c]) return false;
        if (count[static_cast<unsigned char>(word.front())] >
            count[static_cast<unsigned char>(word.back())]) study::reverse(word.begin(), word.end());
        int rows = static_cast<int>(board.size()), cols = static_cast<int>(board[0].size());
        const auto visit = [&](const auto& self, int r, int c, std::size_t i) -> bool {
            if (r < 0 || r >= rows || c < 0 || c >= cols || board[r][c] != word[i]) return false;
            if (i + 1 == word.size()) return true;
            auto& cell = board[r][c];
            char letter = cell;
            cell = '#';
            bool found = self(self, r + 1, c, i + 1) || self(self, r - 1, c, i + 1) ||
                         self(self, r, c + 1, i + 1) || self(self, r, c - 1, i + 1);
            cell = letter;
            return found;
        };
        for (int r = 0; r < rows; ++r)
            for (int c = 0; c < cols; ++c)
                if (visit(visit, r, c, 0)) return true;
        return false;
    }

    bool exist(ds::Vector<ds::Vector<char>>& board, ds::String word) {
        return exist2(board, std::move(word));
    }
};
