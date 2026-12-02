// 102. 二叉树的层序遍历
// https://leetcode.cn/problems/binary-tree-level-order-traversal/

#include <cstddef>

#include "../../../data_structures/Queue.h"
#include "../../../data_structures/Vector.h"
#include "NodeTypes.h"

namespace ds = jgl::ds;

class Solution {
public:
    // DFS 带上深度。先左后右，因而同层结果按从左到右出现。
    ds::Vector<ds::Vector<int>> levelOrder1(TreeNode* root) {
        ds::Vector<ds::Vector<int>> levels;
        const auto visit = [&](const auto& self, TreeNode* node, std::size_t depth) -> void {
            if (!node) return;
            if (depth == levels.size()) levels.emplace_back();
            levels[depth].push_back(node->val);
            self(self, node->left, depth + 1);
            self(self, node->right, depth + 1);
        };
        visit(visit, root, 0);
        return levels;
    }

    // BFS 每轮用队列初始长度作为当层节点数。
    ds::Vector<ds::Vector<int>> levelOrder2(TreeNode* root) {
        if (!root) return {};
        ds::Vector<ds::Vector<int>> levels;
        ds::Queue<TreeNode*> pending;
        pending.enqueue(root);
        while (!pending.empty()) {
            levels.emplace_back();
            for (auto width = pending.size(); width > 0; --width) {
                auto* node = pending.front();
                pending.dequeue();
                levels.back().push_back(node->val);
                if (node->left) pending.enqueue(node->left);
                if (node->right) pending.enqueue(node->right);
            }
        }
        return levels;
    }

    ds::Vector<ds::Vector<int>> levelOrder(TreeNode* root) {
        return levelOrder2(root);
    }
};
