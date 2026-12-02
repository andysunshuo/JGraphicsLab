#pragma once

// 学习重点：单链表的节点所有权与指针改向。
// 每个节点只保存 next，因此已知头节点时头插/头删为 O(1)，按值查找仍为 O(n)。
// 同时保存 head 和 tail 可让尾插为 O(1)，但删除尾节点仍需要找到它的前驱。
// reverse 的核心是在遍历过程中逐条反转 next，并保留尚未处理的后半段。
#include <cstddef>
#include <memory>
#include <stdexcept>
#include <type_traits>
#include <utility>

namespace jgl::ds
{
    template <typename T>
    class SinglyLinkedList
    {
    private:
        struct Node
        {
            T value;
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
            bool operator==(const BasicIterator& other) const { return m_node == other.m_node; }
            bool operator!=(const BasicIterator& other) const { return !(*this == other); }

        private:
            NodePointer m_node;
        };

        using Iterator = BasicIterator<false>;
        using ConstIterator = BasicIterator<true>;

        SinglyLinkedList() = default;
        ~SinglyLinkedList() { clear(); }

        SinglyLinkedList(const SinglyLinkedList& other)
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

        SinglyLinkedList(SinglyLinkedList&& other) noexcept
            : m_head(other.m_head), m_tail(other.m_tail), m_size(other.m_size)
        {
            other.m_head = nullptr;
            other.m_tail = nullptr;
            other.m_size = 0;
        }

        SinglyLinkedList& operator=(SinglyLinkedList other) noexcept
        {
            swap(other);
            return *this;
        }

        void swap(SinglyLinkedList& other) noexcept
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
            m_head = node;
            if (m_tail == nullptr)
            {
                m_tail = node;
            }
            ++m_size;
        }

        template <typename U>
        void emplaceBack(U&& value)
        {
            Node* node = new Node(std::forward<U>(value));
            if (m_tail == nullptr)
            {
                m_head = m_tail = node;
            }
            else
            {
                m_tail->next = node;
                m_tail = node;
            }
            ++m_size;
        }

        void pop_front()
        {
            requireNotEmpty();
            Node* removed = m_head;
            m_head = m_head->next;
            delete removed;
            --m_size;
            if (m_head == nullptr)
            {
                m_tail = nullptr;
            }
        }

        // 单链表无法向前走，因此遍历时必须同时保存 previous。
        bool remove(const T& value)
        {
            Node* previous = nullptr;
            Node* current = m_head;
            while (current != nullptr)
            {
                if (current->value == value)
                {
                    if (previous == nullptr)
                    {
                        m_head = current->next;
                    }
                    else
                    {
                        previous->next = current->next;
                    }
                    if (m_tail == current)
                    {
                        m_tail = previous;
                    }
                    delete current;
                    --m_size;
                    return true;
                }
                previous = current;
                current = current->next;
            }
            return false;
        }

        T& front() { requireNotEmpty(); return m_head->value; }
        const T& front() const { requireNotEmpty(); return m_head->value; }
        T& back() { requireNotEmpty(); return m_tail->value; }
        const T& back() const { requireNotEmpty(); return m_tail->value; }
        [[nodiscard]] bool contains(const T& value) const { return find(value) != end(); }
        [[nodiscard]] SizeType size() const noexcept { return m_size; }
        [[nodiscard]] bool empty() const noexcept { return m_size == 0; }
        Iterator begin() noexcept { return Iterator(m_head); }
        Iterator end() noexcept { return Iterator(nullptr); }
        ConstIterator begin() const noexcept { return ConstIterator(m_head); }
        ConstIterator end() const noexcept { return ConstIterator(nullptr); }

        // next 保存未处理后半段，current->next 改指 previous，最后交换头尾角色。
        void reverse() noexcept
        {
            Node* previous = nullptr;
            Node* current = m_head;
            m_tail = m_head;
            while (current != nullptr)
            {
                Node* next = current->next;
                current->next = previous;
                previous = current;
                current = next;
            }
            m_head = previous;
        }

        Iterator find(const T& value)
        {
            return Iterator(const_cast<Node*>(findNode(value)));
        }

        ConstIterator find(const T& value) const
        {
            return ConstIterator(findNode(value));
        }

        // 删除当前节点前先保存 next，避免释放后继续读取该节点。
        void clear() noexcept
        {
            while (m_head != nullptr)
            {
                Node* next = m_head->next;
                delete m_head;
                m_head = next;
            }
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
                throw std::out_of_range("jgl::ds::SinglyLinkedList is empty");
            }
        }

        Node* m_head = nullptr;
        Node* m_tail = nullptr;
        SizeType m_size = 0;
    };
}
