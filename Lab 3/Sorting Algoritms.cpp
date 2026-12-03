#include <iostream>
#include <utility> // std::swap

struct Node
{
    int data;
    Node *next;
    Node(int v) : data(v), next(nullptr) {}
};

void push(Node *&head, int v)
{
    Node *n = new Node(v);
    if (!head)
    {
        head = n;
        return;
    }
    Node *cur = head;
    while (cur->next)
        cur = cur->next;
    cur->next = n;
}

void printList(Node *head)
{
    for (Node *c = head; c; c = c->next)
        std::cout << c->data << " ";
    std::cout << "\n";
}

void freeList(Node *&head)
{
    while (head)
    {
        Node *t = head;
        head = head->next;
        delete t;
    }
}

void printArray(int arr[], int n)
{
    for (int i = 0; i < n; i++)
        std::cout << arr[i] << " ";
    std::cout << "\n";
}

// 1) Insertion Sort on an array
void insertionSort(int arr[], int n)
{
    for (int i = 1; i < n; i++)
    {
        int key = arr[i];
        int j = i - 1;

        // Move elements of arr[0..i-1], that are greater than key,
        // to one position ahead of their current position
        while (j >= 0 && arr[j] > key)
        {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

// 2) Bubble Sort on linked list
void bubbleSort(Node *head)
{
    if (!head)
        return;

    bool swapped;
    Node *last = nullptr;

    do
    {
        swapped = false;
        Node *cur = head;

        while (cur->next != last)
        {
            if (cur->data > cur->next->data)
            {
                std::swap(cur->data, cur->next->data);
                swapped = true;
            }
            cur = cur->next;
        }
        last = cur;
    } while (swapped);
}

// 3) Selection Sort on linked list
void selectionSort(Node *head)
{
    for (Node *i = head; i != nullptr; i = i->next)
    {
        Node *minNode = i;
        for (Node *j = i->next; j != nullptr; j = j->next)
        {
            if (j->data < minNode->data)
            {
                minNode = j;
            }
        }
        if (minNode != i)
        {
            std::swap(i->data, minNode->data);
        }
    }
}

// 4) Binary search on linked list (the list MUST be sorted first)
Node *binarySearch(Node *head, int target)
{
    Node *start = head;
    Node *end = nullptr;

    while (start != end)
    {
        Node *mid = start;
        Node *fast = start;

        // Find the middle node
        while (fast != end && fast->next != end)
        {
            mid = mid->next;
            fast = fast->next->next;
        }

        if (mid->data == target)
        {
            return mid; // Target found
        }
        else if (mid->data < target)
        {
            start = mid->next; // Search in the right half
        }
        else
        {
            end = mid; // Search in the left half
        }
    }
    return nullptr; // Target not found
}

// ---------------------------------------------------------------
int main()
{
    // ===== 1) Insertion sort on array =====
    std::cout << "=== Insertion Sort (array) ===\n";
    int arr[] = {9, 4, 7, 1, 8, 2, 6};
    int n = sizeof(arr) / sizeof(arr[0]);

    std::cout << "Before: ";
    printArray(arr, n);
    insertionSort(arr, n);
    std::cout << "After : ";
    printArray(arr, n);

    // ===== 2) Bubble sort on linked list =====
    std::cout << "\n=== Bubble Sort (linked list) ===\n";
    Node *list1 = nullptr;
    int data1[] = {5, 3, 8, 1, 9, 2};
    for (int i = 0; i < 6; i++)
        push(list1, data1[i]);

    std::cout << "Before: ";
    printList(list1);
    bubbleSort(list1);
    std::cout << "After : ";
    printList(list1);
    freeList(list1);

    // ===== 3) Selection sort on linked list =====
    std::cout << "\n=== Selection Sort (linked list) ===\n";
    Node *list2 = nullptr;
    int data2[] = {64, 25, 12, 22, 11};
    for (int i = 0; i < 5; i++)
        push(list2, data2[i]);

    std::cout << "Before: ";
    printList(list2);
    selectionSort(list2);
    std::cout << "After : ";
    printList(list2);

    // ===== 4) Binary search on linked list =====
    // list2 is sorted now: 11 12 22 25 64
    std::cout << "\n=== Binary Search (linked list) ===\n";
    std::cout << "Sorted list: ";
    printList(list2);

    int targets[] = {22, 64, 11, 50};
    for (int i = 0; i < 4; i++)
    {
        Node *result = binarySearch(list2, targets[i]);
        if (result)
            std::cout << "Search " << targets[i] << ": Found\n";
        else
            std::cout << "Search " << targets[i] << ": Not found\n";
    }
    freeList(list2);

    return 0;
}