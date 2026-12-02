#include "Core.h"

#include <functional>
#include <iostream>
#include <string>

namespace
{
    using namespace jgl::ds;

    template <typename Range>
    void printRange(const char* label, const Range& values)
    {
        std::cout << label;
        for (const auto& value : values)
        {
            std::cout << ' ' << value;
        }
        std::cout << '\n';
    }

    void demoLinearContainers()
    {
        const Array<int, 3> fixed{10, 20, 30};
        printRange("Array:", fixed);

        Vector<std::string> names{"Player", "Camera"};
        names.push_back(names.front()); // The value can refer to an element before growth.
        printRange("Vector:", names);

        String command = "Open";
        command += " Door";
        std::cout << "String slice: " << command.slice(5, 4).view() << '\n';

        SinglyLinkedList<int> path;
        path.push_back(1);
        path.push_back(2);
        path.push_back(3);
        path.reverse();
        printRange("Singly linked list after reverse:", path);

        DoublyLinkedList<int> selected;
        selected.push_back(10);
        selected.push_back(20);
        selected.push_back(30);
        selected.erase(selected.find(20));
        printRange("Doubly linked list after erase:", selected);

        Stack<std::string> undo;
        undo.push("Move");
        undo.push("Rotate");
        undo.pop();
        std::cout << "Stack top after pop: " << undo.top() << '\n';

        Queue<int> pending;
        pending.enqueue(101);
        pending.enqueue(102);
        pending.dequeue();
        std::cout << "Queue front after dequeue: " << pending.front() << '\n';

        Deque<int> window;
        window.push_back(5);
        window.push_front(2);
        std::cout << "Deque front/back: " << window.front() << ' ' << window.back() << '\n';
    }

    void demoHashAndHeap()
    {
        HashMap<std::string, int> inventory;
        inventory.insert("Potion", 3);
        ++inventory["Potion"];
        std::cout << "HashMap Potion count: " << inventory.at("Potion") << '\n';

        HashSet<int> visited;
        visited.insert(42);
        std::cout << "HashSet contains 42: " << visited.contains(42) << '\n';

        BinaryHeap<int> maximums;
        maximums.push(12);
        maximums.push(40);
        maximums.push(21);
        maximums.pop();
        std::cout << "Max-heap top after pop: " << maximums.top() << '\n';

        PriorityQueue<int, std::greater<int>> shortestFirst;
        shortestFirst.push(12);
        shortestFirst.push(4);
        shortestFirst.push(9);
        std::cout << "Min-priority queue top: " << shortestFirst.top() << '\n';
    }

    void demoTrees()
    {
        BinaryTree<int> scene;
        auto& root = scene.setRoot(10);
        scene.setLeft(root, 20);
        scene.setRight(root, 30);
        printRange("Binary tree level order:", scene.levelOrder());

        BinarySearchTree<int> lookup;
        AvlTree<int> avl;
        RedBlackTree<int> redBlack;
        for (int value = 1; value <= 7; ++value)
        {
            lookup.insert(value);
            avl.insert(value);
            redBlack.insert(value);
        }
        std::cout << "BST and AVL heights after sorted insertions: "
                  << lookup.height() << ' ' << avl.height() << '\n';
        avl.erase(4);
        redBlack.erase(4);
        printRange("AVL after erasing 4:", avl.inorder());
        printRange("Red-black tree after erasing 4:", redBlack.inorder());

        Trie commands;
        commands.insert("move");
        commands.insert("mount");
        std::cout << "Trie prefix 'mo', full word 'mo': "
                  << commands.startsWith("mo") << ' ' << commands.contains("mo") << '\n';
    }

    void demoGraphAndRanges()
    {
        Graph<int> roads;
        roads.addVertex(100);
        roads.addVertex(200);
        roads.addVertex(300);
        roads.addDirectedEdge(100, 200, 4.0f);
        roads.addDirectedEdge(100, 300, 9.0f);
        roads.addDirectedEdge(200, 300, 2.0f);
        printRange("Graph BFS from 100:", roads.bfs(100));
        printRange("Graph distances from 100:", roads.dijkstra(100));

        DisjointSet rooms(4);
        rooms.unite(0, 1);
        rooms.unite(1, 2);
        std::cout << "Disjoint set 0 connected to 2: " << rooms.connected(0, 2) << '\n';

        FenwickTree<int> frequencies(4);
        frequencies.add(0, 3);
        frequencies.add(2, 5);
        frequencies.add(2, 1);
        std::cout << "Fenwick sum [0, 3): " << frequencies.rangeSum(0, 3) << '\n';

        SegmentTree<int> scores{3, 1, 4, 2};
        scores.set(1, 5);
        std::cout << "Segment tree sum [0, 3): " << scores.rangeSum(0, 3) << '\n';
    }
}

int main()
{
    std::cout << std::boolalpha;
    demoLinearContainers();
    demoHashAndHeap();
    demoTrees();
    demoGraphAndRanges();
}
