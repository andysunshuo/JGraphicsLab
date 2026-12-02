#pragma once

#include <cstddef>
#include <initializer_list>
#include <limits>
#include <stdexcept>
#include <utility>

#include "Vector.h"

namespace jgl::ds
{
    // 叶子放在 [m_base, 2 * m_base)，每个父结点保存两个孩子的和。
    // m_base 取覆盖全部元素的最小 2 的幂，多余叶子补零。
    template <typename T>
    class SegmentTree
    {
    public:
        using SizeType = std::size_t;

        explicit SegmentTree(SizeType count)
            : m_size(count), m_base(leafCapacity(count)), m_sums(m_base * 2, T{}) {}

        SegmentTree(std::initializer_list<T> values) : SegmentTree(values.size())
        {
            SizeType leaf = m_base;
            for (const T& value : values)
            {
                m_sums[leaf++] = value;
            }
            for (SizeType node = m_base - 1; node > 0; --node)
            {
                update(node);
            }
        }

        SegmentTree(const SegmentTree&) = default;
        SegmentTree(SegmentTree&& other) noexcept
            : m_size(std::exchange(other.m_size, 0)), m_base(std::exchange(other.m_base, 1)),
              m_sums(std::move(other.m_sums)) {}

        SegmentTree& operator=(SegmentTree other) noexcept
        {
            std::swap(m_size, other.m_size);
            std::swap(m_base, other.m_base);
            m_sums.swap(other.m_sums);
            return *this;
        }

        [[nodiscard]] SizeType size() const noexcept { return m_size; }

        void set(SizeType index, const T& value)
        {
            if (index >= m_size)
            {
                throw std::out_of_range("SegmentTree index out of range");
            }

            SizeType node = m_base + index;
            m_sums[node] = value;
            for (node /= 2; node > 0; node /= 2)
            {
                update(node);
            }
        }

        [[nodiscard]] T rangeSum(SizeType first, SizeType last) const
        {
            if (first > last || last > m_size)
            {
                throw std::out_of_range("SegmentTree range out of bounds");
            }

            T leftSum{};
            T rightSum{};
            for (SizeType left = m_base + first, right = m_base + last; left < right; left /= 2, right /= 2)
            {
                if (left % 2 != 0)
                {
                    leftSum = leftSum + m_sums[left++];
                }
                if (right % 2 != 0)
                {
                    rightSum = m_sums[--right] + rightSum;
                }
            }
            return leftSum + rightSum;
        }

    private:
        static SizeType leafCapacity(SizeType count)
        {
            constexpr SizeType limit = (std::numeric_limits<SizeType>::max)() / 2;
            SizeType leaves = 1;
            while (leaves < count)
            {
                if (leaves > limit / 2)
                {
                    throw std::length_error("SegmentTree capacity exhausted");
                }
                leaves *= 2;
            }
            return leaves;
        }

        void update(SizeType node)
        {
            m_sums[node] = m_sums[node * 2] + m_sums[node * 2 + 1];
        }

        SizeType m_size;
        SizeType m_base;
        Vector<T> m_sums;
    };
}
