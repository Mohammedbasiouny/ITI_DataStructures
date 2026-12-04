#include <iostream>
using namespace std;

class Node
{
public:
    unsigned long long data;
    Node *next;
    Node(unsigned long long data)
    {
        this->data = data;
        next = nullptr;
    }
};

class Stack
{
private:
    Node *head;

public:
    Stack() { head = nullptr; }

    ~Stack()
    {
        while (!isEmpty())
            pop();
    }

    void push(unsigned long long value)
    {
        Node *node = new Node(value);
        node->next = head;
        head = node;
    }

    unsigned long long pop()
    {
        Node *old = head;
        unsigned long long value = old->data;
        head = head->next;
        delete old;
        return value;
    }

    bool isEmpty() { return head == nullptr; }
};

int main()
{
    int n;
    cout << "Enter the number: ";
    cin >> n;

    if (cin.fail())
    {
        cout << "Invalid input" << endl;
    }
    else if (n < 0)
    {
        cout << "Factorial is not defined for negative numbers" << endl;
    }
    else if (n > 20)
    {
        cout << "Number is too big (max is 20)" << endl;
    }
    else
    {
        Stack s;
        for (int i = n; i >= 1; i--)
            s.push(i);

        unsigned long long result = 1;
        while (!s.isEmpty())
            result *= s.pop();

        cout << n << "! = " << result << endl;
    }

    return 0;
}