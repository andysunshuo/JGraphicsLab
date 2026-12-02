// 230. 二叉搜索树中第 K 小的元素
// https://leetcode.cn/problems/kth-smallest-element-in-a-bst/

#include "../../../data_structures/Stack.h"
#include "../../../data_structures/Vector.h"
#include "NodeTypes.h"

namespace ds = jgl::ds;

class Solution {
public:
    // 递归构造完整中序序列，然后按下标读取。
    int kthSmallest1(TreeNode* root, int k) {
        ds::Vector<int> values;
        const auto visit = [&](const auto& self, TreeNode* node) -> void {
            if (!node) return;
            self(self, node->left);
            values.push_back(node->val);
            self(self, node->right);
        };
        visit(visit, root);
        return values[k - 1];
    }

    // 用显式栈做中序遍历，访问第 k 个节点后立即返回。
    int kthSmallest2(TreeNode* root, int k) {
        ds::Stack<TreeNode*> pending;
        while (root || !pending.empty()) {
            while (root) {
                pending.push(root);
                root = root->left;
            }
            root = pending.top();
            pending.pop();
            if (--k == 0) return root->val;
            root = root->right;
        }
        return 0;
    }

    int kthSmallest(TreeNode* root, int k) {
        return kthSmallest2(root, k);
    }
};
