// 437. 路径总和 III
// https://leetcode.cn/problems/path-sum-iii/

#include "../../../data_structures/HashMap.h"
#include "NodeTypes.h"

namespace ds = jgl::ds;

class Solution {
public:
    // 为每个节点枚举以它为起点的下降路径。最坏 O(n²)。
    int pathSum1(TreeNode* root, int targetSum) {
        if (!root) return 0;
        const auto startsHere = [](const auto& self, TreeNode* node, long long remaining) -> int {
            if (!node) return 0;
            remaining -= node->val;
            return (remaining == 0) + self(self, node->left, remaining) + self(self, node->right, remaining);
        };
        return startsHere(startsHere, root, targetSum) +
               pathSum1(root->left, targetSum) + pathSum1(root->right, targetSum);
    }

    // 路径前缀和。回溯时从计数表撤销当前前缀，避免串到兄弟分支。
    int pathSum2(TreeNode* root, int targetSum) {
        ds::HashMap<long long, int> counts;
        counts.insert(0, 1);
        const auto visit = [&](const auto& self, TreeNode* node, long long prefix) -> int {
            if (!node) return 0;
            prefix += node->val;
            const int* match = counts.find(prefix - targetSum);
            int paths = match ? *match : 0;
            ++counts[prefix];
            paths += self(self, node->left, prefix);
            paths += self(self, node->right, prefix);
            if (--counts[prefix] == 0) counts.erase(prefix);
            return paths;
        };
        return visit(visit, root, 0);
    }

    int pathSum(TreeNode* root, int targetSum) {
        return pathSum2(root, targetSum);
    }
};
