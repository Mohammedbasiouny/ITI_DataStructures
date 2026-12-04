#include <iostream>
#include <string>
#include <vector>
#include <cctype>
using namespace std;

struct Node
{
    string key;
    string value;
    Node *next;
};

class Dictionary
{
private:
    vector<Node *> table;
    int size;

    unsigned long hashFunc(string key)
    {
        unsigned long h = 5381;
        for (int i = 0; i < key.length(); i++)
            h = h * 33 + (unsigned char)key[i];
        return h;
    }

    int getIndex(string key)
    {
        return hashFunc(key) % table.size();
    }

    void rehash()
    {
        vector<Node *> oldTable = table;
        table.assign(oldTable.size() * 2, NULL);

        for (int i = 0; i < oldTable.size(); i++)
        {
            Node *temp = oldTable[i];
            while (temp != NULL)
            {
                Node *nextNode = temp->next;
                int idx = getIndex(temp->key);
                temp->next = table[idx];
                table[idx] = temp;
                temp = nextNode;
            }
        }
    }

public:
    Dictionary(int capacity = 8)
    {
        if (capacity <= 0)
            capacity = 1;
        table.assign(capacity, NULL);
        size = 0;
    }

    ~Dictionary()
    {
        for (int i = 0; i < table.size(); i++)
        {
            Node *temp = table[i];
            while (temp != NULL)
            {
                Node *nextNode = temp->next;
                delete temp;
                temp = nextNode;
            }
        }
    }

    bool insert(string key, string value)
    {
        int idx = getIndex(key);

        Node *temp = table[idx];
        while (temp != NULL)
        {
            if (temp->key == key)
            {
                temp->value = value;
                return false;
            }
            temp = temp->next;
        }

        if ((double)(size + 1) / table.size() > 0.75)
        {
            rehash();
            idx = getIndex(key);
        }

        Node *newNode = new Node;
        newNode->key = key;
        newNode->value = value;
        newNode->next = table[idx];
        table[idx] = newNode;
        size++;
        return true;
    }

    bool search(string key, string &result)
    {
        Node *temp = table[getIndex(key)];
        while (temp != NULL)
        {
            if (temp->key == key)
            {
                result = temp->value;
                return true;
            }
            temp = temp->next;
        }
        return false;
    }

    bool remove(string key)
    {
        int idx = getIndex(key);
        Node *cur = table[idx];
        Node *prev = NULL;

        while (cur != NULL)
        {
            if (cur->key == key)
            {
                if (prev == NULL)
                    table[idx] = cur->next;
                else
                    prev->next = cur->next;

                delete cur;
                size--;
                return true;
            }
            prev = cur;
            cur = cur->next;
        }
        return false;
    }

    void display()
    {
        if (size == 0)
        {
            cout << "Dictionary is empty.\n";
            return;
        }

        for (int i = 0; i < table.size(); i++)
        {
            Node *temp = table[i];
            while (temp != NULL)
            {
                cout << "[" << i << "] " << temp->key << ": " << temp->value << endl;
                temp = temp->next;
            }
        }
        cout << "keys: " << size << ", buckets: " << table.size() << endl;
    }
};

string toLower(string s)
{
    for (int i = 0; i < s.length(); i++)
        s[i] = tolower((unsigned char)s[i]);
    return s;
}

int main()
{
    Dictionary dict;
    string choice, key, value;

    while (true)
    {
        cout << "\n1) Add/Update  2) Search  3) Delete  4) Show all  0) Exit\n> ";
        if (!getline(cin, choice))
            break;

        if (choice == "0")
            break;

        if (choice == "4")
        {
            dict.display();
            continue;
        }

        if (choice != "1" && choice != "2" && choice != "3")
        {
            cout << "Invalid choice.\n";
            continue;
        }

        cout << "key: ";
        if (!getline(cin, key))
            break;
        key = toLower(key);

        if (key == "")
        {
            cout << "key cannot be empty.\n";
            continue;
        }

        if (choice == "1")
        {
            cout << "Meaning: ";
            if (!getline(cin, value))
                break;

            if (dict.insert(key, value))
                cout << "Added.\n";
            else
                cout << "Updated.\n";
        }
        else if (choice == "2")
        {
            string meaning;
            if (dict.search(key, meaning))
                cout << key << ": " << meaning << endl;
            else
                cout << "Not found.\n";
        }
        else
        {
            if (dict.remove(key))
                cout << "Deleted.\n";
            else
                cout << "Not found.\n";
        }
    }

    return 0;
}