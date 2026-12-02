// 39. 组合总和
// https://leetcode.cn/problems/combination-sum/

#include <cstddef>
#include <utility>

#include "../../../data_structures/Vector.h"
#include "../StudyAlgorithms.h"

namespace ds = jgl::ds;
namespace study = jgl::study;

class Solution {
public:
    // 完全背包式枚举。按候选值逐个扩展，避免生成同一组合的不同排列。
    ds::Vector<ds::Vector<int>> combinationSum1(ds::Vector<int>& candidates, int target) {
        ds::Vector<ds::Vector<ds::Vector<int>>> combinations(target + 1);
        combinations[0].push_back({});
        for (int value : candidates) {
            for (int sum = value; sum <= target; ++sum) {
                for (const auto& prefix : combinations[sum - value]) {
                    auto next = prefix;
                    next.push_back(value);
                    combinations[sum].push_back(std::move(next));
                }
            }
        }
        return combinations[target];
    }

    // 回溯按非递减顺序选值，允许重复使用当前值，剩余和不够时剪枝。
    ds::Vector<ds::Vector<int>> combinationSum2(ds::Vector<int>& candidates, int target) {
        auto ordered = candidates;
        study::mergeSort(ordered.begin(), ordered.end());
        ds::Vector<ds::Vector<int>> combinations;
        ds::Vector<int> path;
        const auto visit = [&](const auto& self, std::size_t first, int remaining) -> void {
            if (remaining == 0) {
                combinations.push_back(path);
                return;
            }
            for (std::size_t i = first; i < ordered.size() && ordered[i] <= remaining; ++i) {
                path.push_back(ordered[i]);
                self(self, i, remaining - ordered[i]);
                path.pop_back();
            }
        };
        visit(visit, 0, target);
        return combinations;
    }

    ds::Vector<ds::Vector<int>> combinationSum(ds::Vector<int>& candidates, int target) {
        return combinationSum2(candidates, target);
    }
};
