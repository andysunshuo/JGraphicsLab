// 200. 岛屿数量
// https://leetcode.cn/problems/number-of-islands/

#include "../../../data_structures/DisjointSet.h"
#include "../../../data_structures/Queue.h"
#include "../../../data_structures/Vector.h"
#include "../StudyAlgorithms.h"

namespace ds = jgl::ds;
namespace study = jgl::study;

class Solution {
public:
    // 并查集。只检查上方和左方，合并两个不同集合时减少岛屿计数。
    int numIslands1(ds::Vector<ds::Vector<char>>& grid) {
        if (grid.empty()) return 0;
        int rows = static_cast<int>(grid.size()), cols = static_cast<int>(grid[0].size());
        ds::DisjointSet land(rows * cols);
        int islands = 0;
        for (int r = 0; r < rows; ++r) {
            for (int c = 0; c < cols; ++c) {
                if (grid[r][c] != '1') continue;
                ++islands;
                int id = r * cols + c;
                if (r > 0 && grid[r - 1][c] == '1' && land.unite(id, id - cols)) --islands;
                if (c > 0 && grid[r][c - 1] == '1' && land.unite(id, id - 1)) --islands;
            }
        }
        return islands;
    }

    // BFS 一次淹没一座岛屿。会把访问过的陆地改成 '0'。
    int numIslands2(ds::Vector<ds::Vector<char>>& grid) {
        if (grid.empty()) return 0;
        int rows = static_cast<int>(grid.size()), cols = static_cast<int>(grid[0].size());
        const int dr[]{1, 0, -1, 0}, dc[]{0, 1, 0, -1};
        int islands = 0;
        ds::Queue<study::Pair<int, int>> pending;
        for (int r = 0; r < rows; ++r) {
            for (int c = 0; c < cols; ++c) {
                if (grid[r][c] != '1') continue;
                ++islands;
                grid[r][c] = '0';
                pending.emplace(r, c);
                while (!pending.empty()) {
                    auto [row, col] = pending.front();
                    pending.dequeue();
                    for (int d = 0; d < 4; ++d) {
                        int nr = row + dr[d], nc = col + dc[d];
                        if (nr < 0 || nr >= rows || nc < 0 || nc >= cols || grid[nr][nc] != '1')
                            continue;
                        grid[nr][nc] = '0';
                        pending.emplace(nr, nc);
                    }
                }
            }
        }
        return islands;
    }

    int numIslands(ds::Vector<ds::Vector<char>>& grid) {
        return numIslands2(grid);
    }
};
