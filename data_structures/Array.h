#pragma once

// 学习重点：固定容量顺序容器。
// 元素直接存放在 Array 对象内部，不申请堆内存；N 属于类型的一部分，运行时不可改变。
// operator[] 追求速度而不检查越界，at() 在不可信下标场景中提供边界检查。
// 连续内存使随机访问为 O(1)，begin/end 也可以直接使用普通指针。
#include <cstddef>
#include <initializer_list>
#include <stdexcept>

namespace jgl::ds
{
    template <typename T, std::size_t N>
    class Array
    {
    public:
        using ValueType = T;
        using SizeType = std::size_t;
        using Iterator = T*;
        using ConstIterator = const T*;

        static_assert(N > 0, "Array size must be greater than zero");

        constexpr Array() = default;

        constexpr Array(std::initializer_list<T> values)
        {
            if (values.size() > N)
            {
                throw std::length_error("Too many values for jgl::ds::Array");
            }
            SizeType index = 0;
            for (const T& value : values)
            {
                m_data[index++] = value;
            }
        }

        [[nodiscard]] static constexpr SizeType size() noexcept { return N; }
        [[nodiscard]] static constexpr bool empty() noexcept { return false; }
        constexpr T* data() noexcept { return m_data; }
        constexpr const T* data() const noexcept { return m_data; }

        constexpr T& operator[](SizeType index) noexcept { return m_data[index]; }
        constexpr const T& operator[](SizeType index) const noexcept { return m_data[index]; }

        constexpr T& at(SizeType index)
        {
            checkIndex(index);
            return m_data[index];
        }

        constexpr const T& at(SizeType index) const
        {
            checkIndex(index);
            return m_data[index];
        }

        constexpr T& front() noexcept { return m_data[0]; }
        constexpr const T& front() const noexcept { return m_data[0]; }
        constexpr T& back() noexcept { return m_data[N - 1]; }
        constexpr const T& back() const noexcept { return m_data[N - 1]; }

        constexpr void fill(const T& value)
        {
            for (T& element : m_data)
            {
                element = value;
            }
        }

        constexpr bool operator==(const Array& other) const
        {
            for (SizeType index = 0; index < N; ++index)
            {
                if (!(m_data[index] == other.m_data[index]))
                {
                    return false;
                }
            }
            return true;
        }

        constexpr Iterator begin() noexcept { return m_data; }
        constexpr Iterator end() noexcept { return m_data + N; }
        constexpr ConstIterator begin() const noexcept { return m_data; }
        constexpr ConstIterator end() const noexcept { return m_data + N; }
        constexpr ConstIterator cbegin() const noexcept { return m_data; }
        constexpr ConstIterator cend() const noexcept { return m_data + N; }

    private:
        static constexpr void checkIndex(SizeType index)
        {
            if (index >= N)
            {
                throw std::out_of_range("jgl::ds::Array index out of range");
            }
        }

        T m_data[N]{};
    };
}
