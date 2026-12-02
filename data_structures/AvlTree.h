#pragma once

#include <algorithm>
#include <cstddef>
#include <functional>
#include <memory>
#include <utility>

#include "Vector.h"

namespace jgl::ds
{
    // 结点保存子树高度。每次修改后沿路径回溯，修复失衡的子树。
    template <typename T, typename Compare = std::less<T>>
    class AvlTree
    {
    private:
        struct Node;
        using Link = std::unique_ptr<Node>;

        struct Node
        {
            explicit Node(const T& item) : value(item) {}

            T value;
            Link left;
            Link right;
            int height = 1;
        };

    public:
        using SizeType = std::size_t;

        AvlTree() = default;
        explicit AvlTree(Compare compare) : m_compare(std::move(compare)) {}
        AvlTree(const AvlTree&) = delete;
        AvlTree& operator=(const AvlTree&) = delete;

        bool insert(const T& value)
        {
            if (!insertNode(m_root, value))
            {
                return false;
            }
            ++m_size;
            return true;
        }

        bool erase(const T& value)
        {
            if (!eraseNode(m_root, value))
            {
                return false;
            }
            --m_size;
            return true;
        }

        [[nodiscard]] bool contains(const T& value) const
        {
            const Node* node = m_root.get();
            while (node)
            {
                if (m_compare(value, node->value))
                {
                    node = node->left.get();
                }
                else if (m_compare(node->value, value))
                {
                    node = node->right.get();
                }
                else
                {
                    return true;
                }
            }
            return false;
        }

        [[nodiscard]] SizeType size() const noexcept { return m_size; }
        [[nodiscard]] bool empty() const noexcept { return m_size == 0; }
        [[nodiscard]] int height() const noexcept { return nodeHeight(m_root); }

        [[nodiscard]] Vector<T> inorder() const
        {
            Vector<T> values;
            values.reserve(m_size);
            appendInorder(m_root.get(), values);
            return values;
        }

        void clear() noexcept
        {
            m_root.reset();
            m_size = 0;
        }

    private:
        static int nodeHeight(const Link& node) noexcept { return node ? node->height : 0; }

        static int balance(const Node& node) noexcept
        {
            return nodeHeight(node.left) - nodeHeight(node.right);
        }

        static void updateHeight(Node& node) noexcept
        {
            node.height = 1 + (std::max)(nodeHeight(node.left), nodeHeight(node.right));
        }

        static void rotateLeft(Link& root) noexcept
        {
            Link pivot = std::move(root->right);
            root->right = std::move(pivot->left);
            updateHeight(*root);
            pivot->left = std::move(root);
            updateHeight(*pivot);
            root = std::move(pivot);
        }

        static void rotateRight(Link& root) noexcept
        {
            Link pivot = std::move(root->left);
            root->left = std::move(pivot->right);
            updateHeight(*root);
            pivot->right = std::move(root);
            updateHeight(*pivot);
            root = std::move(pivot);
        }

        static void rebalance(Link& root) noexcept
        {
            if (!root)
            {
                return;
            }
            updateHeight(*root);
            const int difference = balance(*root);
            if (difference > 1)
            {
                if (balance(*root->left) < 0)
                {
                    rotateLeft(root->left);
                }
                rotateRight(root);
            }
            else if (difference < -1)
            {
                if (balance(*root->right) > 0)
                {
                    rotateRight(root->right);
                }
                rotateLeft(root);
            }
        }

        bool insertNode(Link& node, const T& value)
        {
            if (!node)
            {
                node = std::make_unique<Node>(value);
                return true;
            }

            bool inserted;
            if (m_compare(value, node->value))
            {
                inserted = insertNode(node->left, value);
            }
            else if (m_compare(node->value, value))
            {
                inserted = insertNode(node->right, value);
            }
            else
            {
                return false;
            }
            if (inserted)
            {
                rebalance(node);
            }
            return inserted;
        }

        bool eraseNode(Link& node, const T& value)
        {
            if (!node)
            {
                return false;
            }

            bool erased = true;
            if (m_compare(value, node->value))
            {
                erased = eraseNode(node->left, value);
            }
            else if (m_compare(node->value, value))
            {
                erased = eraseNode(node->right, value);
            }
            else
            {
                Link removed = std::move(node);
                if (!removed->left)
                {
                    node = std::move(removed->right);
                }
                else if (!removed->right)
                {
                    node = std::move(removed->left);
                }
                else
                {
                    Link successor = detachMin(removed->right);
                    successor->left = std::move(removed->left);
                    successor->right = std::move(removed->right);
                    node = std::move(successor);
                }
            }
            if (erased)
            {
                rebalance(node);
            }
            return erased;
        }

        static Link detachMin(Link& root) noexcept
        {
            if (!root->left)
            {
                Link minimum = std::move(root);
                root = std::move(minimum->right);
                return minimum;
            }
            Link minimum = detachMin(root->left);
            rebalance(root);
            return minimum;
        }

        static void appendInorder(const Node* node, Vector<T>& values)
        {
            if (node)
            {
                appendInorder(node->left.get(), values);
                values.push_back(node->value);
                appendInorder(node->right.get(), values);
            }
        }

        Compare m_compare{};
        Link m_root;
        SizeType m_size = 0;
    };
}
