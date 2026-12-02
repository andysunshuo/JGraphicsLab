#pragma once

// 学习重点：并查集（Disjoint Set Union）。
// 每个集合用一棵父指针树表示；find 找根，unite 合并两个根。
// 路径压缩让访问过的节点直接指向根，按秩合并避免高树挂到矮树下面。
// 两种优化结合后，均摊复杂度接近 O(1)，常用于连通分量和 Kruskal 算法。
#include <cstddef>
#include <stdexcept>
#include <utility>

#include "Vector.h"

namespace jgl::ds
{
    class DisjointSet
    {
    public:
        using SizeType = std::size_t;

        explicit DisjointSet(SizeType count) : m_parent(count), m_rank(count, 0), m_setCount(count)
        {
            for (SizeType i = 0; i < count; ++i)
            {
                m_parent[i] = i;
            }
        }

        DisjointSet(const DisjointSet&) = default;
        DisjointSet(DisjointSet&& other) noexcept
            : m_parent(std::move(other.m_parent)), m_rank(std::move(other.m_rank)),
              m_setCount(std::exchange(other.m_setCount, 0)) {}

        DisjointSet& operator=(DisjointSet other) noexcept
        {
            m_parent.swap(other.m_parent);
            m_rank.swap(other.m_rank);
            std::swap(m_setCount, other.m_setCount);
            return *this;
        }

        SizeType find(SizeType value)
        {
            checkIndex(value);
            if (m_parent[value] != value)
            {
                // 路径压缩：递归找到根后，让沿途节点直接指向根。
                m_parent[value] = find(m_parent[value]);
            }
            return m_parent[value];
        }

        bool unite(SizeType first, SizeType second)
        {
            SizeType firstRoot = find(first);
            SizeType secondRoot = find(second);
            if (firstRoot == secondRoot)
            {
                return false;
            }

            // 按秩合并：始终让较矮的树挂到较高的树下面。
            if (m_rank[firstRoot] < m_rank[secondRoot])
            {
                std::swap(firstRoot, secondRoot);
            }
            m_parent[secondRoot] = firstRoot;
            if (m_rank[firstRoot] == m_rank[secondRoot])
            {
                ++m_rank[firstRoot];
            }
            --m_setCount;
            return true;
        }

        bool connected(SizeType first, SizeType second) { return find(first) == find(second); }
        [[nodiscard]] SizeType size() const noexcept { return m_parent.size(); }
        [[nodiscard]] SizeType setCount() const noexcept { return m_setCount; }

    private:
        void checkIndex(SizeType index) const
        {
            if (index >= m_parent.size())
            {
                throw std::out_of_range("jgl::ds::DisjointSet index out of range");
            }
        }

        Vector<SizeType> m_parent;
        Vector<SizeType> m_rank;
        SizeType m_setCount;
    };
}
