#pragma once

// 学习重点：动态数组的内存模型、对象生命周期与 Rule of Five。
// m_data 指向原始连续内存，m_size 表示已经构造的对象数，m_capacity 表示最多可容纳的对象数。
// size 与 capacity 分离后，push_back 不需要每次重新分配；容量按倍数增长可获得均摊 O(1)。
// reserve 只改变容量，resize 才改变有效元素数量。扩容时必须搬移对象并正确处理异常。
// 拷贝执行深拷贝，移动只转移所有权；析构只销毁 [0, size) 中真正存在的对象。
#include <cstddef>
#include <initializer_list>
#include <memory>
#include <stdexcept>
#include <utility>

namespace jgl::ds
{
    template <typename T>
    class Vector
    {
    public:
        using ValueType = T;
        using SizeType = std::size_t;
        using Iterator = T*;
        using ConstIterator = const T*;

        Vector() noexcept = default;

        // 先申请原始内存，再逐个构造对象；若构造抛异常，必须回收已完成的部分。
        explicit Vector(SizeType count, const T& value = T{})
        {
            reserve(count);
            try
            {
                while (m_size < count)
                {
                    constructAt(m_data + m_size, value);
                    ++m_size;
                }
            }
            catch (...)
            {
                releaseStorage();
                throw;
            }
        }

        Vector(std::initializer_list<T> values)
        {
            reserve(values.size());
            try
            {
                for (const T& value : values)
                {
                    push_back(value);
                }
            }
            catch (...)
            {
                releaseStorage();
                throw;
            }
        }

        ~Vector() { releaseStorage(); }

        // 深拷贝：新旧 Vector 拥有彼此独立的内存。
        Vector(const Vector& other)
        {
            reserve(other.m_size);
            try
            {
                for (const T& value : other)
                {
                    constructAt(m_data + m_size, value);
                    ++m_size;
                }
            }
            catch (...)
            {
                releaseStorage();
                throw;
            }
        }

        // 移动构造只转移指针，并把源对象恢复为空，避免重复释放。
        Vector(Vector&& other) noexcept
            : m_data(other.m_data), m_size(other.m_size), m_capacity(other.m_capacity)
        {
            other.m_data = nullptr;
            other.m_size = 0;
            other.m_capacity = 0;
        }

        // copy-and-swap：临时副本成功后再交换，提供强异常安全保证。
        Vector& operator=(const Vector& other)
        {
            if (this != &other)
            {
                Vector copy(other);
                swap(copy);
            }
            return *this;
        }

        Vector& operator=(Vector&& other) noexcept
        {
            if (this != &other)
            {
                releaseStorage();
                m_data = other.m_data;
                m_size = other.m_size;
                m_capacity = other.m_capacity;
                other.m_data = nullptr;
                other.m_size = 0;
                other.m_capacity = 0;
            }
            return *this;
        }

        void swap(Vector& other) noexcept
        {
            using std::swap;
            swap(m_data, other.m_data);
            swap(m_size, other.m_size);
            swap(m_capacity, other.m_capacity);
        }

        void push_back(const T& value) { emplace_back(value); }
        void push_back(T&& value) { emplace_back(std::move(value)); }

        template <typename... Args>
        T& emplace_back(Args&&... args)
        {
            if (m_size == m_capacity)
            {
                return growAndEmplace(std::forward<Args>(args)...);
            }
            constructAt(m_data + m_size, std::forward<Args>(args)...);
            ++m_size;
            return back();
        }

        void pop_back()
        {
            requireNotEmpty();
            --m_size;
            destroyAt(m_data + m_size);
        }

        // 在 index 前插入；按值接收可以安全处理 value 原本就在当前 Vector 中的情况。
        void insert(SizeType index, T value)
        {
            if (index > m_size)
            {
                throw std::out_of_range("jgl::ds::Vector insert index out of range");
            }
            if (index == m_size)
            {
                push_back(std::move(value));
                return;
            }

            ensureCapacityForOneMore();
            const SizeType oldSize = m_size;
            constructAt(m_data + oldSize, std::move(m_data[oldSize - 1]));

            ++m_size;
            for (SizeType i = oldSize - 1; i > index; --i)
            {
                m_data[i] = std::move(m_data[i - 1]);
            }
            m_data[index] = std::move(value);
        }

        void erase(SizeType index)
        {
            checkIndex(index);
            for (SizeType i = index; i + 1 < m_size; ++i)
            {
                m_data[i] = std::move(m_data[i + 1]);
            }
            --m_size;
            destroyAt(m_data + m_size);
        }

        // reserve 只更换存储，不改变 size；move_if_noexcept 在必要时退回安全拷贝。
        void reserve(SizeType newCapacity)
        {
            if (newCapacity <= m_capacity)
            {
                return;
            }

            T* newData = allocate(newCapacity);
            SizeType constructed = 0;
            try
            {
                for (; constructed < m_size; ++constructed)
                {
                    constructAt(newData + constructed, std::move_if_noexcept(m_data[constructed]));
                }
            }
            catch (...)
            {
                destroyRange(newData, constructed);
                deallocate(newData, newCapacity);
                throw;
            }

            destroyRange(m_data, m_size);
            deallocate(m_data, m_capacity);
            m_data = newData;
            m_capacity = newCapacity;
        }

