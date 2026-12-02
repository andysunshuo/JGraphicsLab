// 234. 回文链表
// https://leetcode.cn/problems/palindrome-linked-list/

#include <cstddef>

#include "../../../data_structures/Vector.h"
#include "NodeTypes.h"

namespace ds = jgl::ds;

class Solution {
public:
    // 复制节点值到数组，再从两端检查是否对称。
    bool isPalindrome1(ListNode* head) {
        ds::Vector<int> values;
        for (; head; head = head->next) values.push_back(head->val);
        for (std::size_t i = 0; i < values.size() / 2; ++i) {
            if (values[i] != values[values.size() - 1 - i]) return false;
        }
        return true;
    }

    // 找到中点并反转后半段。比较结束后恢复链表。
    bool isPalindrome2(ListNode* head) {
        if (!head || !head->next) return true;
        const auto reverse = [](ListNode* node) {
            ListNode* previous = nullptr;
            while (node) {
                auto* next = node->next;
                node->next = previous;
                previous = node;
                node = next;
            }
            return previous;
        };
        auto* middle = head;
        auto* fast = head;
        while (fast->next && fast->next->next) {
            middle = middle->next;
            fast = fast->next->next;
        }
        auto* tail = reverse(middle->next);
        auto* left = head;
        bool equal = true;
        for (auto* right = tail; right; right = right->next) {
            if (left->val != right->val) equal = false;
            left = left->next;
        }
        middle->next = reverse(tail);
        return equal;
    }

    bool isPalindrome(ListNode* head) {
        return isPalindrome2(head);
    }
};
