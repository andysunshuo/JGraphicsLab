#pragma once

// 学习重点：二叉搜索树（BST）的有序不变量。
// 左子树中的值小于根，右子树中的值大于根，因此中序遍历得到升序结果。
// 平均查找/插入/删除为 O(log n)，但本实现不自动平衡，最坏会退化成 O(n) 链表。
// 删除分三种情况：无孩子、一个孩子、两个孩子；两个孩子时使用右子树最小后继。
#include <algorithm>
#include <cstddef>
#include <functional>
#include <type_traits>
#include <utility>

#include "Vector.h"

namespace jgl::ds
{
    template <typename T, typename Compare = std::less<T>>
    class BinarySearchTree
    {
    private:
        struct Node
        {
            T value;
            Node* left = nullptr;
            Node* right = nullptr;
            explicit Node(const T& newValue) : value(newValue) {}
        };

    public:
        using SizeType = std::size_t;

        BinarySearchTree() = default;
        ~BinarySearchTree() { clear(); }

        BinarySearchTree(const BinarySearchTree& other)
            : m_compare(other.m_compare), m_root(clone(other.m_root)), m_size(other.m_size) {}

        BinarySearchTree(BinarySearchTree&& other) noexcept(std::is_nothrow_move_constructible_v<Compare>)
            : m_compare(std::move(other.m_compare)), m_root(std::exchange(other.m_root, nullptr)),
              m_size(std::exchange(other.m_size, 0)) {}

        BinarySearchTree& operator=(BinarySearchTree other)
        {
            swap(other);
            return *this;
        }

        void swap(BinarySearchTree& other) noexcept
        {
            static_assert(std::is_nothrow_swappable_v<Compare>,
                "BinarySearchTree ownership transfer requires a nonthrowing comparator swap");
            using std::swap;
            swap(m_root, other.m_root);
            swap(m_size, other.m_size);
            swap(m_compare, other.m_compare);
        }

        // Node** 指向“下一条应该跟随或替换的链接”，无需额外保存父节点。
        bool insert(const T& value)
        {
            Node** link = &m_root;
            while (*link != nullptr)
            {
                if (equivalent(value, (*link)->value))
                {
                    return false;
                }
                link = m_compare(value, (*link)->value) ? &(*link)->left : &(*link)->right;
            }
            *link = new Node(value);
            ++m_size;
            return true;
        }

        [[nodiscard]] bool contains(const T& value) const
        {
            const Node* node = m_root;
            while (node != nullptr)
            {
                if (equivalent(value, node->value))
                {
                    return true;
                }
                node = m_compare(value, node->value) ? node->left : node->right;
            }
            return false;
        }

        bool erase(const T& value)
        {
            bool erased = false;
            m_root = eraseNode(m_root, value, erased);
            if (erased)
            {
                --m_size;
            }
            return erased;
        }

        [[nodiscard]] Vector<T> inorder() const
        {
            Vector<T> output;
            output.reserve(m_size);
            inorderNode(m_root, output);
            return output;
        }

        [[nodiscard]] SizeType height() const noexcept { return nodeHeight(m_root); }
        [[nodiscard]] SizeType size() const noexcept { return m_size; }
        [[nodiscard]] bool empty() const noexcept { return m_size == 0; }

        void clear() noexcept
        {
            destroy(m_root);
            m_root = nullptr;
            m_size = 0;
        }

    private:
        [[nodiscard]] bool equivalent(const T& first, const T& second) const
        {
            return !m_compare(first, second) && !m_compare(second, first);
        }

        // 递归返回新的子树根，父节点用返回值修复自己的 child 指针。
        Node* eraseNode(Node* node, const T& value, bool& erased)
        {
            if (node == nullptr)
            {
                return nullptr;
            }
            if (m_compare(value, node->value))
            {
                node->left = eraseNode(node->left, value, erased);
            }
            else if (m_compare(node->value, value))
            {
                node->right = eraseNode(node->right, value, erased);
            }
            else
            {
                erased = true;

                if (node->left == nullptr)
                {
                    Node* right = node->right;
                    delete node;
                    return right;
                }
                if (node->right == nullptr)
                {
                    Node* left = node->left;
                    delete node;
                    return left;
                }

                // 两个孩子时选择右子树最小值，它是保持有序性的中序后继。
                Node** successorLink = &node->right;
                while ((*successorLink)->left != nullptr)
                {
                    successorLink = &(*successorLink)->left;
                }
                // 摘出后继后复用节点本身，保留后继原来的右子树。
                Node* successor = *successorLink;
                *successorLink = successor->right;
                successor->left = node->left;
                successor->right = node->right;
                delete node;
                return successor;
            }
            return node;
        }

        static Node* clone(const Node* node)
        {
            if (node == nullptr)
            {
                return nullptr;
            }
            Node* copy = new Node(node->value);
            try
            {
                copy->left = clone(node->left);
                copy->right = clone(node->right);
            }
            catch (...)
            {
                destroy(copy);
                throw;
            }
            return copy;
        }

        static void destroy(Node* node) noexcept
        {
            if (node == nullptr)
            {
                return;
            }
            destroy(node->left);
            destroy(node->right);
            delete node;
        }

        static void inorderNode(const Node* node, Vector<T>& output)
        {
            if (node == nullptr)
            {
                return;
            }
            inorderNode(node->left, output);
            output.push_back(node->value);
            inorderNode(node->right, output);
        }

        static SizeType nodeHeight(const Node* node) noexcept
        {
            return node == nullptr ? 0 : (std::max)(nodeHeight(node->left), nodeHeight(node->right)) + 1;
        }

        Compare m_compare{};
        Node* m_root = nullptr;
        SizeType m_size = 0;
    };
}
