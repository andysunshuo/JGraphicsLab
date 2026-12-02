// 148. 排序链表
// https://leetcode.cn/problems/sort-list/

#include <cstddef>

#include "../../../data_structures/Vector.h"
#include "../StudyAlgorithms.h"
#include "NodeTypes.h"

namespace ds = jgl::ds;
namespace study = jgl::study;

class Solution {
public:
    // 将节点指针收集到数组中排序，再重建链接。额外 O(n) 空间。
    ListNode* sortList1(ListNode* head) {
        ds::Vector<ListNode*> nodes;
        for (auto* node = head; node; node = node->next) nodes.push_back(node);
        if (nodes.empty()) return nullptr;
        study::mergeSort(nodes.begin(), nodes.end(), [](auto* a, auto* b) { return a->val < b->val; });
        for (std::size_t i = 1; i < nodes.size(); ++i) nodes[i - 1]->next = nodes[i];
        nodes.back()->next = nullptr;
        return nodes.front();
    }

    // 自底向上归并，每一轮合并相邻的等长有序段。O(1) 额外空间。
    ListNode* sortList2(ListNode* head) {
        const auto cut = [](ListNode* first, int length) -> ListNode* {
            if (!first) return nullptr;
            for (int i = 1; i < length && first->next; ++i) first = first->next;
            auto* rest = first->next;
            first->next = nullptr;
            return rest;
        };
        int count = 0;
        for (auto* node = head; node; node = node->next) ++count;
        ListNode dummy(0, head);
        for (int width = 1; width < count; width *= 2) {
            auto* tail = &dummy;
            auto* first = dummy.next;
            while (first) {
                auto* second = cut(first, width);
                auto* rest = cut(second, width);
                while (first && second) {
                    auto*& chosen = first->val <= second->val ? first : second;
                    tail->next = chosen;
                    tail = chosen;
                    chosen = chosen->next;
                }
                tail->next = first ? first : second;
                while (tail->next) tail = tail->next;
                first = rest;
            }
        }
        return dummy.next;
    }

    ListNode* sortList(ListNode* head) {
        return sortList2(head);
    }
};
