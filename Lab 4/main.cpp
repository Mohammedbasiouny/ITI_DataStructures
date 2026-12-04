#include <iostream>
#include <queue>
using namespace std;

class Node
{
public:
    int data;
    Node *left;
    Node *right;

    Node(int val)
    {
        data = val;
        left = NULL;
        right = NULL;
    }
};

class BinaryTree
{
private:
    Node *root;

    int maxDepthRecursive(Node *temp)
    {
        if (temp == NULL)
            return 0;

        int l = maxDepthRecursive(temp->left);
        int r = maxDepthRecursive(temp->right);

        if (l > r)
            return l + 1;
        else
            return r + 1;
    }

public:
    BinaryTree()
    {
        root = NULL;
    }

    void insert(int data)
    {
        Node *newNode = new Node(data);

        if (root == NULL)
        {
            root = newNode;
            return;
        }

        queue<Node *> q;
        q.push(root);

        while (!q.empty())
        {
            Node *temp = q.front();
            q.pop();

            if (temp->left == NULL)
            {
                temp->left = newNode;
                return;
            }
            else
                q.push(temp->left);

            if (temp->right == NULL)
            {
                temp->right = newNode;
                return;
            }
            else
                q.push(temp->right);
        }
    }

    int maxDepthRecursive()
    {
        return maxDepthRecursive(root);
    }

    int maxDepthIterative()
    {
        if (root == NULL)
            return 0;

        queue<Node *> q;
        q.push(root);
        int count = 0;

        while (!q.empty())
        {
            int n = q.size();

            for (int i = 0; i < n; i++)
            {
                Node *temp = q.front();
                q.pop();

                if (temp->left != NULL)
                    q.push(temp->left);
                if (temp->right != NULL)
                    q.push(temp->right);
            }
            count++;
        }
        return count;
    }
};

int main()
{
    BinaryTree tree;
    cout << tree.maxDepthRecursive() << " " << tree.maxDepthIterative() << endl; // 0 0

    tree.insert(10);
    cout << tree.maxDepthRecursive() << " " << tree.maxDepthIterative() << endl; // 1 1

    tree.insert(20);
    tree.insert(30);
    cout << tree.maxDepthRecursive() << " " << tree.maxDepthIterative() << endl; // 2 2

    tree.insert(40);
    tree.insert(50);
    tree.insert(60);
    cout << tree.maxDepthRecursive() << " " << tree.maxDepthIterative() << endl; // 3 3

    return 0;
}