        // 缩小时析构多余对象，增大时构造新对象。
        void resize(SizeType newSize, const T& value = T{})
        {
            if (newSize < m_size)
            {
                while (m_size > newSize)
                {
                    pop_back();
                }
                return;
            }
            if (newSize > m_capacity)
            {
                // 填充值可能引用当前数组中的元素，扩容前保留一份副本。
                const T fill(value);
                reserve(newSize);
                appendCopies(newSize, fill);
                return;
            }
            appendCopies(newSize, value);
        }

        void clear() noexcept
        {
            destroyRange(m_data, m_size);
            m_size = 0;
        }

        [[nodiscard]] SizeType size() const noexcept { return m_size; }
        [[nodiscard]] SizeType capacity() const noexcept { return m_capacity; }
        [[nodiscard]] bool empty() const noexcept { return m_size == 0; }
        T* data() noexcept { return m_data; }
        const T* data() const noexcept { return m_data; }
        T& operator[](SizeType index) noexcept { return m_data[index]; }
        const T& operator[](SizeType index) const noexcept { return m_data[index]; }

        T& at(SizeType index)
        {
            checkIndex(index);
            return m_data[index];
        }

        const T& at(SizeType index) const
        {
            checkIndex(index);
            return m_data[index];
        }

        T& front()
        {
            requireNotEmpty();
            return m_data[0];
        }

        const T& front() const
        {
            requireNotEmpty();
            return m_data[0];
        }

        T& back()
        {
            requireNotEmpty();
            return m_data[m_size - 1];
        }

        const T& back() const
        {
            requireNotEmpty();
            return m_data[m_size - 1];
        }

        Iterator begin() noexcept { return m_data; }
        Iterator end() noexcept { return m_size == 0 ? m_data : m_data + m_size; }
        ConstIterator begin() const noexcept { return m_data; }
        ConstIterator end() const noexcept { return m_size == 0 ? m_data : m_data + m_size; }
        ConstIterator cbegin() const noexcept { return begin(); }
        ConstIterator cend() const noexcept { return end(); }

        [[nodiscard]] SizeType find(const T& value) const
        {
            for (SizeType i = 0; i < m_size; ++i)
            {
                if (m_data[i] == value)
                {
                    return i;
                }
            }
            return m_size;
        }

    private:

        using Allocator = std::allocator<T>;
        using Traits = std::allocator_traits<Allocator>;

        template <typename... Args>
        void constructAt(T* address, Args&&... args)
        {
            Traits::construct(m_allocator, address, std::forward<Args>(args)...);
        }

        void destroyAt(T* address) noexcept { Traits::destroy(m_allocator, address); }
        T* allocate(SizeType count) { return count == 0 ? nullptr : Traits::allocate(m_allocator, count); }

        void deallocate(T* pointer, SizeType count) noexcept
        {
            if (pointer != nullptr)
            {
                Traits::deallocate(m_allocator, pointer, count);
            }
        }

        void destroyRange(T* pointer, SizeType count) noexcept
        {
            for (SizeType i = 0; i < count; ++i)
            {
                destroyAt(pointer + i);
            }
        }

        void releaseStorage() noexcept
        {
            clear();
            deallocate(m_data, m_capacity);
            m_data = nullptr;
            m_capacity = 0;
        }

        // 容量翻倍使连续 push_back 获得均摊 O(1) 复杂度。
        void ensureCapacityForOneMore()
        {
            if (m_size == m_capacity)
            {
                reserve(nextCapacity());
            }
        }

        [[nodiscard]] SizeType nextCapacity() const
        {
            const SizeType limit = Traits::max_size(m_allocator);
            if (m_capacity == limit)
            {
                throw std::length_error("Vector capacity exhausted");
            }
            if (m_capacity == 0)
            {
                return 1;
            }
            return m_capacity > limit / 2 ? limit : m_capacity * 2;
        }

        template <typename... Args>
        T& growAndEmplace(Args&&... args)
        {
            const SizeType newCapacity = nextCapacity();
            T* newData = allocate(newCapacity);
            SizeType relocated = 0;
            bool appended = false;
            try
            {
                // 先构造尾部。参数可能引用旧缓冲区中的对象。
                constructAt(newData + m_size, std::forward<Args>(args)...);
                appended = true;
                for (; relocated < m_size; ++relocated)
                {
                    constructAt(newData + relocated, std::move_if_noexcept(m_data[relocated]));
                }
            }
            catch (...)
            {
                destroyRange(newData, relocated);
                if (appended)
                {
                    destroyAt(newData + m_size);
                }
                deallocate(newData, newCapacity);
                throw;
            }

            destroyRange(m_data, m_size);
            deallocate(m_data, m_capacity);
            m_data = newData;
            m_capacity = newCapacity;
            ++m_size;
            return m_data[m_size - 1];
        }

        void appendCopies(SizeType newSize, const T& value)
        {
            while (m_size < newSize)
            {
                emplace_back(value);
            }
        }

        void checkIndex(SizeType index) const
        {
            if (index >= m_size)
            {
                throw std::out_of_range("jgl::ds::Vector index out of range");
            }
        }

        void requireNotEmpty() const
        {
            if (empty())
            {
                throw std::out_of_range("jgl::ds::Vector is empty");
            }
        }

        Allocator m_allocator;
        T* m_data = nullptr;
        SizeType m_size = 0;
        SizeType m_capacity = 0;
    };
}
