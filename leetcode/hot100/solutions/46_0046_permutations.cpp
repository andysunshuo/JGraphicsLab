// 46. 全排列
// https://leetcode.cn/problems/permutations/

#include <cstddef>

#include "../../../data_structures/Vector.h"
#include "../StudyAlgorithms.h"

namespace ds = jgl::ds;
namespace study = jgl::study;

class Solution {
public:
    // visited 标记当前路径已经选择过的下标。
    ds::Vector<ds::Vector<int>> permute1(ds::Vector<int>& nums) {
        ds::Vector<ds::Vector<int>> result;
        ds::Vector<int> path;
        ds::Vector<bool> used(nums.size());
        const auto visit = [&](const auto& self) -> void {
            if (path.size() == nums.size()) {
                result.push_back(path);
                return;
            }
            for (std::size_t i = 0; i < nums.size(); ++i) {
                if (used[i]) continue;
                used[i] = true;
                path.push_back(nums[i]);
                self(self);
                path.pop_back();
                used[i] = false;
            }
        };
        visit(visit);
        return result;
    }

    // 交换法。把后缀中的一个候选交换到当前位置，递归结束后复原。
    ds::Vector<ds::Vector<int>> permute2(ds::Vector<int>& nums) {
        ds::Vector<ds::Vector<int>> result;
        const auto visit = [&](const auto& self, std::size_t first) -> void {
            if (first == nums.size()) {
                result.push_back(nums);
                return;
            }
            for (std::size_t i = first; i < nums.size(); ++i) {
                study::swapValues(nums[first], nums[i]);
                self(self, first + 1);
                study::swapValues(nums[first], nums[i]);
            }
        };
        visit(visit, 0);
        return result;
    }

    ds::Vector<ds::Vector<int>> permute(ds::Vector<int>& nums) {
        return permute2(nums);
    }
};
