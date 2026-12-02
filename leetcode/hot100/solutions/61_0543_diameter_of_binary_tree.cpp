// 543. 二叉树的直径
// https://leetcode.cn/problems/diameter-of-binary-tree/

#include "../../../data_structures/HashMap.h"
#include "../../../data_structures/Stack.h"
#include "../StudyAlgorithms.h"
#include "NodeTypes.h"

namespace ds = jgl::ds;
namespace study = jgl::study;

class Solution {
public:
    // 显式后序，让两个子树高度在父节点被处理前都已可用。
    int diameterOfBinaryTree1(TreeNode* root) {
        if (!root) return 0;
        ds::Stack<study::Pair<TreeNode*, bool>> pending;
        pending.push({root, false});
        ds::HashMap<TreeNode*, int> heights;
        heights.insert(nullptr, 0);
        int best = 0;
        while (!pending.empty()) {
            auto [node, expanded] = pending.top();
            pending.pop();
            if (!expanded) {
                pending.emplace(node, true);
                if (node->left) pending.emplace(node->left, false);
                if (node->right) pending.emplace(node->right, false);
            } else {
                int left = heights.at(node->left), right = heights.at(node->right);
                best = study::maxValue(best, left + right);
                heights[node] = 1 + study::maxValue(left, right);
            }
        }
        return best;
    }

    // 递归返回子树高度，以左右高度之和更新最长路径的边数。
    int diameterOfBinaryTree2(TreeNode* root) {
        int best = 0;
        const auto height = [&](const auto& self, TreeNode* node) -> int {
            if (!node) return 0;
            int left = self(self, node->left), right = self(self, node->right);
            best = study::maxValue(best, left + right);
            return 1 + study::maxValue(left, right);
        };
        height(height, root);
        return best;
    }

    int diameterOfBinaryTree(TreeNode* root) {
        return diameterOfBinaryTree2(root);
    }
};
