// 108. 将有序数组转换为二叉搜索树
// https://leetcode.cn/problems/convert-sorted-array-to-binary-search-tree/

#include "../../../data_structures/Queue.h"
#include "../../../data_structures/Vector.h"
#include "NodeTypes.h"

namespace ds = jgl::ds;

class Solution {
public:
    // 队列保存待填入的孩子指针与对应数组区间。
    TreeNode* sortedArrayToBST1(ds::Vector<int>& nums) {
        struct Task { TreeNode** slot; int first; int last; };
        TreeNode* root = nullptr;
        ds::Queue<Task> pending;
        pending.enqueue({&root, 0, static_cast<int>(nums.size())});
        while (!pending.empty()) {
            auto [slot, first, last] = pending.front();
            pending.dequeue();
            if (first == last) continue;
            int middle = first + (last - first) / 2;
            *slot = new TreeNode(nums[middle]);
            pending.enqueue({&(*slot)->left, first, middle});
            pending.enqueue({&(*slot)->right, middle + 1, last});
        }
        return root;
    }

    // 递归取区间中点作为根，使两侧规模最多相差一个。
    TreeNode* sortedArrayToBST2(ds::Vector<int>& nums) {
        const auto build = [&](const auto& self, int first, int last) -> TreeNode* {
            if (first == last) return nullptr;
            int middle = first + (last - first) / 2;
            auto* root = new TreeNode(nums[middle]);
            root->left = self(self, first, middle);
            root->right = self(self, middle + 1, last);
            return root;
        };
        return build(build, 0, static_cast<int>(nums.size()));
    }

    TreeNode* sortedArrayToBST(ds::Vector<int>& nums) {
        return sortedArrayToBST2(nums);
    }
};
