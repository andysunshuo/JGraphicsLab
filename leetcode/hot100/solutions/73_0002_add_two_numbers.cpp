// 2. 两数相加
// https://leetcode.cn/problems/add-two-numbers/

#include "NodeTypes.h"

class Solution {
public:
    // 递归传递进位。最大递归深度为较长链表长度加一。
    ListNode* addTwoNumbers1(ListNode* l1, ListNode* l2) {
        const auto add = [](const auto& self, ListNode* left, ListNode* right, int carry) -> ListNode* {
            if (!left && !right && !carry) return nullptr;
            int sum = carry + (left ? left->val : 0) + (right ? right->val : 0);
            auto* next = self(self, left ? left->next : nullptr, right ? right->next : nullptr, sum / 10);
            return new ListNode(sum % 10, next);
        };
        return add(add, l1, l2, 0);
    }

    // 迭代处理每一位。即使两条链表都结束，也要处理最后的进位。
    ListNode* addTwoNumbers2(ListNode* l1, ListNode* l2) {
        ListNode dummy(0);
        auto* tail = &dummy;
        int carry = 0;
        while (l1 || l2 || carry) {
            int sum = carry;
            if (l1) {
                sum += l1->val;
                l1 = l1->next;
            }
            if (l2) {
                sum += l2->val;
                l2 = l2->next;
            }
            tail->next = new ListNode(sum % 10);
            tail = tail->next;
            carry = sum / 10;
        }
        return dummy.next;
    }

    ListNode* addTwoNumbers(ListNode* l1, ListNode* l2) {
        return addTwoNumbers2(l1, l2);
    }
};
