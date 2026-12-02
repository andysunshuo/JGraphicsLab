// 19. 删除链表的倒数第 N 个结点
// https://leetcode.cn/problems/remove-nth-node-from-end-of-list/

#include "NodeTypes.h"

class Solution {
public:
    // 先统计长度，再定位到待删除节点的前驱。
    ListNode* removeNthFromEnd1(ListNode* head, int n) {
        int length = 0;
        for (auto* node = head; node; node = node->next) ++length;
        ListNode dummy(0, head);
        auto* previous = &dummy;
        for (int i = 0; i < length - n; ++i) previous = previous->next;
        auto* removed = previous->next;
        previous->next = removed->next;
        delete removed;
        return dummy.next;
    }

    // 让快指针先走 n 步。快指针到尾时，慢指针正好停在前驱。
    ListNode* removeNthFromEnd2(ListNode* head, int n) {
        ListNode dummy(0, head);
        auto* fast = &dummy;
        auto* previous = &dummy;
        for (int i = 0; i < n; ++i) fast = fast->next;
        while (fast->next) {
            fast = fast->next;
            previous = previous->next;
        }
        auto* removed = previous->next;
        previous->next = removed->next;
        delete removed;
        return dummy.next;
    }

    ListNode* removeNthFromEnd(ListNode* head, int n) {
        return removeNthFromEnd2(head, n);
    }
};
