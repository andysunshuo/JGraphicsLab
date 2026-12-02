// 226. 翻转二叉树
// https://leetcode.cn/problems/invert-binary-tree/

#include "../../../data_structures/Queue.h"
#include "../StudyAlgorithms.h"
#include "NodeTypes.h"

namespace ds = jgl::ds;
namespace study = jgl::study;

class Solution {
public:
    // 层序遍历时原地交换左右孩子。
    TreeNode* invertTree1(TreeNode* root) {
        if (!root) return nullptr;
        ds::Queue<TreeNode*> pending;
        pending.enqueue(root);
        while (!pending.empty()) {
            auto* node = pending.front();
            pending.dequeue();
            study::swapValues(node->left, node->right);
            if (node->left) pending.enqueue(node->left);
            if (node->right) pending.enqueue(node->right);
        }
        return root;
    }

    // 递归翻转各子树，再交换当前结点的孩子指针。
    TreeNode* invertTree2(TreeNode* root) {
        if (!root) return nullptr;
        auto* left = invertTree2(root->left);
        root->left = invertTree2(root->right);
        root->right = left;
        return root;
    }

    TreeNode* invertTree(TreeNode* root) {
        return invertTree2(root);
    }
};
