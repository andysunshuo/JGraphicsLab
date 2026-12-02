#pragma once

// 学习重点：带权邻接表图与常用图算法。
// 每个顶点只保存自己的出边，适合稀疏图；外部顶点值会映射为连续下标。
// BFS 使用队列逐层扩展，DFS 使用递归沿分支深入，拓扑排序使用入度。
// Dijkstra 每次从小顶优先队列取当前最近顶点，只适用于非负边权。
// 复杂度主要与顶点数 V 和边数 E 有关，邻接表遍历通常为 O(V+E)。
#include <cmath>
#include <cstddef>
#include <limits>
#include <stdexcept>
#include <utility>

#include "PriorityQueue.h"
#include "Queue.h"
#include "Vector.h"

namespace jgl::ds
{
    template <typename T>
    class Graph
    {
    public:
        using SizeType = std::size_t;
        static constexpr SizeType npos = static_cast<SizeType>(-1);

        struct Edge
        {
            SizeType to = 0;
            float weight = 1.0f;
        };

    private:
        struct Vertex
        {
            T value;
            Vector<Edge> edges;
            explicit Vertex(const T& newValue) : value(newValue) {}
        };

        struct DistanceEntry
        {
            float distance;
            SizeType vertex;

            bool operator<(const DistanceEntry& other) const { return distance > other.distance; }
        };

    public:
        bool addVertex(const T& value)
        {
            if (findVertex(value) != npos)
            {
                return false;
            }
            m_vertices.emplace_back(value);
            return true;
        }

        bool add_vertex(const T& value) { return addVertex(value); }

        bool addDirectedEdge(const T& from, const T& to, float weight = 1.0f)
        {
            if (weight < 0.0f || !std::isfinite(weight))
            {
                throw std::invalid_argument("Dijkstra graph edge weight must be nonnegative and finite");
            }
            const SizeType fromIndex = findVertex(from);
            const SizeType toIndex = findVertex(to);
            if (fromIndex == npos || toIndex == npos || hasEdge(fromIndex, toIndex))
            {
                return false;
            }
            m_vertices[fromIndex].edges.push_back({toIndex, weight});
            return true;
        }

        bool addUndirectedEdge(const T& first, const T& second, float weight = 1.0f)
        {
            if (weight < 0.0f || !std::isfinite(weight))
            {
                throw std::invalid_argument("Dijkstra graph edge weight must be nonnegative and finite");
            }
            const SizeType firstIndex = findVertex(first);
            const SizeType secondIndex = findVertex(second);
            if (firstIndex == npos || secondIndex == npos)
            {
                return false;
            }
            const bool addForward = !hasEdge(firstIndex, secondIndex);
            const bool addReverse = firstIndex != secondIndex && !hasEdge(secondIndex, firstIndex);
            auto& forward = m_vertices[firstIndex].edges;
            if (addForward)
            {
                forward.push_back({secondIndex, weight});
            }
            try
            {
                if (addReverse)
                {
                    m_vertices[secondIndex].edges.push_back({firstIndex, weight});
                }
            }
            catch (...)
            {
                // 双向操作的第二次分配失败时，撤销已经加入的第一条边。
                if (addForward)
                {
                    forward.pop_back();
                }
                throw;
            }
            return addForward || addReverse;
        }

        bool add_edge_directed(const T& from, const T& to) { return addDirectedEdge(from, to); }
        bool add_edge_undirected(const T& first, const T& second) { return addUndirectedEdge(first, second); }

        [[nodiscard]] bool containsVertex(const T& value) const { return findVertex(value) != npos; }
        [[nodiscard]] bool contains_vertex(const T& value) const { return containsVertex(value); }

        [[nodiscard]] bool containsEdge(const T& from, const T& to) const
        {
            const SizeType fromIndex = findVertex(from);
            const SizeType toIndex = findVertex(to);
            return fromIndex != npos && toIndex != npos && hasEdge(fromIndex, toIndex);
        }

        [[nodiscard]] bool contains_edge(const T& from, const T& to) const { return containsEdge(from, to); }
        [[nodiscard]] SizeType vertexCount() const noexcept { return m_vertices.size(); }
        [[nodiscard]] SizeType vertex_count() const noexcept { return vertexCount(); }

        [[nodiscard]] SizeType edgeCount() const noexcept
        {
            SizeType count = 0;
            for (const Vertex& vertex : m_vertices)
            {
                count += vertex.edges.size();
            }
            return count;
        }

