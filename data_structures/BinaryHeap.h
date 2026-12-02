#pragma once

// 学习重点：用数组表示完全二叉树。
// 下标关系：parent=(i-1)/2，left=2*i+1，right=2*i+2。
// 插入后只可能破坏叶子到根的路径，因此执行 siftUp；删除堆顶后执行 siftDown。
// top 为 O(1)，push/pop 为 O(log n)，自底向上的 heapify 为 O(n)。
// std::less 形成大顶堆，std::greater 形成小顶堆。
#include <cstddef>
#include <functional>
#include <stdexcept>
#include <utility>

#include "Vector.h"

namespace jgl::ds
{
    template <typename T, typename Compare = std::less<T>>
    class BinaryHeap
    {
    public:
        using SizeType = std::size_t;

        BinaryHeap() = default;
        explicit BinaryHeap(const Compare& compare) : m_compare(compare) {}

        template <typename Iterator>
        BinaryHeap(Iterator first, Iterator last, const Compare& compare = Compare{}) : m_compare(compare)
        {
            for (; first != last; ++first)
            {
                m_data.push_back(*first);
            }
            heapify();
        }

        void push(const T& value)
        {
            m_data.push_back(value);
            siftUp(m_data.size() - 1);
        }

        void push(T&& value)
        {
            m_data.push_back(std::move(value));
            siftUp(m_data.size() - 1);
        }

        void pop()
        {
            requireNotEmpty();
            if (m_data.size() == 1)
            {
                m_data.pop_back();
                return;
            }

            m_data[0] = std::move(m_data.back());
            m_data.pop_back();
            siftDown(0);
        }

        T& top()
        {
            requireNotEmpty();
            return m_data[0];
        }

        const T& top() const
        {
            requireNotEmpty();
            return m_data[0];
        }

        [[nodiscard]] bool empty() const noexcept { return m_data.empty(); }
        [[nodiscard]] SizeType size() const noexcept { return m_data.size(); }
        void clear() noexcept { m_data.clear(); }

    private:

        [[nodiscard]] bool lowerPriority(const T& first, const T& second) const
        {
            return m_compare(first, second);
        }

        // 叶子天然满足堆性质，只需从最后一个父节点向根执行 siftDown。
        void heapify()
        {
            if (m_data.size() < 2)
            {
                return;
            }

            for (SizeType index = m_data.size() / 2; index > 0; --index)
            {
                siftDown(index - 1);
            }
        }

        // 插入后只有新叶子到根的路径可能失序。
        void siftUp(SizeType index)
        {
            while (index > 0)
            {
                const SizeType parent = (index - 1) / 2;
                if (!lowerPriority(m_data[parent], m_data[index]))
                {
                    break;
                }
                std::swap(m_data[parent], m_data[index]);
                index = parent;
            }
        }

        // 每次与优先级更高的孩子交换，直到当前节点优先级最高。
        void siftDown(SizeType index)
        {
            while (true)
            {
                const SizeType left = index * 2 + 1;
                const SizeType right = left + 1;
                SizeType best = index;

                if (left < m_data.size() && lowerPriority(m_data[best], m_data[left]))
                {
                    best = left;
                }
                if (right < m_data.size() && lowerPriority(m_data[best], m_data[right]))
                {
                    best = right;
                }
                if (best == index)
                {
                    break;
                }
                std::swap(m_data[index], m_data[best]);
                index = best;
            }
        }

        void requireNotEmpty() const
        {
            if (empty())
            {
                throw std::out_of_range("jgl::ds::BinaryHeap is empty");
            }
        }

        Vector<T> m_data;
        Compare m_compare{};
    };
}
