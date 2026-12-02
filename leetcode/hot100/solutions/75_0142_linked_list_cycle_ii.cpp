// 142. 环形链表 II
// https://leetcode.cn/problems/linked-list-cycle-ii/

#include "../../../data_structures/HashSet.h"
#include "NodeTypes.h"

namespace ds = jgl::ds;

class Solution {
public:
    // 第一个重复访问的地址就是环的入口。
    ListNode* detectCycle1(ListNode* head) {
        ds::HashSet<ListNode*> seen;
        for (; head; head = head->next)
            if (!seen.insert(head)) return head;
        return nullptr;
    }

    // 从相遇点和链表头同步出发，再次相遇于入口。O(1) 空间。
    ListNode* detectCycle2(ListNode* head) {
        auto* slow = head;
        auto* fast = head;
        while (fast && fast->next) {
            slow = slow->next;
            fast = fast->next->next;
            if (slow != fast) continue;
            while (head != slow) {
                head = head->next;
                slow = slow->next;
            }
            return head;
        }
        return nullptr;
    }

    ListNode* detectCycle(ListNode* head) {
        return detectCycle2(head);
    }
};
