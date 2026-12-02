#pragma once

#include <cstddef>
#include <stdexcept>

#include "Vector.h"

namespace jgl::ds
{
    // m_sums[i - 1] 保存以 i 为右端的 lowbit(i) 个元素之和。
    // 内部编号从 1 开始，接口使用 0-based 下标和半开区间。
    template <typename T>
    class FenwickTree
    {
    public:
        using SizeType = std::size_t;

        explicit FenwickTree(SizeType count) : m_sums(count, T{}) {}

        [[nodiscard]] SizeType size() const noexcept { return m_sums.size(); }

        void add(SizeType index, const T& delta)
        {
            if (index >= size())
            {
                throw std::out_of_range("FenwickTree index out of range");
            }

            for (SizeType i = index + 1; ; )
            {
                m_sums[i - 1] += delta;
                const SizeType step = lowbit(i);
                if (step > size() - i)
                {
                    break;
                }
                i += step;
            }
        }

        [[nodiscard]] T prefixSum(SizeType count) const
        {
            if (count > size())
            {
                throw std::out_of_range("FenwickTree prefix out of range");
            }

            T sum{};
            for (SizeType i = count; i > 0; i -= lowbit(i))
            {
                sum += m_sums[i - 1];
            }
            return sum;
        }

        [[nodiscard]] T rangeSum(SizeType first, SizeType last) const
        {
            if (first > last || last > size())
            {
                throw std::out_of_range("FenwickTree range out of bounds");
            }
            return prefixSum(last) - prefixSum(first);
        }

    private:
        static SizeType lowbit(SizeType value) noexcept
        {
            return value & (~value + 1);
        }

        Vector<T> m_sums;
    };
}
