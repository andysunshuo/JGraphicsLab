// 21. 合并两个有序链表
// https://leetcode.cn/problems/merge-two-sorted-lists/

#include "NodeTypes.h"

class Solution {
public:
    // 递归选出较小的头节点，剩余部分继续归并。
    ListNode* mergeTwoLists1(ListNode* list1, ListNode* list2) {
        if (!list1) return list2;
        if (!list2) return list1;
        if (list1->val <= list2->val) {
            list1->next = mergeTwoLists1(list1->next, list2);
            return list1;
        }
        list2->next = mergeTwoLists1(list1, list2->next);
        return list2;
    }

    // 虚拟头节点统一处理首次接链。O(1) 额外空间。
    ListNode* mergeTwoLists2(ListNode* list1, ListNode* list2) {
        ListNode dummy(0);
        auto* tail = &dummy;
        while (list1 && list2) {
            auto*& chosen = list1->val <= list2->val ? list1 : list2;
            tail->next = chosen;
            chosen = chosen->next;
            tail = tail->next;
        }
        tail->next = list1 ? list1 : list2;
        return dummy.next;
    }

    ListNode* mergeTwoLists(ListNode* list1, ListNode* list2) {
        return mergeTwoLists2(list1, list2);
    }
};
