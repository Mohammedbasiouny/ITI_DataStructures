#include <iostream>
#include <stack>
#include <stdexcept>
using namespace std;

unsigned long long factorial(int n)
{
    if (n < 0)
        throw invalid_argument("n must be non-negative");
    if (n > 20)
        throw overflow_error("n! overflows 64 bits for n > 20");

    stack<int> pending;
    for (int i = n; i > 1; --i)
        pending.push(i);

    unsigned long long result = 1; 
    while (!pending.empty())
    {
        result *= pending.top();
        pending.pop();
    }
    return result;
}

int main()
{
    int n;
    cout << "Enter NUMBER: ";
    if (!(cin >> n))
    {
        cerr << "Invalid input\n";
        return 1;
    }

    try
    {
        const unsigned long long result = factorial(n);
        cout << n << "! = " << result << '\n';
    }
    catch (const exception &e)
    {
        cerr << "Error: " << e.what() << '\n';
        return 1;
    }
}