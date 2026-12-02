// 146. LRU 缓存
// https://leetcode.cn/problems/lru-cache/

#include <cstddef>

#include "../../../data_structures/DoublyLinkedList.h"
#include "../../../data_structures/HashMap.h"
#include "../StudyAlgorithms.h"

namespace ds = jgl::ds;
namespace study = jgl::study;

// 复用仓库的双链表。索引保存节点迭代器，moveToFront 只改链接。
class LRUCache1 {
public:
    explicit LRUCache1(int capacity) : capacity_(static_cast<std::size_t>(capacity)) {}
    LRUCache1(const LRUCache1&) = delete;
    LRUCache1& operator=(const LRUCache1&) = delete;

    int get(int key) {
        const auto* position = index_.find(key);
        if (!position) return -1;
        entries_.moveToFront(*position);
        return (*position)->second;
    }

    void put(int key, int value) {
        if (const auto* position = index_.find(key)) {
            (*position)->second = value;
            entries_.moveToFront(*position);
            return;
        }

        entries_.push_front({key, value});
        try {
            index_.insert(key, entries_.begin());
        } catch (...) {
            entries_.pop_front();
            throw;
        }

        if (entries_.size() > capacity_) {
            index_.erase(entries_.back().first);
            entries_.pop_back();
        }
    }

private:
    using Entries = ds::DoublyLinkedList<study::Pair<int, int>>;
    std::size_t capacity_;
    Entries entries_;
    ds::HashMap<int, Entries::Iterator> index_;
};

// 手动维护前后哨兵和节点生命周期。查找依然复用仓库的 HashMap。
class LRUCache2 {
public:
    explicit LRUCache2(int capacity) : capacity_(static_cast<std::size_t>(capacity)) {
        front_.next = &back_;
        back_.previous = &front_;
    }
    LRUCache2(const LRUCache2&) = delete;
    LRUCache2& operator=(const LRUCache2&) = delete;

    ~LRUCache2() {
        for (auto* entry = front_.next; entry != &back_;) {
            auto* next = entry->next;
            delete entry;
            entry = next;
        }
    }

    int get(int key) {
        auto* found = index_.find(key);
        if (!found) return -1;
        auto& entry = **found;
        unlink(entry);
        linkFirst(entry);
        return entry.value;
    }

    void put(int key, int value) {
        if (auto* found = index_.find(key)) {
            auto& entry = **found;
            entry.value = value;
            unlink(entry);
            linkFirst(entry);
            return;
        }

        auto* created = new Entry{key, value};
        try {
            index_.insert(key, created);
        } catch (...) {
            delete created;
            throw;
        }
        linkFirst(*created);
        if (index_.size() > capacity_) {
            auto* oldest = back_.previous;
            unlink(*oldest);
            index_.erase(oldest->key);
            delete oldest;
        }
    }

private:
    struct Entry {
        int key = 0;
        int value = 0;
        Entry* previous = nullptr;
        Entry* next = nullptr;
    };

    static void unlink(Entry& entry) {
        entry.previous->next = entry.next;
        entry.next->previous = entry.previous;
    }

    void linkFirst(Entry& entry) {
        entry.previous = &front_;
        entry.next = front_.next;
        front_.next->previous = &entry;
        front_.next = &entry;
    }

    std::size_t capacity_;
    Entry front_;
    Entry back_;
    ds::HashMap<int, Entry*> index_;
};

class LRUCache : public LRUCache1 {
public:
    using LRUCache1::LRUCache1;
};
