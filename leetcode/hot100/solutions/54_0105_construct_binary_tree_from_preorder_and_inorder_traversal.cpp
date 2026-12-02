// 105. 从前序与中序遍历序列构造二叉树
// https://leetcode.cn/problems/construct-binary-tree-from-preorder-and-inorder-traversal/

#include <cstddef>

#include "../../../data_structures/HashMap.h"
#include "../../../data_structures/Stack.h"
#include "../../../data_structures/Vector.h"
#include "NodeTypes.h"

namespace ds = jgl::ds;

class Solution {
public:
    // 前序每次取根，用中序下标表切分左右区间。O(n) 时间。
    TreeNode* buildTree1(ds::Vector<int>& preorder, ds::Vector<int>& inorder) {
        ds::HashMap<int, int> index;
        for (int i = 0; i < static_cast<int>(inorder.size()); ++i) index[inorder[i]] = i;
        int next = 0;
        const auto build = [&](const auto& self, int first, int last) -> TreeNode* {
            if (first == last) return nullptr;
            int value = preorder[next++];
            int middle = index.at(value);
            auto* root = new TreeNode(value);
            root->left = self(self, first, middle);
            root->right = self(self, middle + 1, last);
            return root;
        };
        return build(build, 0, static_cast<int>(inorder.size()));
    }

    // 前序给出创建顺序，中序告诉我们何时离开当前节点的左子树。
    TreeNode* buildTree2(ds::Vector<int>& preorder, ds::Vector<int>& inorder) {
        if (preorder.empty()) return nullptr;
        auto* root = new TreeNode(preorder.front());
        ds::Stack<TreeNode*> pending;
        pending.push(root);
        std::size_t nextInorder = 0;
        for (std::size_t i = 1; i < preorder.size(); ++i) {
            auto* parent = pending.top();
            auto* child = new TreeNode(preorder[i]);
            if (parent->val != inorder[nextInorder]) {
                parent->left = child;
            } else {
                while (!pending.empty() && pending.top()->val == inorder[nextInorder]) {
                    parent = pending.top();
                    pending.pop();
                    ++nextInorder;
                }
                parent->right = child;
            }
            pending.push(child);
        }
        return root;
    }

    TreeNode* buildTree(ds::Vector<int>& preorder, ds::Vector<int>& inorder) {
        return buildTree2(preorder, inorder);
    }
};
