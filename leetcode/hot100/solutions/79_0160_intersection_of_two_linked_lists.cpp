// 160. 相交链表
// https://leetcode.cn/problems/intersection-of-two-linked-lists/

#include "../../../data_structures/HashSet.h"
#include "NodeTypes.h"

namespace ds = jgl::ds;

class Solution {
public:
    // 以节点地址为键。O(m+n) 时间、O(m) 空间。
    ListNode* getIntersectionNode1(ListNode* headA, ListNode* headB) {
        ds::HashSet<ListNode*> seen;
        for (; headA; headA = headA->next) seen.insert(headA);
        for (; headB; headB = headB->next)
            if (seen.contains(headB)) return headB;
        return nullptr;
    }

    // 两个指针分别走 A+B、B+A，自动抵消长度差。
    ListNode* getIntersectionNode2(ListNode* headA, ListNode* headB) {
        auto* first = headA;
        auto* second = headB;
        while (first != second) {
            first = first ? first->next : headB;
            second = second ? second->next : headA;
        }
        return first;
    }

    ListNode* getIntersectionNode(ListNode* headA, ListNode* headB) {
        return getIntersectionNode2(headA, headB);
    }
};
