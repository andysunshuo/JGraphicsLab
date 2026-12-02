#pragma once

// 学习重点：拉链法哈希表。
// bucket = hash(key) % bucket_count；哈希冲突的键存入同一桶的单链表。
// 哈希分布良好且装载因子受控时，查找/插入/删除平均为 O(1)，最坏为 O(n)。
// rehash 会改变取模结果，因此必须重新连接所有节点，但不需要复制节点中的值。
// max_load_factor 决定何时扩桶，本实现默认阈值为 0.75。
#include <cmath>
#include <cstddef>
#include <functional>
#include <limits>
#include <memory>
#include <stdexcept>
#include <type_traits>
#include <utility>

#include "Vector.h"

namespace jgl::ds
{
    template <typename Key, typename Value, typename Hash = std::hash<Key>, typename KeyEqual = std::equal_to<Key>>
    class HashMap
    {
    private:
        struct Node
        {
            Key key;
            Value value;
            Node* next;

            Node(const Key& newKey, const Value& newValue, Node* nextNode)
                : key(newKey), value(newValue), next(nextNode) {}
        };

    public:
        using SizeType = std::size_t;

        explicit HashMap(SizeType bucketCount = 8)
            : m_buckets(bucketCount == 0 ? 8 : bucketCount, nullptr) {}

        ~HashMap() { clear(); }

        HashMap(const HashMap& other)
            : m_buckets(other.bucket_count(), nullptr), m_maxLoadFactor(other.m_maxLoadFactor),
              m_hasher(other.m_hasher), m_equal(other.m_equal)
        {
            try
            {
                other.forEach([this](const Key& key, const Value& value) { insert(key, value); });
            }
            catch (...)
            {
                clear();
                throw;
            }
        }

        HashMap(HashMap&& other) : HashMap()
        {
            swap(other);
        }

        HashMap& operator=(HashMap other)
        {
            swap(other);
            return *this;
        }

        void swap(HashMap& other) noexcept(
            std::is_nothrow_swappable_v<Hash> && std::is_nothrow_swappable_v<KeyEqual>)
        {
            static_assert(std::is_nothrow_swappable_v<Hash> && std::is_nothrow_swappable_v<KeyEqual>,
                "HashMap ownership transfer requires nonthrowing policy swaps");
            m_buckets.swap(other.m_buckets);
            using std::swap;
            swap(m_size, other.m_size);
            swap(m_maxLoadFactor, other.m_maxLoadFactor);
            swap(m_hasher, other.m_hasher);
            swap(m_equal, other.m_equal);
        }

        bool insert(const Key& key, const Value& value)
        {
            if (findNode(key) != nullptr)
            {
                return false;
            }
            insertNew(key, value);
            return true;
        }

        void set(const Key& key, const Value& value)
        {
            Node* node = findNode(key);
            if (node != nullptr)
            {
                node->value = value;
            }
            else
            {
                insertNew(key, value);
            }
        }

        Value& operator[](const Key& key)
        {
            Node* node = findNode(key);
            return node != nullptr ? node->value : insertNew(key, Value{}).value;
        }

        // 缺失的键返回空指针，不插入新条目。
        [[nodiscard]] Value* find(const Key& key)
        {
            Node* node = findNode(key);
            return node ? std::addressof(node->value) : nullptr;
        }

        [[nodiscard]] const Value* find(const Key& key) const
        {
            const Node* node = findNode(key);
            return node ? std::addressof(node->value) : nullptr;
        }

        Value& at(const Key& key)
        {
            Node* node = findNode(key);
            if (node == nullptr)
            {
                throw std::out_of_range("jgl::ds::HashMap key not found");
            }
            return node->value;
        }

        const Value& at(const Key& key) const
        {
            const Node* node = findNode(key);
            if (node == nullptr)
            {
                throw std::out_of_range("jgl::ds::HashMap key not found");
            }
            return node->value;
        }

        [[nodiscard]] bool contains(const Key& key) const { return findNode(key) != nullptr; }
        [[nodiscard]] bool contains_key(const Key& key) const { return contains(key); }

