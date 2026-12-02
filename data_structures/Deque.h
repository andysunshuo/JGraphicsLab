#pragma once

// 学习重点：支持两端操作的循环双端队列。
// 逻辑顺序和物理存储位置相互独立，m_head 指向逻辑首元素。
// 头部插入让 m_head 向前环绕，尾部插入使用 physicalIndex(size)。
// 两端插入和删除均为均摊 O(1)。
#include <cstddef>
#include <optional>
#include <stdexcept>
#include <utility>
#include <limits>

#include "Vector.h"

namespace jgl::ds
{
    template <typename T>
    class Deque
    {
    public:
        using SizeType = std::size_t;

        Deque() = default;
        Deque(const Deque&) = default;
        Deque& operator=(const Deque&) = default;

        Deque(Deque&& other) noexcept
            : m_slots(std::move(other.m_slots)), m_size(other.m_size), m_head(other.m_head)
        {
            other.m_size = 0;
            other.m_head = 0;
        }

        Deque& operator=(Deque&& other) noexcept
        {
            if (this != &other)
            {
                m_slots = std::move(other.m_slots);
                m_size = other.m_size;
                m_head = other.m_head;
                other.m_size = 0;
                other.m_head = 0;
            }
            return *this;
        }

        void push_back(const T& value) { emplaceBack(value); }
        void push_back(T&& value) { emplaceBack(std::move(value)); }
        void push_front(const T& value) { emplaceFront(value); }
        void push_front(T&& value) { emplaceFront(std::move(value)); }

        template <typename... Args>
        T& emplaceBack(Args&&... args)
        {
            if (m_size == capacity())
            {
                return growAndEmplace(false, std::forward<Args>(args)...);
            }
            const SizeType index = physicalIndex(m_size);
            m_slots[index].emplace(std::forward<Args>(args)...);
            ++m_size;
            return *m_slots[index];
        }

        template <typename... Args>
        T& emplaceFront(Args&&... args)
        {
            if (m_size == capacity())
            {
                return growAndEmplace(true, std::forward<Args>(args)...);
            }
            const SizeType index = m_head == 0 ? capacity() - 1 : m_head - 1;
            m_slots[index].emplace(std::forward<Args>(args)...);
            m_head = index;
            ++m_size;
            return *m_slots[index];
        }

        void pop_front()
        {
            requireNotEmpty();
            m_slots[m_head].reset();
            m_head = (m_head + 1) % capacity();
            --m_size;
            normalizeEmpty();
        }

        void pop_back()
        {
            requireNotEmpty();
            m_slots[physicalIndex(m_size - 1)].reset();
            --m_size;
            normalizeEmpty();
        }

        T& front() { requireNotEmpty(); return *m_slots[m_head]; }
        const T& front() const { requireNotEmpty(); return *m_slots[m_head]; }
        T& back() { requireNotEmpty(); return *m_slots[physicalIndex(m_size - 1)]; }
        const T& back() const { requireNotEmpty(); return *m_slots[physicalIndex(m_size - 1)]; }

        T& at(SizeType index)
        {
            checkIndex(index);
            return *m_slots[physicalIndex(index)];
        }

        const T& at(SizeType index) const
        {
            checkIndex(index);
            return *m_slots[physicalIndex(index)];
        }

        T& operator[](SizeType index) { return *m_slots[physicalIndex(index)]; }
        const T& operator[](SizeType index) const { return *m_slots[physicalIndex(index)]; }
        [[nodiscard]] bool empty() const noexcept { return m_size == 0; }
        [[nodiscard]] SizeType size() const noexcept { return m_size; }
        [[nodiscard]] SizeType capacity() const noexcept { return m_slots.size(); }

        void clear() noexcept
        {
            for (SizeType i = 0; i < m_size; ++i)
            {
                m_slots[physicalIndex(i)].reset();
            }
            m_size = 0;
            m_head = 0;
        }

        // 把环形区间线性化后，新 head 统一归零。
        void reserve(SizeType newCapacity)
        {
            if (newCapacity <= capacity())
            {
                return;
            }

            auto newSlots = makeSlots(newCapacity);
            moveElementsTo(newSlots, 0);
            m_slots = std::move(newSlots);
            m_head = 0;
        }

    private:
        [[nodiscard]] SizeType physicalIndex(SizeType logicalOffset) const
        {
            const SizeType untilWrap = capacity() - m_head;
            return logicalOffset < untilWrap ? m_head + logicalOffset : logicalOffset - untilWrap;
        }

        static Vector<std::optional<T>> makeSlots(SizeType count)
        {
            Vector<std::optional<T>> slots;
            slots.reserve(count);
            for (SizeType i = 0; i < count; ++i)
            {
                slots.emplace_back();
            }
            return slots;
        }

        void moveElementsTo(Vector<std::optional<T>>& slots, SizeType offset)
        {
            for (SizeType i = 0; i < m_size; ++i)
            {
                slots[offset + i].emplace(std::move_if_noexcept(*m_slots[physicalIndex(i)]));
            }
        }

        template <typename... Args>
        T& growAndEmplace(bool atFront, Args&&... args)
        {
            if (capacity() > (std::numeric_limits<SizeType>::max)() / 2)
            {
                throw std::length_error("Deque capacity exhausted");
            }
            auto slots = makeSlots(capacity() == 0 ? 8 : capacity() * 2);
            const SizeType index = atFront ? 0 : m_size;
            // 先构造新元素，以支持 push_back(front()) 等自引用操作。
            slots[index].emplace(std::forward<Args>(args)...);
            moveElementsTo(slots, atFront ? 1 : 0);
            m_slots = std::move(slots);
            m_head = 0;
            ++m_size;
            return *m_slots[index];
        }

        void normalizeEmpty() noexcept
        {
            if (m_size == 0)
            {
                m_head = 0;
            }
        }

        void checkIndex(SizeType index) const
        {
            if (index >= m_size)
            {
                throw std::out_of_range("jgl::ds::Deque index out of range");
            }
        }

        void requireNotEmpty() const
        {
            if (empty())
            {
                throw std::out_of_range("jgl::ds::Deque is empty");
            }
        }

        Vector<std::optional<T>> m_slots;
        SizeType m_size = 0;
        SizeType m_head = 0;
    };
}