        [[nodiscard]] SizeType edge_count() const noexcept { return edgeCount(); }
        [[nodiscard]] bool empty() const noexcept { return m_vertices.empty(); }
        void clear() noexcept { m_vertices.clear(); }

        [[nodiscard]] Vector<T> bfs(const T& start) const
        {
            Vector<T> output;
            bfs(start, output);
            return output;
        }

        // 入队时立即标记 visited，避免多条入边把同一顶点重复加入队列。
        void bfs(const T& start, Vector<T>& output) const
        {
            output.clear();
            const SizeType startIndex = findVertex(start);
            if (startIndex == npos)
            {
                return;
            }

            Vector<bool> visited(m_vertices.size(), false);
            Queue<SizeType> queue;
            queue.enqueue(startIndex);
            visited[startIndex] = true;
            while (!queue.empty())
            {
                const SizeType current = queue.front();
                queue.dequeue();
                output.push_back(m_vertices[current].value);
                for (const Edge& edge : m_vertices[current].edges)
                {
                    if (!visited[edge.to])
                    {
                        visited[edge.to] = true;
                        queue.enqueue(edge.to);
                    }
                }
            }
        }

        [[nodiscard]] Vector<T> dfs(const T& start) const
        {
            Vector<T> output;
            dfs(start, output);
            return output;
        }

        void dfs(const T& start, Vector<T>& output) const
        {
            output.clear();
            const SizeType startIndex = findVertex(start);
            if (startIndex == npos)
            {
                return;
            }
            Vector<bool> visited(m_vertices.size(), false);
            dfsVisit(startIndex, visited, output);
        }

        // Kahn 算法反复移除入度为 0 的顶点；最终数量不足说明存在环。
        bool topologicalSort(Vector<T>& output) const
        {
            output.clear();
            Vector<SizeType> indegree(m_vertices.size(), 0);
            for (const Vertex& vertex : m_vertices)
            {
                for (const Edge& edge : vertex.edges)
                {
                    ++indegree[edge.to];
                }
            }
            Queue<SizeType> ready;
            for (SizeType i = 0; i < indegree.size(); ++i)
            {
                if (indegree[i] == 0)
                {
                    ready.enqueue(i);
                }
            }
            while (!ready.empty())
            {
                const SizeType current = ready.front();
                ready.dequeue();
                output.push_back(m_vertices[current].value);
                for (const Edge& edge : m_vertices[current].edges)
                {
                    if (--indegree[edge.to] == 0)
                    {
                        ready.enqueue(edge.to);
                    }
                }
            }
            return output.size() == m_vertices.size();
        }

        // distances 保存当前最优距离，优先队列总是先扩展最小候选距离。
        [[nodiscard]] Vector<float> dijkstra(const T& start) const
        {
            const SizeType startIndex = findVertex(start);
            Vector<float> distances(m_vertices.size(), std::numeric_limits<float>::infinity());
            if (startIndex == npos)
            {
                return distances;
            }

            PriorityQueue<DistanceEntry> pending;
            distances[startIndex] = 0.0f;
            pending.push({0.0f, startIndex});
            while (!pending.empty())
            {
                const DistanceEntry current = pending.top();
                pending.pop();

                // 队列可能保留旧候选；若已有更短距离，则跳过这个过期项。
                if (current.distance > distances[current.vertex])
                {
                    continue;
                }
                for (const Edge& edge : m_vertices[current.vertex].edges)
                {
                    const float candidate = current.distance + edge.weight;
                    if (candidate < distances[edge.to])
                    {
                        distances[edge.to] = candidate;
                        pending.push({candidate, edge.to});
                    }
                }
            }
            return distances;
        }

    private:
        [[nodiscard]] SizeType findVertex(const T& value) const
        {
            for (SizeType i = 0; i < m_vertices.size(); ++i)
            {
                if (m_vertices[i].value == value)
                {
                    return i;
                }
            }
            return npos;
        }

        [[nodiscard]] bool hasEdge(SizeType from, SizeType to) const
        {
            for (const Edge& edge : m_vertices[from].edges)
            {
                if (edge.to == to)
                {
                    return true;
                }
            }
            return false;
        }

        void dfsVisit(SizeType index, Vector<bool>& visited, Vector<T>& output) const
        {
            visited[index] = true;
            output.push_back(m_vertices[index].value);
            for (const Edge& edge : m_vertices[index].edges)
            {
                if (!visited[edge.to])
                {
                    dfsVisit(edge.to, visited, output);
                }
            }
        }

        Vector<Vertex> m_vertices;
    };
}
