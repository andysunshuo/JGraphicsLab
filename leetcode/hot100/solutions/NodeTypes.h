#pragma once

// 本地编辑和编译用。力扣运行时会提供这些节点类型。
struct ListNode {
    int val;
    ListNode* next;

    ListNode() : ListNode(0) {}
    explicit ListNode(int value, ListNode* link = nullptr) : val(value), next(link) {}
};

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;

    TreeNode() : TreeNode(0) {}
    explicit TreeNode(int value, TreeNode* leftChild = nullptr, TreeNode* rightChild = nullptr)
        : val(value), left(leftChild), right(rightChild) {}
};

class Node {
public:
    int val;
    Node* next = nullptr;
    Node* random = nullptr;

    explicit Node(int value) : val(value) {}
};
