// 114. 二叉树展开为链表
// https://leetcode.cn/problems/flatten-binary-tree-to-linked-list/

#include "NodeTypes.h"

class Solution {
public:
    // 逆前序遍历，手里记录当前已完成链的头节点。
    void flatten1(TreeNode* root) {
        TreeNode* next = nullptr;
        const auto visit = [&](const auto& self, TreeNode* node) -> void {
            if (!node) return;
            self(self, node->right);
            self(self, node->left);
            node->right = next;
            node->left = nullptr;
            next = node;
        };
        visit(visit, root);
    }

    // 把左子树移到右侧，原右子树接到左子树最右节点。O(1) 空间。
    void flatten2(TreeNode* root) {
        for (auto* node = root; node; node = node->right) {
            if (!node->left) continue;
            auto* tail = node->left;
            while (tail->right) tail = tail->right;
            tail->right = node->right;
            node->right = node->left;
            node->left = nullptr;
        }
    }

    void flatten(TreeNode* root) {
        flatten2(root);
    }
};
