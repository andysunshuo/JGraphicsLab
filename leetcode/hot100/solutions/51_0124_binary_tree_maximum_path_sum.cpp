// 124. 二叉树中的最大路径和
// https://leetcode.cn/problems/binary-tree-maximum-path-sum/

#include "../../../data_structures/HashMap.h"
#include "../../../data_structures/Stack.h"
#include "../StudyAlgorithms.h"
#include "NodeTypes.h"

namespace ds = jgl::ds;
namespace study = jgl::study;

class Solution {
public:
    // 显式后序。gain 保存从某节点向下走一边的最大贡献。
    int maxPathSum1(TreeNode* root) {
        ds::Stack<study::Pair<TreeNode*, bool>> pending;
        pending.push({root, false});
        ds::HashMap<TreeNode*, int> gain;
        gain.insert(nullptr, 0);
        int best = root->val;
        while (!pending.empty()) {
            auto [node, expanded] = pending.top();
            pending.pop();
            if (!expanded) {
                pending.emplace(node, true);
                if (node->right) pending.emplace(node->right, false);
                if (node->left) pending.emplace(node->left, false);
            } else {
                int left = gain.at(node->left), right = gain.at(node->right);
                best = study::maxValue(best, node->val + left + right);
                gain[node] = study::maxValue(0, node->val + study::maxValue(left, right));
            }
        }
        return best;
    }

    // 递归返回单臂贡献，经过当前节点的候选路径可以连接左右两臂。
    int maxPathSum2(TreeNode* root) {
        int best = root->val;
        const auto gain = [&](const auto& self, TreeNode* node) -> int {
            if (!node) return 0;
            int left = self(self, node->left), right = self(self, node->right);
            best = study::maxValue(best, node->val + left + right);
            return study::maxValue(0, node->val + study::maxValue(left, right));
        };
        gain(gain, root);
        return best;
    }

    int maxPathSum(TreeNode* root) {
        return maxPathSum2(root);
    }
};