        bool erase(const Key& key)
        {
            const SizeType index = bucketIndex(key);

            Node* previous = nullptr;
            Node* node = m_buckets[index];
            while (node != nullptr)
            {
                if (m_equal(node->key, key))
                {
                    if (previous == nullptr)
                    {
                        m_buckets[index] = node->next;
                    }
                    else
                    {
                        previous->next = node->next;
                    }
                    delete node;
                    --m_size;
                    return true;
                }
                previous = node;
                node = node->next;
            }
            return false;
        }

        bool remove(const Key& key) { return erase(key); }

        void clear() noexcept
        {
            for (Node*& bucket : m_buckets)
            {
                Node* node = bucket;
                while (node != nullptr)
                {
                    Node* next = node->next;
                    delete node;
                    node = next;
                }
                bucket = nullptr;
            }
            m_size = 0;
        }

        // 桶数变化会改变取模结果，因此每个节点都要重新计算桶并重新链接。
        void rehash(SizeType newBucketCount)
        {
            if (newBucketCount < 1)
            {
                newBucketCount = 1;
            }

            Vector<Node*> newBuckets(newBucketCount, nullptr);
            Vector<SizeType> indices;
            indices.reserve(m_size);
            // 用户提供的哈希函数可能抛异常。先计算所有下标，再修改桶链。
            for (const Node* bucket : m_buckets)
            {
                for (const Node* node = bucket; node != nullptr; node = node->next)
                {
                    indices.push_back(m_hasher(node->key) % newBucketCount);
                }
            }

            SizeType position = 0;
            for (Node* bucket : m_buckets)
            {
                Node* node = bucket;
                while (node != nullptr)
                {
                    Node* next = node->next;
                    const SizeType newIndex = indices[position++];
                    node->next = newBuckets[newIndex];
                    newBuckets[newIndex] = node;
                    node = next;
                }
            }
            m_buckets = std::move(newBuckets);
        }

        template <typename Function>
        void forEach(Function function) const
        {
            for (Node* bucket : m_buckets)
            {
                for (const Node* node = bucket; node != nullptr; node = node->next)
                {
                    function(node->key, node->value);
                }
            }
        }

        [[nodiscard]] SizeType size() const noexcept { return m_size; }
        [[nodiscard]] bool empty() const noexcept { return m_size == 0; }
        [[nodiscard]] SizeType bucket_count() const noexcept { return m_buckets.size(); }
        [[nodiscard]] float load_factor() const noexcept
        {
            return static_cast<float>(m_size) / static_cast<float>(bucket_count());
        }

        void max_load_factor(float factor)
        {
            if (factor <= 0.0f || !std::isfinite(factor))
            {
                throw std::invalid_argument("HashMap max load factor must be positive and finite");
            }
            m_maxLoadFactor = factor;
        }

    private:
        [[nodiscard]] SizeType bucketIndex(const Key& key) const
        {
            return m_hasher(key) % bucket_count();
        }

        Node* findNode(const Key& key)
        {
            return const_cast<Node*>(static_cast<const HashMap&>(*this).findNode(key));
        }

        const Node* findNode(const Key& key) const
        {
            for (const Node* node = m_buckets[bucketIndex(key)]; node != nullptr; node = node->next)
            {
                if (m_equal(node->key, key))
                {
                    return node;
                }
            }
            return nullptr;
        }

        Node& insertNew(const Key& key, const Value& value)
        {
            growForInsert();
            const SizeType index = bucketIndex(key);
            m_buckets[index] = new Node(key, value, m_buckets[index]);
            ++m_size;
            return *m_buckets[index];
        }

        // 先算好需要的容量，再一次性重建桶链。
        void growForInsert()
        {
            constexpr SizeType limit = (std::numeric_limits<SizeType>::max)() / sizeof(Node*);
            const long double nextSize = static_cast<long double>(m_size) + 1.0L;
            SizeType count = bucket_count();
            while (nextSize / static_cast<long double>(count) > m_maxLoadFactor)
            {
                if (count >= limit)
                {
                    throw std::length_error("HashMap bucket capacity exhausted");
                }
                count = count > limit / 2 ? limit : count * 2;
            }
            if (count != bucket_count())
            {
                rehash(count);
            }
        }

        Vector<Node*> m_buckets;
        SizeType m_size = 0;
        float m_maxLoadFactor = 0.75f;
        Hash m_hasher{};
        KeyEqual m_equal{};
    };
}
