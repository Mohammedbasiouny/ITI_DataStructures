#include <iostream>
#include <stdexcept>
#include <utility>
using namespace std;

class DoublyLinkedList {
private:
    struct Node {
        int value;
        Node* previous;
        Node* following;
        explicit Node(int val, Node* prevPtr = nullptr, Node* nextPtr = nullptr)
            : value(val), previous(prevPtr), following(nextPtr) {}
    };

    Node* first = nullptr;
    Node* last = nullptr;
    int nodeCount = 0;        // last index is nodeCount - 1

    // First node holding value, or nullptr
    Node* getNodeUsingData(int value) const {
        Node* walker = first;
        while (walker != nullptr && walker->value != value)
            walker = walker->following;
        return walker;
    }

    // Node at a zero-based index, walking from the nearer end
    Node* getNodeUsingIndex(int position) const {
        if (position < 0 || position >= nodeCount)
            throw out_of_range("Index out of range");

        Node* walker;
        if (position < nodeCount / 2) {
            walker = first;
            for (int step = 0; step < position; ++step) walker = walker->following;
        } else {
            walker = last;
            for (int step = nodeCount - 1; step > position; --step) walker = walker->previous;
        }
        return walker;
    }

public:
    DoublyLinkedList() = default;

    // Deep copy; delegating ensures cleanup if add() throws
    DoublyLinkedList(const DoublyLinkedList& source) : DoublyLinkedList() {
        for (Node* it = source.first; it != nullptr; it = it->following)
            add(it->value);
    }

    // Copy-and-swap: 'source' is already a deep copy
    DoublyLinkedList& operator=(DoublyLinkedList source) {
        swap(first, source.first);
        swap(last, source.last);
        swap(nodeCount, source.nodeCount);
        return *this;
    }

    ~DoublyLinkedList() {
        while (first != nullptr) {
            Node* nextNode = first->following;
            delete first;
            first = nextNode;
        }
    }

    // Append to the end
    void add(int value) {
        Node* newNode = new Node(value, last);
        if (last == nullptr) first = newNode;
        else last->following = newNode;
        last = newNode;
        ++nodeCount;
    }

    void display() const {
        for (Node* walker = first; walker != nullptr; walker = walker->following)
            cout << walker->value << " <-> ";
        cout << "NULL\n";
    }

    // Walks the previous pointers from the last node
    void displayReverse() const {
        for (Node* walker = last; walker != nullptr; walker = walker->previous)
            cout << walker->value << " <-> ";
        cout << "NULL\n";
    }

    bool SearchNodeByData(int value) const {
        return getNodeUsingData(value) != nullptr;
    }

    // Removes the first match; returns false if not found
    bool removeNode(int value) {
        Node* found = getNodeUsingData(value);
        if (found == nullptr) return false;

        if (found->previous == nullptr) first = found->following;
        else found->previous->following = found->following;

        if (found->following == nullptr) last = found->previous;
        else found->following->previous = found->previous;

        delete found;
        --nodeCount;
        return true;
    }

    // 1- Insert node after given node
    void InsertAfter(int value, int afterValue) {
        Node* found = getNodeUsingData(afterValue);
        if (found == nullptr) {
            cout << afterValue << " not found\n";
            return;
        }
        Node* newNode = new Node(value, found, found->following);
        if (found->following == nullptr) last = newNode;
        else found->following->previous = newNode;
        found->following = newNode;
        ++nodeCount;
    }

    // 2- Insert node before given node
    void InsertBefore(int value, int beforeValue) {
        Node* found = getNodeUsingData(beforeValue);
        if (found == nullptr) {
            cout << beforeValue << " not found\n";
            return;
        }
        Node* newNode = new Node(value, found->previous, found);
        if (found->previous == nullptr) first = newNode;
        else found->previous->following = newNode;
        found->previous = newNode;
        ++nodeCount;
    }

    // 3- Number of nodes
    int GetCount() const {
        return nodeCount;
    }

    // 4.a- Data at index
    int GetDataByIndex(int position) const {
        return getNodeUsingIndex(position)->value;
    }

    // 4.b- list[i] (read and write)
    int& operator[](int position) {
        return getNodeUsingIndex(position)->value;
    }

    // list[i] on a const list (read only)
    const int& operator[](int position) const {
        return getNodeUsingIndex(position)->value;
    }
};

int main() {
    DoublyLinkedList numbers;
    numbers.add(10);
    numbers.add(20);
    numbers.add(30);
    numbers.display();

    numbers.InsertAfter(25, 20);
    numbers.InsertAfter(40, 30);   // after last
    numbers.InsertBefore(5, 10);   // before first
    numbers.InsertBefore(15, 20);
    numbers.display();

    cout << "Count: " << numbers.GetCount() << '\n';
    cout << "GetDataByIndex(0): " << numbers.GetDataByIndex(0) << '\n';
    cout << "GetDataByIndex(2): " << numbers.GetDataByIndex(2) << '\n';
    cout << "mylist[1]: " << numbers[1] << '\n';

    numbers[1] = 11;
    cout << "Search 11: " << boolalpha << numbers.SearchNodeByData(11) << '\n';

    numbers.removeNode(5);         // first
    numbers.removeNode(40);        // last
    numbers.removeNode(20);        // middle
    numbers.add(50);               // last still valid
    numbers.display();
    numbers.displayReverse();

    try {
        cout << numbers[100] << '\n';
    } catch (const out_of_range& err) {
        cout << err.what() << '\n';
    }

    DoublyLinkedList listCopy = numbers;   // copy constructor
    DoublyLinkedList otherList;
    otherList.add(1);
    otherList = numbers;           // copy assignment
    otherList = otherList;         // self-assignment
    numbers[0] = 99;
    numbers.display();
    listCopy.display();
    otherList.add(60);             // last is valid
    otherList.display();
    otherList.displayReverse();
    cout << "Counts: " << numbers.GetCount() << ' ' << listCopy.GetCount()
         << ' ' << otherList.GetCount() << '\n';
    for (int k = 0; k < otherList.GetCount(); ++k)
        cout << otherList[k] << ' ';
    cout << '\n';

    return 0;
}