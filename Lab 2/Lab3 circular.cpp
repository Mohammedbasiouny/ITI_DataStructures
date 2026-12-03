#include <iostream>
using namespace std;

class RingQueue
{
private:
    static const int MAX_SIZE = 5;
    int items[MAX_SIZE];
    int head;
    int tail;

public:
    RingQueue()
    {
        head = -1;
        tail = -1;
    }

    bool empty() { return head == -1; }
    bool full() { return !empty() && (tail + 1) % MAX_SIZE == head; }

    int size()
    {
        if (empty())
            return 0;
        return (tail - head + MAX_SIZE) % MAX_SIZE + 1;
    }

    void enqueue(int val)
    {
        if (full())
        {
            cout << "Queue is full" << endl;
            return;
        }
        if (empty())
            head = 0;
        tail = (tail + 1) % MAX_SIZE;
        items[tail] = val;
    }

    void dequeue()
    {
        if (empty())
        {
            cout << "Queue is empty" << endl;
            return;
        }
        if (head == tail)
            head = tail = -1;
        else
            head = (head + 1) % MAX_SIZE;
    }

    int front()
    {
        if (empty())
        {
            cout << "Queue is empty" << endl;
            return -1;
        }
        return items[head];
    }

    int back()
    {
        if (empty())
        {
            cout << "Queue is empty" << endl;
            return -1;
        }
        return items[tail];
    }

    void display()
    {
        cout << "front -> ";
        for (int k = 0; k < size(); k++)
            cout << items[(head + k) % MAX_SIZE] << " ";
        cout << "<- back" << endl;
    }
};

int main()
{
    RingQueue rq;
    for (int j = 1; j <= 5; j++)
        rq.enqueue(j * 10);
    rq.display();
    cout << "full = " << rq.full() << endl;
    rq.enqueue(60);

    rq.dequeue();
    rq.dequeue();
    rq.enqueue(60);
    rq.enqueue(70);
    rq.display();
    cout << "front = " << rq.front() << ", back = " << rq.back()
         << ", size = " << rq.size() << endl;

    while (!rq.empty())
        rq.dequeue();
    rq.dequeue();
    cout << "empty = " << rq.empty() << endl;

    rq.enqueue(80);
    cout << "front = " << rq.front() << ", back = " << rq.back()
         << ", size = " << rq.size() << endl;
    return 0;
}