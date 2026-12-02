#pragma once

// 学习重点：集合只关心键是否存在，不需要额外的值。
// 本实现复用 HashMap<T, bool>，从而共享哈希、冲突处理、扩容和删除逻辑。
// bool 只是占位值；真正的数据是键本身。
#include <cstddef>
#include <functional>

#include "HashMap.h"

namespace jgl::ds
{
    template <typename T, typename Hash = std::hash<T>, typename Equal = std::equal_to<T>>
    class HashSet
    {
    public:
        using SizeType = std::size_t;

        bool insert(const T& value) { return m_values.insert(value, true); }
        bool erase(const T& value) { return m_values.erase(value); }
        bool remove(const T& value) { return erase(value); }
        [[nodiscard]] bool contains(const T& value) const { return m_values.contains(value); }
        [[nodiscard]] SizeType size() const noexcept { return m_values.size(); }
        [[nodiscard]] bool empty() const noexcept { return m_values.empty(); }
        [[nodiscard]] SizeType bucket_count() const noexcept { return m_values.bucket_count(); }
        [[nodiscard]] float load_factor() const noexcept { return m_values.load_factor(); }
        void clear() noexcept { m_values.clear(); }
        void rehash(SizeType count) { m_values.rehash(count); }

        template <typename Function>
        void forEach(Function visit) const
        {
            m_values.forEach([&](const T& key, bool) { visit(key); });
        }

    private:
        HashMap<T, bool, Hash, Equal> m_values;
    };
}
