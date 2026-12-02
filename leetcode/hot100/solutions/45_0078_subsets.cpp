// 78. 子集
// https://leetcode.cn/problems/subsets/

#include <cstddef>
#include <utility>

#include "../../../data_structures/Vector.h"

namespace ds = jgl::ds;

class Solution {
public:
    // 迭代扩展。每加入一个值，把已有集合复制一份并附加新值。
    ds::Vector<ds::Vector<int>> subsets1(ds::Vector<int>& nums) {
        ds::Vector<ds::Vector<int>> result(1);
        for (int value : nums) {
            auto count = result.size();
            for (std::size_t i = 0; i < count; ++i) {
                auto next = result[i];
                next.push_back(value);
                result.push_back(std::move(next));
            }
        }
        return result;
    }

    // 递归分别处理选当前项和跳过当前项。
    ds::Vector<ds::Vector<int>> subsets2(ds::Vector<int>& nums) {
        ds::Vector<ds::Vector<int>> result;
        ds::Vector<int> path;
        const auto visit = [&](const auto& self, std::size_t i) -> void {
            if (i == nums.size()) {
                result.push_back(path);
                return;
            }
            self(self, i + 1);
            path.push_back(nums[i]);
            self(self, i + 1);
            path.pop_back();
        };
        visit(visit, 0);
        return result;
    }

    ds::Vector<ds::Vector<int>> subsets(ds::Vector<int>& nums) {
        return subsets2(nums);
    }
};
