// 101. 对称二叉树
// https://leetcode.cn/problems/symmetric-tree/

#include "../../../data_structures/Queue.h"
#include "../StudyAlgorithms.h"
#include "NodeTypes.h"

namespace ds = jgl::ds;
namespace study = jgl::study;

class Solution {
public:
    // 队列以成对节点维护镜像关系。
    bool isSymmetric1(TreeNode* root) {
        if (!root) return true;
        ds::Queue<study::Pair<TreeNode*, TreeNode*>> pending;
        pending.emplace(root->left, root->right);
        while (!pending.empty()) {
            auto [left, right] = pending.front();
            pending.dequeue();
            if (!left && !right) continue;
            if (!left || !right || left->val != right->val) return false;
            pending.emplace(left->left, right->right);
            pending.emplace(left->right, right->left);
        }
        return true;
    }

    // 镜像比较时，一边的左孩子对应另一边的右孩子。
    bool isSymmetric2(TreeNode* root) {
        const auto mirror = [](const auto& self, TreeNode* a, TreeNode* b) -> bool {
            if (!a || !b) return a == b;
            return a->val == b->val && self(self, a->left, b->right) && self(self, a->right, b->left);
        };
        return !root || mirror(mirror, root->left, root->right);
    }

    bool isSymmetric(TreeNode* root) {
        return isSymmetric2(root);
    }
};
