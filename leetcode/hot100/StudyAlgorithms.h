#pragma once

#include <cstddef>
#include <memory>
#include <utility>

#include "../../data_structures/Vector.h"

namespace jgl::study
{
    template <typename First, typename Second>
    struct Pair
    {
        First first;
        Second second;

        bool operator<(const Pair& other) const
        {
            if (first < other.first) return true;
            if (other.first < first) return false;
            return second < other.second;
        }
    };

    template <typename T>
    struct Less
    {
        bool operator()(const T& a, const T& b) const { return a < b; }
    };

    template <typename T>
    struct Greater
    {
        bool operator()(const T& a, const T& b) const { return b < a; }
    };

    template <typename T>
    T minValue(T a, T b)
    {
        return b < a ? b : a;
    }

    template <typename T>
    T maxValue(T a, T b)
    {
        return a < b ? b : a;
    }

    template <typename T>
    void swapValues(T& a, T& b)
    {
        // 下标相同的原地算法也会调用交换。自移动可能改变对象的内容。
        if (std::addressof(a) == std::addressof(b)) return;
        T saved = std::move(a);
        a = std::move(b);
        b = std::move(saved);
    }

    template <typename T>
    void reverse(T* first, T* last)
    {
        while (first != last)
        {
            --last;
            if (first == last) break;
            swapValues(*first, *last);
            ++first;
        }
    }

    template <typename T>
    void fill(T* first, T* last, const T& value)
    {
        for (; first != last; ++first) *first = value;
    }

    template <typename T>
    void writeSequence(T* first, T* last, T value)
    {
        for (; first != last; ++first) *first = value++;
    }

    template <typename T>
    T sum(const T* first, const T* last)
    {
        T total{};
        for (; first != last; ++first) total += *first;
        return total;
    }

    inline int greatestCommonDivisor(int first, int second)
    {
        while (second != 0)
        {
            const int remainder = first % second;
            first = second;
            second = remainder;
        }
        return first;
    }

    template <typename T, typename Key>
    T* lowerBound(T* first, T* last, const Key& target)
    {
        while (first != last)
        {
            T* middle = first + (last - first) / 2;
            if (*middle < target) first = middle + 1;
            else last = middle;
        }
        return first;
    }

    template <typename T, typename Key>
    T* upperBound(T* first, T* last, const Key& target)
    {
        while (first != last)
        {
            T* middle = first + (last - first) / 2;
            if (!(target < *middle)) first = middle + 1;
            else last = middle;
        }
        return first;
    }

    namespace detail
    {
        template <typename T, typename Compare>
        void sortRange(T* first, T* buffer, std::size_t length, const Compare& before)
        {
            if (length < 2) return;
            const std::size_t middle = length / 2;
            sortRange(first, buffer, middle, before);
            sortRange(first + middle, buffer, length - middle, before);

            // 每次取较小的一侧。相等时先取左侧，因此排序稳定。
            std::size_t left = 0;
            std::size_t right = middle;
            for (std::size_t out = 0; out < length; ++out)
            {
                if (right == length || (left < middle && !before(first[right], first[left])))
                {
                    buffer[out] = std::move(first[left++]);
                }
                else
                {
                    buffer[out] = std::move(first[right++]);
                }
            }
            for (std::size_t i = 0; i < length; ++i)
            {
                first[i] = std::move(buffer[i]);
            }
        }
    }

    // 每层线性归并，层数 O(log n)，全程复用同一块缓冲区。
    template <typename T, typename Compare = Less<T>>
    void mergeSort(T* first, T* last, Compare before = {})
    {
        if (first == last) return;
        const auto length = static_cast<std::size_t>(last - first);
        ds::Vector<T> buffer(length);
        detail::sortRange(first, buffer.data(), length, before);
    }
}
