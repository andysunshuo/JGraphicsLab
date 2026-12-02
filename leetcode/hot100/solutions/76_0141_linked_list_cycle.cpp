// 141. 环形链表
// https://leetcode.cn/problems/linked-list-cycle/

#include "../../../data_structures/HashSet.h"
#include "NodeTypes.h"

namespace ds = jgl::ds;

class Solution {
public:
    // 哈希记录访问过的节点地址。
    bool hasCycle1(ListNode* head) {
        ds::HashSet<ListNode*> seen;
        for (; head; head = head->next)
            if (!seen.insert(head)) return true;
        return false;
    }

    // Floyd 快慢指针。存在环时，快指针必然能追上慢指针。
    bool hasCycle2(ListNode* head) {
        auto* slow = head;
        auto* fast = head;
        while (fast && fast->next) {
            slow = slow->next;
            fast = fast->next->next;
            if (slow == fast) return true;
        }
        return false;
    }

    bool hasCycle(ListNode* head) {
        return hasCycle2(head);
    }
};
