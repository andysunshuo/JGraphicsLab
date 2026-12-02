#pragma once

#include <cstddef>
#include <functional>
#include <memory>
#include <utility>

#include "Vector.h"

namespace jgl::ds
{
    // 黑色哨兵代替空指针。所有根到哨兵的路径包含相同数目的黑结点，
    // 红结点的孩子必须是黑色。插入和删除靠变色、旋转恢复这两条约束。
    template <typename T, typename Compare = std::less<T>>
    class RedBlackTree
    {
    private:
        enum Side { Left, Right };

        struct Link
        {
            Link* parent;
            Link* children[2];
            bool red;
        };

        struct Node : Link
        {
            Node(const T& item, Link* parent, Link* nil)
                : Link{parent, {nil, nil}, true}, value(item) {}

            T value;
        };

    public:
        using SizeType = std::size_t;

        RedBlackTree() = default;
        explicit RedBlackTree(Compare compare) : m_compare(std::move(compare)) {}
        ~RedBlackTree() { clear(); }
        RedBlackTree(const RedBlackTree&) = delete;
        RedBlackTree& operator=(const RedBlackTree&) = delete;

        bool insert(const T& value)
        {
            Link* parent = &m_nil;
            Link** position = &m_root;
            while (*position != &m_nil)
            {
                parent = *position;
                if (m_compare(value, valueOf(parent)))
                {
                    position = &parent->children[Left];
                }
                else if (m_compare(valueOf(parent), value))
                {
                    position = &parent->children[Right];
                }
                else
                {
                    return false;
                }
            }

            Link* node = new Node(value, parent, &m_nil);
            *position = node;
            fixInsert(node);
            ++m_size;
            return true;
        }

        bool erase(const T& value)
        {
            Link* removed = const_cast<Link*>(find(value));
            if (removed == &m_nil)
            {
                return false;
            }

            bool wasRed = removed->red;
            Link* replacement;
            if (removed->children[Left] == &m_nil)
            {
                replacement = removed->children[Right];
                transplant(removed, replacement);
            }
            else if (removed->children[Right] == &m_nil)
            {
                replacement = removed->children[Left];
                transplant(removed, replacement);
            }
            else
            {
                // 后继离开原位置，真正可能失去一个黑结点的是后继所在路径。
                Link* successor = minimum(removed->children[Right]);
                wasRed = successor->red;
                replacement = successor->children[Right];
                if (successor->parent == removed)
                {
                    replacement->parent = successor;
                }
                else
                {
                    transplant(successor, replacement);
                    successor->children[Right] = removed->children[Right];
                    successor->children[Right]->parent = successor;
                }

                transplant(removed, successor);
                successor->children[Left] = removed->children[Left];
                successor->children[Left]->parent = successor;
                successor->red = removed->red;
            }

            delete static_cast<Node*>(removed);
            --m_size;
            if (!wasRed)
            {
                fixErase(replacement);
            }
            m_nil.parent = &m_nil;
            return true;
        }

        [[nodiscard]] bool contains(const T& value) const { return find(value) != &m_nil; }
        // 比 value 严格靠后的第一个键。每次只向一棵子树走。
        [[nodiscard]] const T* nextAfter(const T& value) const
        {
            const Link* candidate = &m_nil;
            const Link* current = m_root;
            while (current != &m_nil)
            {
                if (m_compare(value, valueOf(current)))
                {
                    candidate = current;
                    current = current->children[Left];
                }
                else
                {
                    current = current->children[Right];
                }
            }
            return candidate == &m_nil ? nullptr : std::addressof(valueOf(candidate));
        }

        // 比 value 严格靠前的最后一个键。
        [[nodiscard]] const T* previousBefore(const T& value) const
        {
            const Link* candidate = &m_nil;
            const Link* current = m_root;
            while (current != &m_nil)
            {
                if (m_compare(valueOf(current), value))
                {
                    candidate = current;
                    current = current->children[Right];
                }
                else
                {
                    current = current->children[Left];
                }
            }
            return candidate == &m_nil ? nullptr : std::addressof(valueOf(candidate));
        }

        [[nodiscard]] SizeType size() const noexcept { return m_size; }
        [[nodiscard]] bool empty() const noexcept { return m_size == 0; }

        [[nodiscard]] Vector<T> inorder() const
        {
            Vector<T> values;
            values.reserve(m_size);
            appendInorder(m_root, values);
            return values;
        }

        void clear() noexcept
        {
            deleteSubtree(m_root);
            m_root = &m_nil;
            m_size = 0;
        }

