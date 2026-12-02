// 236. 二叉树的最近公共祖先
// https://leetcode.cn/problems/lowest-common-ancestor-of-a-binary-tree/

#include "../../../data_structures/HashMap.h"
#include "../../../data_structures/HashSet.h"
#include "../../../data_structures/Stack.h"
#include "NodeTypes.h"

namespace ds = jgl::ds;

class Solution {
public:
    // 构建父指针表，再沿两个目标节点向上找共同祖先。
    TreeNode* lowestCommonAncestor1(TreeNode* root, TreeNode* p, TreeNode* q) {
        ds::HashMap<TreeNode*, TreeNode*> parent;
        parent.insert(root, nullptr);
        ds::Stack<TreeNode*> pending;
        pending.push(root);
        while (!parent.contains(p) || !parent.contains(q)) {
            auto* node = pending.top();
            pending.pop();
            if (node->left) {
                parent[node->left] = node;
                pending.push(node->left);
            }
            if (node->right) {
                parent[node->right] = node;
                pending.push(node->right);
            }
        }
        ds::HashSet<TreeNode*> ancestors;
        for (; p; p = parent.at(p)) ancestors.insert(p);
        while (!ancestors.contains(q)) q = parent.at(q);
        return q;
    }

    // 后序搜索。两侧都找到目标时，当前节点是最近公共祖先。
    TreeNode* lowestCommonAncestor2(TreeNode* root, TreeNode* p, TreeNode* q) {
        if (!root || root == p || root == q) return root;
        auto* left = lowestCommonAncestor2(root->left, p, q);
        auto* right = lowestCommonAncestor2(root->right, p, q);
        if (left && right) return root;
        return left ? left : right;
    }

    TreeNode* lowestCommonAncestor(TreeNode* root, TreeNode* p, TreeNode* q) {
        return lowestCommonAncestor2(root, p, q);
    }
};
