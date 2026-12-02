#pragma once

// 学习重点：没有大小顺序约束的普通二叉树。
// unique_ptr 表达父节点对子树的唯一所有权，释放根节点会递归释放所有后代。
// 前序为根-左-右，中序为左-根-右，后序为左-右-根；层序遍历使用队列。
// 替换某棵子树时，size 必须先减去旧子树的节点总数。
#include <algorithm>
#include <cstddef>
#include <memory>
#include <utility>

#include "Queue.h"
#include "Vector.h"

namespace jgl::ds
{
    template <typename T>
    class BinaryTree
    {
    public:
        struct Node
        {
            T value;
            std::unique_ptr<Node> left;
            std::unique_ptr<Node> right;

            template <typename U>
            explicit Node(U&& newValue) : value(std::forward<U>(newValue)) {}
        };

        BinaryTree() = default;
        BinaryTree(const BinaryTree& other) : m_root(clone(other.m_root.get())), m_size(other.m_size) {}
        BinaryTree(BinaryTree&& other) noexcept
            : m_root(std::move(other.m_root)), m_size(std::exchange(other.m_size, 0)) {}

        BinaryTree& operator=(const BinaryTree& other)
        {
            if (this != &other)
            {
                BinaryTree copy(other);
                swap(copy);
            }
            return *this;
        }

        BinaryTree& operator=(BinaryTree&& other) noexcept
        {
            if (this != &other)
            {
                m_root = std::move(other.m_root);
                m_size = std::exchange(other.m_size, 0);
            }
            return *this;
        }


        void swap(BinaryTree& other) noexcept
        {
            m_root.swap(other.m_root);
            std::swap(m_size, other.m_size);
        }

        Node& setRoot(const T& value)
        {
            auto replacement = std::make_unique<Node>(value);
            m_root = std::move(replacement);
            m_size = 1;
            return *m_root;
        }

        Node& setLeft(Node& parent, const T& value)
        {
            auto replacement = std::make_unique<Node>(value);
            m_size -= nodeSize(parent.left.get());
            parent.left = std::move(replacement);
            ++m_size;
            return *parent.left;
        }

        Node& setRight(Node& parent, const T& value)
        {
            auto replacement = std::make_unique<Node>(value);
            m_size -= nodeSize(parent.right.get());
            parent.right = std::move(replacement);
            ++m_size;
            return *parent.right;
        }

        [[nodiscard]] Node* root() noexcept { return m_root.get(); }
        [[nodiscard]] const Node* root() const noexcept { return m_root.get(); }
        [[nodiscard]] std::size_t size() const noexcept { return m_size; }
        [[nodiscard]] bool empty() const noexcept { return m_root == nullptr; }
        [[nodiscard]] std::size_t height() const noexcept { return nodeHeight(m_root.get()); }

        [[nodiscard]] Vector<T> preorder() const
        {
            Vector<T> output;
            preorderNode(m_root.get(), output);
            return output;
        }

        [[nodiscard]] Vector<T> inorder() const
        {
            Vector<T> output;
            inorderNode(m_root.get(), output);
            return output;
        }

        [[nodiscard]] Vector<T> postorder() const
        {
            Vector<T> output;
            postorderNode(m_root.get(), output);
            return output;
        }

        // 层序遍历使用队列，保证先访问同层较早入队的节点。
        [[nodiscard]] Vector<T> levelOrder() const
        {
            Vector<T> output;
            if (m_root == nullptr)
            {
                return output;
            }

            Queue<const Node*> queue;
            queue.enqueue(m_root.get());
            while (!queue.empty())
            {
                const Node* node = queue.front();
                queue.dequeue();
                output.push_back(node->value);
                if (node->left != nullptr) queue.enqueue(node->left.get());
                if (node->right != nullptr) queue.enqueue(node->right.get());
            }
            return output;
        }

        void clear() noexcept
        {
            m_root.reset();
            m_size = 0;
        }

    private:
        // 递归深拷贝左右子树，空指针是递归终止条件。
        static std::unique_ptr<Node> clone(const Node* node)
        {
            if (node == nullptr)
            {
                return nullptr;
            }
            auto copy = std::make_unique<Node>(node->value);
            copy->left = clone(node->left.get());
            copy->right = clone(node->right.get());
            return copy;
        }

        static std::size_t nodeHeight(const Node* node) noexcept
        {
            return node == nullptr ? 0 : 1 + (std::max)(nodeHeight(node->left.get()), nodeHeight(node->right.get()));
        }

        static std::size_t nodeSize(const Node* node) noexcept
        {
            return node == nullptr ? 0 : 1 + nodeSize(node->left.get()) + nodeSize(node->right.get());
        }

        static void preorderNode(const Node* node, Vector<T>& output)
        {
            if (node == nullptr) return;
            output.push_back(node->value);
            preorderNode(node->left.get(), output);
            preorderNode(node->right.get(), output);
        }

        static void inorderNode(const Node* node, Vector<T>& output)
        {
            if (node == nullptr) return;
            inorderNode(node->left.get(), output);
            output.push_back(node->value);
            inorderNode(node->right.get(), output);
        }

        static void postorderNode(const Node* node, Vector<T>& output)
        {
            if (node == nullptr) return;
            postorderNode(node->left.get(), output);
            postorderNode(node->right.get(), output);
            output.push_back(node->value);
        }

        std::unique_ptr<Node> m_root;
        std::size_t m_size = 0;
    };
}
