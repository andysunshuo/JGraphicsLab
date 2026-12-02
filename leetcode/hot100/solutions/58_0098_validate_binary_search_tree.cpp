// 98. 验证二叉搜索树
// https://leetcode.cn/problems/validate-binary-search-tree/

#include <limits>

#include "../../../data_structures/Stack.h"
#include "NodeTypes.h"

namespace ds = jgl::ds;

class Solution {
public:
    // 每个祖先给后代值施加开区间约束。
    bool isValidBST1(TreeNode* root) {
        const auto valid = [](const auto& self, TreeNode* node, long long low, long long high) -> bool {
            if (!node) return true;
            return low < node->val && node->val < high &&
                   self(self, node->left, low, node->val) &&
                   self(self, node->right, node->val, high);
        };
        return valid(valid, root, std::numeric_limits<long long>::lowest(),
                                std::numeric_limits<long long>::max());
    }

    // 合法 BST 的中序遍历必须严格递增。
    bool isValidBST2(TreeNode* root) {
        ds::Stack<TreeNode*> pending;
        TreeNode* previous = nullptr;
        while (root || !pending.empty()) {
            while (root) {
                pending.push(root);
                root = root->left;
            }
            root = pending.top();
            pending.pop();
            if (previous && root->val <= previous->val) return false;
            previous = root;
            root = root->right;
        }
        return true;
    }

    bool isValidBST(TreeNode* root) {
        return isValidBST2(root);
    }
};
