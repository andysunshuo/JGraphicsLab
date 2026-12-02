#pragma once

// 学习重点：字符 Trie（前缀树）。
// 从根到某节点的路径表示一个前缀，共同前缀只存一次；长度为 L 的查询成本为 O(L)。
// isWord 用于区分“完整单词”和“仅仅是其他单词的前缀”。
// children 保存非拥有型裸指针，因此销毁时必须先递归释放孩子再释放父节点。
#include <cstddef>
#include <memory>
#include <string_view>

#include "HashMap.h"

namespace jgl::ds
{
    class Trie
    {
    private:
        struct Node
        {
            HashMap<char, Node*> children;
            bool isWord = false;
        };

    public:
        Trie() : m_root(new Node()) {}
        ~Trie() { destroy(m_root); }
        Trie(const Trie&) = delete;
        Trie& operator=(const Trie&) = delete;

        // 沿字符路径前进，不存在的边才创建新节点。
        void insert(std::string_view word)
        {
            Node* node = m_root;
            for (char character : word)
            {
                if (!node->children.contains(character))
                {
                    auto child = std::make_unique<Node>();
                    Node* childPointer = child.get();
                    node->children.insert(character, childPointer);
                    child.release();
                }
                node = node->children.at(character);
            }
            if (!node->isWord)
            {
                node->isWord = true;
                ++m_wordCount;
            }
        }

        [[nodiscard]] bool contains(std::string_view word) const
        {
            const Node* node = findNode(word);
            return node != nullptr && node->isWord;
        }

        [[nodiscard]] bool startsWith(std::string_view prefix) const
        {
            return findNode(prefix) != nullptr;
        }

        [[nodiscard]] std::size_t size() const noexcept { return m_wordCount; }
        [[nodiscard]] bool empty() const noexcept { return m_wordCount == 0; }

        void clear()
        {
            Node* newRoot = new Node();
            Node* oldRoot = m_root;
            m_root = newRoot;
            m_wordCount = 0;
            destroy(oldRoot);
        }

    private:
        [[nodiscard]] const Node* findNode(std::string_view text) const
        {
            const Node* node = m_root;
            for (char character : text)
            {
                if (!node->children.contains(character))
                {
                    return nullptr;
                }
                node = node->children.at(character);
            }
            return node;
        }

        // children 中是裸指针，必须先递归释放孩子，再释放父节点。
        static void destroy(Node* node) noexcept
        {
            if (node == nullptr)
            {
                return;
            }

            node->children.forEach([](char, Node* child) { destroy(child); });
            delete node;
        }

        Node* m_root;
        std::size_t m_wordCount = 0;
    };
}
