#pragma once

// 学习重点：LIFO（后进先出）适配器。
// 栈顶对应 Vector 的末尾，因此 push、pop、top 都不需要搬移已有元素。
// 常见用途包括 DFS、表达式解析、撤销操作以及显式模拟递归调用栈。
#include <cstddef>
#include <stdexcept>
#include <utility>

#include "Vector.h"

namespace jgl::ds
{
    template <typename T>
    class Stack
    {
    public:
        using SizeType = std::size_t;

        void push(const T& value) { m_data.push_back(value); }
        void push(T&& value) { m_data.push_back(std::move(value)); }

        template <typename... Args>
        T& emplace(Args&&... args)
        {
            return m_data.emplace_back(std::forward<Args>(args)...);
        }

        void pop()
        {
            requireNotEmpty();
            m_data.pop_back();
        }

        T& top()
        {
            requireNotEmpty();
            return m_data.back();
        }

        const T& top() const
        {
            requireNotEmpty();
            return m_data.back();
        }

        [[nodiscard]] bool empty() const noexcept { return m_data.empty(); }
        [[nodiscard]] SizeType size() const noexcept { return m_data.size(); }
        void clear() noexcept { m_data.clear(); }

    private:
        void requireNotEmpty() const
        {
            if (empty())
            {
                throw std::out_of_range("jgl::ds::Stack is empty");
            }
        }

        Vector<T> m_data;
    };
}
