// 23. 合并 K 个升序链表
// https://leetcode.cn/problems/merge-k-sorted-lists/

#include <cstddef>

#include "../../../data_structures/PriorityQueue.h"
#include "../../../data_structures/Vector.h"
#include "NodeTypes.h"

namespace ds = jgl::ds;

class Solution {
public:
    // 最小堆保存每条链表当前未合并的第一个节点。O(N log k)。
    ListNode* mergeKLists1(ds::Vector<ListNode*>& lists) {
        auto greater = [](ListNode* a, ListNode* b) { return a->val > b->val; };
        ds::PriorityQueue<ListNode*, decltype(greater)> pending(greater);
        for (auto* head : lists)
            if (head) pending.push(head);
        ListNode dummy(0);
        auto* tail = &dummy;
        while (!pending.empty()) {
            auto* node = pending.top();
            pending.pop();
            if (node->next) pending.push(node->next);
            tail->next = node;
            tail = node;
        }
        return dummy.next;
    }

    // 两两合并，按组宽翻倍推进。会更新输入数组中的头指针。
    ListNode* mergeKLists2(ds::Vector<ListNode*>& lists) {
        const auto merge = [](ListNode* a, ListNode* b) {
            ListNode dummy(0);
            auto* tail = &dummy;
            while (a && b) {
                auto*& chosen = a->val <= b->val ? a : b;
                tail->next = chosen;
                tail = chosen;
                chosen = chosen->next;
            }
            tail->next = a ? a : b;
            return dummy.next;
        };
        for (std::size_t width = 1; width < lists.size(); width *= 2)
            for (std::size_t i = 0; i + width < lists.size(); i += 2 * width)
                lists[i] = merge(lists[i], lists[i + width]);
        return lists.empty() ? nullptr : lists.front();
    }

    ListNode* mergeKLists(ds::Vector<ListNode*>& lists) {
        return mergeKLists2(lists);
    }
};
