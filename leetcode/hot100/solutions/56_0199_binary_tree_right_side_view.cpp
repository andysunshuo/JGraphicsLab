// 199. 二叉树的右视图
// https://leetcode.cn/problems/binary-tree-right-side-view/

#include <cstddef>

#include "../../../data_structures/Queue.h"
#include "../../../data_structures/Vector.h"
#include "NodeTypes.h"

namespace ds = jgl::ds;

class Solution {
public:
    // 层序遍历的每层最后一个节点就是右视图。
    ds::Vector<int> rightSideView1(TreeNode* root) {
        ds::Vector<int> view;
        if (!root) return view;
        ds::Queue<TreeNode*> pending;
        pending.enqueue(root);
        while (!pending.empty()) {
            for (auto width = pending.size(); width > 0; --width) {
                auto* node = pending.front();
                pending.dequeue();
                if (width == 1) view.push_back(node->val);
                if (node->left) pending.enqueue(node->left);
                if (node->right) pending.enqueue(node->right);
            }
        }
        return view;
    }

    // 优先访问右孩子，每层第一次遇到的节点可见。
    ds::Vector<int> rightSideView2(TreeNode* root) {
        ds::Vector<int> view;
        const auto visit = [&](const auto& self, TreeNode* node, std::size_t depth) -> void {
            if (!node) return;
            if (depth == view.size()) view.push_back(node->val);
            self(self, node->right, depth + 1);
            self(self, node->left, depth + 1);
        };
        visit(visit, root, 0);
        return view;
    }

    ds::Vector<int> rightSideView(TreeNode* root) {
        return rightSideView2(root);
    }
};
