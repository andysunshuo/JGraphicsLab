// 138. 随机链表的复制
// https://leetcode.cn/problems/copy-list-with-random-pointer/

#include "../../../data_structures/HashMap.h"
#include "NodeTypes.h"

namespace ds = jgl::ds;

class Solution {
public:
    // 先建立原节点到新节点的映射，再填充两类链接。
    Node* copyRandomList1(Node* head) {
        ds::HashMap<Node*, Node*> copies;
        copies.insert(nullptr, nullptr);
        for (auto* node = head; node; node = node->next) copies[node] = new Node(node->val);
        for (auto* node = head; node; node = node->next) {
            copies[node]->next = copies[node->next];
            copies[node]->random = copies[node->random];
        }
        return copies[head];
    }

    // 克隆节点临时插到原节点之后，依据这个位置关系复制 random，再拆链。
    Node* copyRandomList2(Node* head) {
        if (!head) return nullptr;
        for (auto* node = head; node;) {
            auto* copy = new Node(node->val);
            copy->next = node->next;
            node->next = copy;
            node = copy->next;
        }
        for (auto* node = head; node; node = node->next->next) {
            node->next->random = node->random ? node->random->next : nullptr;
        }
        auto* clonedHead = head->next;
        for (auto* node = head; node;) {
            auto* copy = node->next;
            node->next = copy->next;
            node = node->next;
            copy->next = node ? node->next : nullptr;
        }
        return clonedHead;
    }

    Node* copyRandomList(Node* head) {
        return copyRandomList2(head);
    }
};
