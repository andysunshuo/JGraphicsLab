#pragma once

#include <utility>

#include "Deque.h"

namespace jgl::ds
{
    // 复用环形存储。只允许从尾部入队，从头部出队。
    template <typename T>
    class Queue
    {
    public:
        using SizeType = typename Deque<T>::SizeType;

        void enqueue(const T& value) { m_values.push_back(value); }
        void enqueue(T&& value) { m_values.push_back(std::move(value)); }

        template <typename... Args>
        T& emplace(Args&&... args)
        {
            return m_values.emplaceBack(std::forward<Args>(args)...);
        }

        void dequeue() { m_values.pop_front(); }
        T& front() { return m_values.front(); }
        const T& front() const { return m_values.front(); }
        T& back() { return m_values.back(); }
        const T& back() const { return m_values.back(); }

        [[nodiscard]] bool empty() const noexcept { return m_values.empty(); }
        [[nodiscard]] SizeType size() const noexcept { return m_values.size(); }
        [[nodiscard]] SizeType capacity() const noexcept { return m_values.capacity(); }
        void clear() noexcept { m_values.clear(); }
        void reserve(SizeType count) { m_values.reserve(count); }

    private:
        Deque<T> m_values;
    };
}
