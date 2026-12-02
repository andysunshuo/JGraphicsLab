// 94. 二叉树的中序遍历
// https://leetcode.cn/problems/binary-tree-inorder-traversal/

#include "../../../data_structures/Stack.h"
#include "../../../data_structures/Vector.h"
#include "NodeTypes.h"

namespace ds = jgl::ds;

class Solution {
public:
    // 递归按左、根、右访问。
    ds::Vector<int> inorderTraversal1(TreeNode* root) {
        ds::Vector<int> values;
        const auto visit = [&](const auto& self, TreeNode* node) -> void {
            if (!node) return;
            self(self, node->left);
            values.push_back(node->val);
            self(self, node->right);
        };
        visit(visit, root);
        return values;
    }

    // 显式栈记录尚未访问的祖先。每个节点分别压栈和出栈一次。
    ds::Vector<int> inorderTraversal2(TreeNode* root) {
        ds::Vector<int> values;
        ds::Stack<TreeNode*> pending;
        while (root || !pending.empty()) {
            while (root) {
                pending.push(root);
                root = root->left;
            }
            root = pending.top();
            pending.pop();
            values.push_back(root->val);
            root = root->right;
        }
        return values;
    }

    ds::Vector<int> inorderTraversal(TreeNode* root) {
        return inorderTraversal2(root);
    }
};
