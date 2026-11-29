#include <iostream>
using namespace std;

class Item
{
public:
    unsigned long long num;
    Item *link;
    Item(unsigned long long num)
    {
        this->num = num;
        link = nullptr;
    }
};

class NumStack
{
private:
    Item *top;

public:
    NumStack() { top = nullptr; }

    ~NumStack()
    {
        while (!isEmpty())
            pop();
    }

    void push(unsigned long long val)
    {
        Item *it = new Item(val);
        it->link = top;
        top = it;
    }

    unsigned long long pop()
    {
        Item *temp = top;
        unsigned long long val = temp->num;
        top = top->link;
        delete temp;
        return val;
    }

    bool isEmpty() { return top == nullptr; }
};

int main()
{
    int number;
    cout << "Enter the number :  " << endl;

    cin >> number;
    if (number < 0)
    {
        cout << "Factorial is not defined for negative numbers" << endl;
    }
    else
    {
        NumStack stk;
        for (int k = number; k >= 1; k--)
            stk.push(k);
        int product = 1;
        while (!stk.isEmpty())
        {
            product *= stk.pop();
        }
        cout << number << "! = " << product << endl;
        return 0;
    }
}