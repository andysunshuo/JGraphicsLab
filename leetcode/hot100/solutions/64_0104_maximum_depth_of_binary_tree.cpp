// 104. 二叉树的最大深度
// https://leetcode.cn/problems/maximum-depth-of-binary-tree/

#include "../../../data_structures/Queue.h"
#include "../StudyAlgorithms.h"
#include "NodeTypes.h"

namespace ds = jgl::ds;
namespace study = jgl::study;

class Solution {
public:
    // 按层广搜，处理完一整层就增加一层深度。
    int maxDepth1(TreeNode* root) {
        if (!root) return 0;
        ds::Queue<TreeNode*> pending;
        pending.enqueue(root);
        int depth = 0;
        while (!pending.empty()) {
            for (auto width = pending.size(); width > 0; --width) {
                auto* node = pending.front();
                pending.dequeue();
                if (node->left) pending.enqueue(node->left);
                if (node->right) pending.enqueue(node->right);
            }
            ++depth;
        }
        return depth;
    }

    // 子树高度为两个孩子的最大高度加一。
    int maxDepth2(TreeNode* root) {
        return root ? 1 + study::maxValue(maxDepth2(root->left), maxDepth2(root->right)) : 0;
    }

    int maxDepth(TreeNode* root) {
        return maxDepth2(root);
    }
};
