// 25. K 个一组翻转链表
// https://leetcode.cn/problems/reverse-nodes-in-k-group/

#include "NodeTypes.h"

class Solution {
public:
    // 递归先处理后续组，以其新头作为当前组反转时的后继。
    ListNode* reverseKGroup1(ListNode* head, int k) {
        auto* nextGroup = head;
        for (int i = 0; i < k; ++i) {
            if (!nextGroup) return head;
            nextGroup = nextGroup->next;
        }
        auto* previous = reverseKGroup1(nextGroup, k);
        while (head != nextGroup) {
            auto* next = head->next;
            head->next = previous;
            previous = head;
            head = next;
        }
        return previous;
    }

    // 逐组迭代。先确认凑齐 k 个节点，再执行反转。
    ListNode* reverseKGroup2(ListNode* head, int k) {
        ListNode dummy(0, head);
        auto* before = &dummy;
        while (true) {
            auto* last = before;
            for (int i = 0; i < k && last; ++i) last = last->next;
            if (!last) return dummy.next;
            auto* after = last->next;
            auto* first = before->next;
            auto* current = first;
            auto* previous = after;
            while (current != after) {
                auto* next = current->next;
                current->next = previous;
                previous = current;
                current = next;
            }
            before->next = last;
            before = first;
        }
    }

    ListNode* reverseKGroup(ListNode* head, int k) {
        return reverseKGroup2(head, k);
    }
};
