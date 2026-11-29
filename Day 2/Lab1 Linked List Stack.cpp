#include <iostream>
using namespace std;

class StackNode
{
public:
    int info;
    StackNode *nextPtr;
    StackNode(int info)
    {
        this->info = info;
        nextPtr = nullptr;
    }
};

class ListStack
{
private:
    StackNode *topNode;

    void copyNodes(const ListStack &src)
    {
        StackNode *tail = nullptr;
        for (StackNode *p = src.topNode; p != nullptr; p = p->nextPtr)
        {
            StackNode *n = new StackNode(p->info);
            if (tail == nullptr)
                topNode = n;
            else
                tail->nextPtr = n;
            tail = n;
        }
    }

public:
    ListStack() { topNode = nullptr; }

    ListStack(const ListStack &src)
    {
        topNode = nullptr;
        copyNodes(src);
    }

    ListStack &operator=(const ListStack &src)
    {
        if (this != &src)
        {
            clear();
            copyNodes(src);
        }
        return *this;
    }

    ~ListStack() { clear(); }

    void push(int val)
    {
        StackNode *n = new StackNode(val);
        n->nextPtr = topNode;
        topNode = n;
    }

    int pop()
    {
        if (isEmpty())
            throw "The stack is empty";
        StackNode *temp = topNode;
        int val = temp->info;
        topNode = topNode->nextPtr;
        delete temp;
        return val;
    }

    int peek()
    {
        if (isEmpty())
            throw "The stack is empty";
        return topNode->info;
    }

    void clear()
    {
        while (topNode != nullptr)
        {
            StackNode *after = topNode->nextPtr;
            delete topNode;
            topNode = after;
        }
    }

    bool isEmpty() { return topNode == nullptr; }

    void display()
    {
        cout << "top -> ";
        for (StackNode *p = topNode; p != nullptr; p = p->nextPtr)
            cout << p->info << " ";
        cout << endl;
    }
};

int main()
{
    ListStack st;
    st.push(10);
    st.push(20);
    st.push(30);
    st.display();
    cout << "peek = " << st.peek() << endl;
    cout << "pop  = " << st.pop() << endl;
    st.display();

    st.clear();
    cout << "after clear, empty = " << st.isEmpty() << endl;

    try
    {
        st.pop();
    }
    catch (const char *err)
    {
        cout << "Error: " << err << endl;
    }

    st.push(5);
    st.push(6);
    st.display();

    ListStack dup = st;
    dup.push(7);
    cout << "dup : ";
    dup.display();
    cout << "st  : ";
    st.display();

    ListStack st2;
    st2.push(100);
    st2 = st;
    st2.pop();
    cout << "st2 : ";
    st2.display();
    cout << "st  : ";
    st.display();
    return 0;
}