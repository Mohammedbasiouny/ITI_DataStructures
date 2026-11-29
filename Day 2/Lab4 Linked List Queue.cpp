#include <iostream>
using namespace std;

class QNode
{
public:
    int value;
    QNode *link;
    QNode(int value)
    {
        this->value = value;
        link = nullptr;
    }
};

class ListQueue
{
private:
    QNode *head;
    QNode *tail;
    int length;

public:
    ListQueue()
    {
        head = tail = nullptr;
        length = 0;
    }

    ListQueue(const ListQueue &src) : ListQueue()
    {
        for (QNode *p = src.head; p != nullptr; p = p->link)
            enqueue(p->value);
    }

    ListQueue &operator=(const ListQueue &src)
    {
        if (this != &src)
        {
            clear();
            for (QNode *p = src.head; p != nullptr; p = p->link)
                enqueue(p->value);
        }
        return *this;
    }

    ~ListQueue() { clear(); }

    void enqueue(int val)
    {
        QNode *newNode = new QNode(val);
        if (empty())
            head = tail = newNode;
        else
        {
            tail->link = newNode;
            tail = newNode;
        }
        length++;
    }

    void dequeue()
    {
        if (empty())
        {
            cout << "Queue is empty" << endl;
            return;
        }
        QNode *temp = head;
        head = head->link;
        if (head == nullptr)
            tail = nullptr;
        delete temp;
        length--;
    }

    int front()
    {
        if (empty())
        {
            cout << "Queue is empty" << endl;
            return -1;
        }
        return head->value;
    }

    int back()
    {
        if (empty())
        {
            cout << "Queue is empty" << endl;
            return -1;
        }
        return tail->value;
    }

    void clear()
    {
        while (!empty())
            dequeue();
    }

    bool empty() { return head == nullptr; }
    int size() { return length; }

    void display()
    {
        cout << "front -> ";
        for (QNode *p = head; p != nullptr; p = p->link)
            cout << p->value << " ";
        cout << "<- back" << endl;
    }
};

int main()
{
    ListQueue myQueue;
    myQueue.dequeue();
    myQueue.enqueue(10);
    myQueue.enqueue(20);
    myQueue.enqueue(30);
    myQueue.display();
    cout << "front = " << myQueue.front() << ", back = " << myQueue.back()
         << ", size = " << myQueue.size() << endl;

    ListQueue cloned = myQueue;
    cloned.enqueue(40);
    cout << "cloned : ";
    cloned.display();
    cout << "myQueue: ";
    myQueue.display();

    myQueue.dequeue();
    myQueue.dequeue();
    myQueue.dequeue();
    cout << "empty = " << myQueue.empty() << endl;
    myQueue.enqueue(50);
    myQueue.display();

    cloned.clear();
    cout << "cloned size after clear = " << cloned.size() << endl;
    return 0;
}