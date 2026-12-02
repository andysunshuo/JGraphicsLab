#pragma once

// 学习重点：优先队列是 BinaryHeap 的受限接口。
// 调用者只能访问最高优先级元素，不能随意修改中间节点，因此不会破坏堆不变量。
// Dijkstra 等算法用它快速取得当前距离最小的候选项。
#include <cstddef>
#include <functional>
#include <utility>

#include "BinaryHeap.h"

namespace jgl::ds
{
    template <typename T, typename Compare = std::less<T>>
    class PriorityQueue
    {
    public:
        using SizeType = std::size_t;

        PriorityQueue() = default;
        explicit PriorityQueue(const Compare& compare) : m_heap(compare) {}

        void push(const T& value) { m_heap.push(value); }
        void push(T&& value) { m_heap.push(std::move(value)); }
        void pop() { m_heap.pop(); }
        T& top() { return m_heap.top(); }
        const T& top() const { return m_heap.top(); }
        [[nodiscard]] bool empty() const noexcept { return m_heap.empty(); }
        [[nodiscard]] SizeType size() const noexcept { return m_heap.size(); }
        void clear() noexcept { m_heap.clear(); }

    private:
        BinaryHeap<T, Compare> m_heap;
    };
}
