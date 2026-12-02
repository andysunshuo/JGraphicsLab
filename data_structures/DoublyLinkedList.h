#pragma once

// 学习重点：双链表的双向连接。
// 每个节点同时保存 previous 和 next，增加了内存成本，却允许从已知节点 O(1) 删除。
// 插入或删除时必须同时修复两个方向；head->previous 与 tail->next 始终为空。
// 按值查找仍然需要线性遍历，复杂度为 O(n)。
#include <cstddef>
#include <memory>
#include <stdexcept>
#include <type_traits>
#include <utility>

namespace jgl::ds
{
    template <typename T>
    class DoublyLinkedList
    {
    private:
        struct Node
        {
            T value;
            Node* previous = nullptr;
            Node* next = nullptr;
            template <typename U>
            explicit Node(U&& newValue) : value(std::forward<U>(newValue)) {}
        };

    public:
        using SizeType = std::size_t;

        template <bool IsConst>
        class BasicIterator
        {
        public:
            using NodePointer = std::conditional_t<IsConst, const Node*, Node*>;

            explicit BasicIterator(NodePointer node = nullptr) : m_node(node) {}
            std::conditional_t<IsConst, const T&, T&> operator*() const { return m_node->value; }
            std::conditional_t<IsConst, const T*, T*> operator->() const { return std::addressof(m_node->value); }
            BasicIterator& operator++() { m_node = m_node->next; return *this; }
            BasicIterator& operator--() { m_node = m_node->previous; return *this; }
            bool operator==(const BasicIterator& other) const { return m_node == other.m_node; }
            bool operator!=(const BasicIterator& other) const { return !(*this == other); }

        private:
            friend class DoublyLinkedList;
            NodePointer m_node;
        };

        using Iterator = BasicIterator<false>;
        using ConstIterator = BasicIterator<true>;

        DoublyLinkedList() = default;
        ~DoublyLinkedList() { clear(); }

        DoublyLinkedList(const DoublyLinkedList& other)
        {
            try
            {
                for (const T& value : other)
                {
                    push_back(value);
                }
            }
            catch (...)
            {
                clear();
                throw;
            }
        }

        DoublyLinkedList(DoublyLinkedList&& other) noexcept
            : m_head(other.m_head), m_tail(other.m_tail), m_size(other.m_size)
        {
            other.m_head = nullptr;
            other.m_tail = nullptr;
            other.m_size = 0;
        }

        DoublyLinkedList& operator=(DoublyLinkedList other) noexcept
        {
            swap(other);
            return *this;
        }

        void swap(DoublyLinkedList& other) noexcept
        {
            using std::swap;
            swap(m_head, other.m_head);
            swap(m_tail, other.m_tail);
            swap(m_size, other.m_size);
        }

        void push_front(const T& value) { emplaceFront(value); }
        void push_front(T&& value) { emplaceFront(std::move(value)); }
        void push_back(const T& value) { emplaceBack(value); }
        void push_back(T&& value) { emplaceBack(std::move(value)); }

        template <typename U>
        void emplaceFront(U&& value)
        {
            Node* node = new Node(std::forward<U>(value));
            node->next = m_head;
            if (m_head != nullptr)
            {
                m_head->previous = node;
            }
            else
            {
                m_tail = node;
            }
            m_head = node;
            ++m_size;
        }

        template <typename U>
        void emplaceBack(U&& value)
        {
            Node* node = new Node(std::forward<U>(value));
            node->previous = m_tail;
            if (m_tail != nullptr)
            {
                m_tail->next = node;
            }
            else
            {
                m_head = node;
            }
            m_tail = node;
            ++m_size;
        }

        void pop_front()
        {
            requireNotEmpty();
            erase(Iterator(m_head));
        }

        void pop_back()
        {
            requireNotEmpty();
            erase(Iterator(m_tail));
        }

        // 删除前先让前驱和后继跨过目标节点；端点情况同时更新 head/tail。
        Iterator erase(Iterator position)
        {
            Node* node = position.m_node;
            if (node == nullptr)
            {
                throw std::out_of_range("Cannot erase end iterator");
            }

            Node* next = node->next;
            if (node->previous != nullptr)
            {
                node->previous->next = node->next;
            }
            else
            {
                m_head = node->next;
            }
            if (node->next != nullptr)
            {
                node->next->previous = node->previous;
            }
            else
            {
                m_tail = node->previous;
            }
            delete node;
            --m_size;
            return Iterator(next);
        }

        // 把已有节点移到链表首部。迭代器仍指向同一个节点。
        void moveToFront(Iterator position)
        {
            Node* node = position.m_node;
            if (node == nullptr)
            {
                throw std::out_of_range("Cannot move end iterator");
            }
            if (node == m_head)
            {
                return;
            }

            node->previous->next = node->next;
            if (node->next)
            {
                node->next->previous = node->previous;
            }
            else
            {
                m_tail = node->previous;
            }
            node->previous = nullptr;
            node->next = m_head;
            m_head->previous = node;
            m_head = node;
        }

        bool remove(const T& value)
        {
            Iterator position = find(value);
            if (position == end())
            {
                return false;
            }
            erase(position);
            return true;
        }

        T& front() { requireNotEmpty(); return m_head->value; }
        const T& front() const { requireNotEmpty(); return m_head->value; }
        T& back() { requireNotEmpty(); return m_tail->value; }
        const T& back() const { requireNotEmpty(); return m_tail->value; }
        [[nodiscard]] SizeType size() const noexcept { return m_size; }
        [[nodiscard]] bool empty() const noexcept { return m_size == 0; }
        Iterator begin() noexcept { return Iterator(m_head); }
        Iterator end() noexcept { return Iterator(nullptr); }
        ConstIterator begin() const noexcept { return ConstIterator(m_head); }
        ConstIterator end() const noexcept { return ConstIterator(nullptr); }

        Iterator find(const T& value)
        {
            return Iterator(const_cast<Node*>(findNode(value)));
        }

        ConstIterator find(const T& value) const
        {
            return ConstIterator(findNode(value));
        }

        void clear() noexcept
        {
            Node* node = m_head;
            while (node != nullptr)
            {
                Node* next = node->next;
                delete node;
                node = next;
            }
            m_head = nullptr;
            m_tail = nullptr;
            m_size = 0;
        }

    private:

        const Node* findNode(const T& value) const
        {
            for (const Node* node = m_head; node != nullptr; node = node->next)
            {
                if (node->value == value)
                {
                    return node;
                }
            }
            return nullptr;
        }
        void requireNotEmpty() const
        {
            if (empty())
            {
                throw std::out_of_range("jgl::ds::DoublyLinkedList is empty");
            }
        }

        Node* m_head = nullptr;
        Node* m_tail = nullptr;
        SizeType m_size = 0;
    };
}
