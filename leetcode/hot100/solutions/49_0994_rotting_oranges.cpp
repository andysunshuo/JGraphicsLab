// 994. 腐烂的橘子
// https://leetcode.cn/problems/rotting-oranges/

#include "../../../data_structures/Queue.h"
#include "../../../data_structures/Vector.h"
#include "../StudyAlgorithms.h"

namespace ds = jgl::ds;
namespace study = jgl::study;

class Solution {
public:
    // 每分钟扫描网格，用临时标记区分当前分钟和上一分钟的烂橘子。
    int orangesRotting1(ds::Vector<ds::Vector<int>>& grid) {
        int rows = static_cast<int>(grid.size()), cols = static_cast<int>(grid[0].size());
        const int dr[]{1, 0, -1, 0}, dc[]{0, 1, 0, -1};
        int minutes = 0;
        while (true) {
            bool changed = false;
            for (int r = 0; r < rows; ++r) {
                for (int c = 0; c < cols; ++c) {
                    if (grid[r][c] != 2) continue;
                    for (int d = 0; d < 4; ++d) {
                        int nr = r + dr[d], nc = c + dc[d];
                        if (nr >= 0 && nr < rows && nc >= 0 && nc < cols && grid[nr][nc] == 1) {
                            grid[nr][nc] = 3;
                            changed = true;
                        }
                    }
                }
            }
            if (!changed) break;
            ++minutes;
            for (auto& row : grid)
                for (auto& cell : row)
                    if (cell == 3) cell = 2;
        }
        for (const auto& row : grid)
            for (int cell : row)
                if (cell == 1) return -1;
        return minutes;
    }

    // 多源 BFS。从所有烂橘子同步出发，每层代表一分钟。
    int orangesRotting2(ds::Vector<ds::Vector<int>>& grid) {
        int rows = static_cast<int>(grid.size()), cols = static_cast<int>(grid[0].size());
        ds::Queue<study::Pair<int, int>> pending;
        int fresh = 0;
        for (int r = 0; r < rows; ++r) {
            for (int c = 0; c < cols; ++c) {
                if (grid[r][c] == 2) pending.emplace(r, c);
                fresh += grid[r][c] == 1;
            }
        }
        const int dr[]{1, 0, -1, 0}, dc[]{0, 1, 0, -1};
        int minutes = 0;
        while (fresh && !pending.empty()) {
            for (auto width = pending.size(); width > 0; --width) {
                auto [r, c] = pending.front();
                pending.dequeue();
                for (int d = 0; d < 4; ++d) {
                    int nr = r + dr[d], nc = c + dc[d];
                    if (nr < 0 || nr >= rows || nc < 0 || nc >= cols || grid[nr][nc] != 1)
                        continue;
                    grid[nr][nc] = 2;
                    pending.emplace(nr, nc);
                    --fresh;
                }
            }
            ++minutes;
        }
        return fresh ? -1 : minutes;
    }

    int orangesRotting(ds::Vector<ds::Vector<int>>& grid) {
        return orangesRotting2(grid);
    }
};
