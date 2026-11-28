#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>
using namespace std;

template <typename T>
class MyVector {
private:
    T* items;
    int itemCount;
    int maxItems;

    void resize(int newCapacity) {
        T* biggerArray = new T[newCapacity];
        try {
            for (int pos = 0; pos < itemCount; ++pos)
                biggerArray[pos] = items[pos];
        } catch (...) {
            delete[] biggerArray;
            throw;
        }
        delete[] items;
        items = biggerArray;
        maxItems = newCapacity;
    }

    void checkIndex(int position) const {
        if (position < 0 || position >= itemCount)
            throw out_of_range("Index out of range");
    }

public:
    MyVector() : items(new T[2]), itemCount(0), maxItems(2) {}

    // Deep copy
    MyVector(const MyVector& source)
        : items(new T[source.maxItems]), itemCount(source.itemCount), maxItems(source.maxItems) {
        try {
            for (int pos = 0; pos < itemCount; ++pos)
                items[pos] = source.items[pos];
        } catch (...) {
            delete[] items;
            throw;
        }
    }

    // Copy-and-swap
    MyVector& operator=(MyVector source) {
        swap(items, source.items);
        swap(itemCount, source.itemCount);
        swap(maxItems, source.maxItems);
        return *this;
    }

    ~MyVector() {
        delete[] items;
    }

    void push_back(const T& item) {
        if (itemCount == maxItems) {
            T temp = item;
            resize(maxItems * 2);
            items[itemCount] = temp;
        } else {
            items[itemCount] = item;
        }
        ++itemCount;
    }

    void pop_back() {
        if (itemCount == 0)
            throw out_of_range("pop_back on empty vector");
        --itemCount;
    }

    // Removes all elements, keeps capacity
    void clear() {
        itemCount = 0;
    }

    T& operator[](int position) {
        checkIndex(position);
        return items[position];
    }

    const T& operator[](int position) const {
        checkIndex(position);
        return items[position];
    }

    int size() const { return itemCount; }
    int capacity() const { return maxItems; }
};

class Customer {
private:
    int customerId;
    string fullName;
    double amount;

public:
    Customer() : customerId(0), fullName(""), amount(0.0) {}
    Customer(int idValue, const string& nameValue, double balanceValue)
        : customerId(idValue), fullName(nameValue), amount(balanceValue) {}

    void setBalance(double newAmount) { amount = newAmount; }

    friend ostream& operator<<(ostream& os, const Customer& cust) {
        return os << "{" << cust.customerId << ", " << cust.fullName << ", " << cust.amount << "}";
    }
};

template <typename T>
void print(const string& title, const MyVector<T>& vec) {
    cout << title << " [size=" << vec.size() << ", cap=" << vec.capacity() << "]: ";
    for (int pos = 0; pos < vec.size(); ++pos)
        cout << vec[pos] << ' ';
    cout << '\n';
}

int main() {
    cout << "--- int ---\n";
    MyVector<int> nums;
    for (int k = 1; k <= 9; ++k) {
        nums.push_back(k * 10);
        cout << "size=" << nums.size() << " cap=" << nums.capacity() << '\n';
    }
    nums[0] = 99;
    nums.pop_back();
    print("numbers", nums);

    MyVector<int> numsCopy = nums;
    numsCopy[0] = 1;
    print("original", nums);
    print("copy", numsCopy);

    nums.clear();
    print("cleared", nums);
    nums.push_back(5);
    print("reused", nums);

    nums = numsCopy;
    nums = nums;                  // self-assignment
    print("assigned", nums);

    cout << "--- double ---\n";
    MyVector<double> costs;
    costs.push_back(1.5);
    costs.push_back(2.75);
    costs.push_back(costs[0]);    // own element, during resize
    print("prices", costs);

    cout << "--- Customer ---\n";
    MyVector<Customer> clients;
    clients.push_back(Customer(1, "Mo", 7500));
    clients.push_back(Customer(2, "Beso", 1800.5));
    clients.push_back(Customer(3, "Lotfy", 3000));
    clients[0].setBalance(750);
    print("customers", clients);
    clients.pop_back();
    print("after pop", clients);

    cout << "--- errors ---\n";
    try {
        cout << clients[10] << '\n';
    } catch (const out_of_range& err) {
        cout << err.what() << '\n';
    }
    clients.clear();
    try {
        clients.pop_back();
    } catch (const out_of_range& err) {
        cout << err.what() << '\n';
    }

    return 0;
}