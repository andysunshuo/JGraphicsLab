
#include <iostream>
#include <vector>

class ChainingHashTable
{
  private:
    struct Node
    {
        int key;
        Node *next;

        Node(int value) : key(value), next(nullptr)
        {
        }
    };

    std::vector<Node *> buckets;

    int Hash(int key) const
    {
        int index = key % static_cast<int>(buckets.size());

        // Handle negative keys.
        if (index < 0)
            index += static_cast<int>(buckets.size());

        return index;
    }

  public:
    explicit ChainingHashTable(int capacity) : buckets(capacity, nullptr)
    {
    }

    // Disable copying to avoid double deletion.
    ChainingHashTable(const ChainingHashTable &) = delete;
    ChainingHashTable &operator=(const ChainingHashTable &) = delete;

    ~ChainingHashTable()
    {
        for (Node *head : buckets)
        {
            while (head != nullptr)
            {
                Node *next = head->next;
                delete head;
                head = next;
            }
        }
    }

    void Insert(int key)
    {
        int index = Hash(key);

        Node *current = buckets[index];

        // Avoid duplicate keys.
        while (current != nullptr)
        {
            if (current->key == key)
                return;

            current = current->next;
        }

        // Insert at the head.
        Node *node = new Node(key);
        node->next = buckets[index];
        buckets[index] = node;
    }

    bool Contains(int key) const
    {
        int index = Hash(key);

        Node *current = buckets[index];

        while (current != nullptr)
        {
            if (current->key == key)
                return true;

            current = current->next;
        }

        return false;
    }

    bool Remove(int key)
    {
        int index = Hash(key);

        Node *current = buckets[index];
        Node *previous = nullptr;

        while (current != nullptr)
        {
            if (current->key == key)
            {
                if (previous == nullptr)
                {
                    buckets[index] = current->next;
                }
                else
                {
                    previous->next = current->next;
                }

                delete current;
                return true;
            }

            previous = current;
            current = current->next;
        }

        return false;
    }
};

int main()
{
    ChainingHashTable table(5);

    table.Insert(12);
    table.Insert(22);
    table.Insert(32);

    std::cout << table.Contains(22) << '\n';

    table.Remove(22);

    std::cout << table.Contains(22) << '\n';
}
