// 24. 两两交换链表中的节点
// https://leetcode.cn/problems/swap-nodes-in-pairs/

#include "NodeTypes.h"

class Solution {
public:
    // 递归交换后续的每一对，再交换当前两项。
    ListNode* swapPairs1(ListNode* head) {
        if (!head || !head->next) return head;
        auto* second = head->next;
        head->next = swapPairs1(second->next);
        second->next = head;
        return second;
    }

    // 每轮改写三条 next 链接，让前驱走到交换后的组尾。
    ListNode* swapPairs2(ListNode* head) {
        ListNode dummy(0, head);
        auto* previous = &dummy;
        while (previous->next && previous->next->next) {
            auto* first = previous->next;
            auto* second = first->next;
            first->next = second->next;
            second->next = first;
            previous->next = second;
            previous = first;
        }
        return dummy.next;
    }

    ListNode* swapPairs(ListNode* head) {
        return swapPairs2(head);
    }
};