    private:
        static Side opposite(Side side) noexcept { return side == Left ? Right : Left; }

        static Side sideOf(const Link* node) noexcept
        {
            return node == node->parent->children[Left] ? Left : Right;
        }

        static const T& valueOf(const Link* node) noexcept
        {
            return static_cast<const Node*>(node)->value;
        }

        const Link* find(const T& value) const
        {
            const Link* node = m_root;
            while (node != &m_nil)
            {
                if (m_compare(value, valueOf(node)))
                {
                    node = node->children[Left];
                }
                else if (m_compare(valueOf(node), value))
                {
                    node = node->children[Right];
                }
                else
                {
                    break;
                }
            }
            return node;
        }

        Link* minimum(Link* node) const noexcept
        {
            while (node->children[Left] != &m_nil)
            {
                node = node->children[Left];
            }
            return node;
        }

        void transplant(Link* previous, Link* replacement) noexcept
        {
            if (previous->parent == &m_nil)
            {
                m_root = replacement;
            }
            else
            {
                previous->parent->children[sideOf(previous)] = replacement;
            }
            replacement->parent = previous->parent;
        }

        // 提升 liftSide 方向的孩子。提升右孩子即左旋，提升左孩子即右旋。
        void rotate(Link* root, Side liftSide) noexcept
        {
            const Side innerSide = opposite(liftSide);
            Link* pivot = root->children[liftSide];
            Link* inner = pivot->children[innerSide];
            root->children[liftSide] = inner;
            if (inner != &m_nil)
            {
                inner->parent = root;
            }
            transplant(root, pivot);
            pivot->children[innerSide] = root;
            root->parent = pivot;
        }

        void fixInsert(Link* node) noexcept
        {
            while (node->parent->red)
            {
                Link* parent = node->parent;
                Link* grandparent = parent->parent;
                const Side parentSide = sideOf(parent);
                Link* uncle = grandparent->children[opposite(parentSide)];
                if (uncle->red)
                {
                    // 叔父为红时把红色向上推，继续检查祖父。
                    parent->red = false;
                    uncle->red = false;
                    grandparent->red = true;
                    node = grandparent;
                }
                else
                {
                    // 折线先转成直线，再以祖父为轴旋转。
                    if (sideOf(node) != parentSide)
                    {
                        rotate(parent, opposite(parentSide));
                        parent = node;
                    }
                    parent->red = false;
                    grandparent->red = true;
                    rotate(grandparent, parentSide);
                    break;
                }
            }
            m_root->red = false;
        }

        void fixErase(Link* node) noexcept
        {
            // 此时 node 的路径少一个黑结点。利用兄弟的颜色决定如何补齐。
            while (node != m_root && !node->red)
            {
                Link* parent = node->parent;
                const Side nearSide = sideOf(node);
                const Side farSide = opposite(nearSide);
                Link* sibling = parent->children[farSide];

                if (sibling->red)
                {
                    sibling->red = false;
                    parent->red = true;
                    rotate(parent, farSide);
                    sibling = parent->children[farSide];
                }

                if (!sibling->children[nearSide]->red && !sibling->children[farSide]->red)
                {
                    // 兄弟的两个孩子都是黑色，将不足向父结点传递。
                    sibling->red = true;
                    node = parent;
                    continue;
                }

                if (!sibling->children[farSide]->red)
                {
                    // 近侄为红时先转成远侄为红，再进入最后一步。
                    sibling->children[nearSide]->red = false;
                    sibling->red = true;
                    rotate(sibling, nearSide);
                    sibling = parent->children[farSide];
                }

                sibling->red = parent->red;
                parent->red = false;
                sibling->children[farSide]->red = false;
                rotate(parent, farSide);
                return;
            }
            node->red = false;
        }

        void appendInorder(const Link* node, Vector<T>& values) const
        {
            if (node != &m_nil)
            {
                appendInorder(node->children[Left], values);
                values.push_back(valueOf(node));
                appendInorder(node->children[Right], values);
            }
        }

        void deleteSubtree(Link* node) noexcept
        {
            if (node != &m_nil)
            {
                deleteSubtree(node->children[Left]);
                deleteSubtree(node->children[Right]);
                delete static_cast<Node*>(node);
            }
        }

        Compare m_compare{};
        Link m_nil{&m_nil, {&m_nil, &m_nil}, false};
        Link* m_root = &m_nil;
        SizeType m_size = 0;
    };
}
