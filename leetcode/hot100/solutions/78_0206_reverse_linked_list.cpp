// 206. 反转链表
// https://leetcode.cn/problems/reverse-linked-list/

#include "NodeTypes.h"

class Solution {
public:
    // 递归先反转尾部，再把原头接到反转后的尾部。
    ListNode* reverseList1(ListNode* head) {
        if (!head || !head->next) return head;
        auto* newHead = reverseList1(head->next);
        head->next->next = head;
        head->next = nullptr;
        return newHead;
    }

    // 迭代逐条改写 next，改写前先保存后续节点。O(1) 空间。
    ListNode* reverseList2(ListNode* head) {
        ListNode* previous = nullptr;
        while (head) {
            auto* next = head->next;
            head->next = previous;
            previous = head;
            head = next;
        }
        return previous;
    }

    ListNode* reverseList(ListNode* head) {
        return reverseList2(head);
    }
};
