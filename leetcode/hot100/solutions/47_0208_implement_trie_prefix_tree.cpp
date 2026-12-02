// 208. 实现 Trie (前缀树)
// https://leetcode.cn/problems/implement-trie-prefix-tree/

#include <cstddef>

#include "../../../data_structures/Array.h"
#include "../../../data_structures/String.h"
#include "../../../data_structures/Trie.h"
#include "../../../data_structures/Vector.h"

namespace ds = jgl::ds;

// 每个字母直接索引 26 个分支之一。节点用 Vector 集中存放，通过下标引用。
class Trie1 {
public:
    Trie1() { nodes_.emplace_back(); }

    void insert(const ds::String& word) {
        std::size_t node = 0;
        for (char letter : word) {
            const int index = letter - 'a';
            if (!nodes_[node].children[index]) {
                const std::size_t child = nodes_.size();
                nodes_.emplace_back();
                nodes_[node].children[index] = child;
            }
            node = nodes_[node].children[index];
        }
        nodes_[node].terminal = true;
    }

    bool search(const ds::String& word) const {
        const auto* node = find(word);
        return node && node->terminal;
    }

    bool startsWith(const ds::String& prefix) const { return find(prefix) != nullptr; }

private:
    struct Entry {
        ds::Array<std::size_t, 26> children{};
        bool terminal = false;
    };

    const Entry* find(const ds::String& text) const {
        std::size_t node = 0;
        for (char letter : text) {
            node = nodes_[node].children[letter - 'a'];
            if (!node) return nullptr;
        }
        return &nodes_[node];
    }

    ds::Vector<Entry> nodes_;
};

// 分支稀疏时，直接复用仓库中借助 HashMap 保存边的 Trie。
class Trie2 {
public:
    void insert(const ds::String& word) { words_.insert(word.view()); }
    bool search(const ds::String& word) const { return words_.contains(word.view()); }
    bool startsWith(const ds::String& prefix) const { return words_.startsWith(prefix.view()); }

private:
    ds::Trie words_;
};

class Trie : public Trie1 {};
