#include <iostream>
#include <vector>
using namespace std;

struct Node
{
    int key;
    Node* child;
    Node* sibling;

    Node(int k)
    {
        key = k;
        child = nullptr;
        sibling = nullptr;
    }
};

// Merge two binomial trees
Node* mergeTree(Node* a, Node* b)
{
    if (a->key > b->key)
        swap(a, b);

    b->sibling = a->child;
    a->child = b;

    return a;
}

// Insert an element
void insert(vector<Node*>& heap, int key)
{
    Node* temp = new Node(key);
    int i = 0;

    while (i < heap.size() && heap[i] != nullptr)
    {
        temp = mergeTree(heap[i], temp);
        heap[i] = nullptr;
        i++;
    }

    if (i == heap.size())
        heap.push_back(temp);
    else
        heap[i] = temp;
}

// Search in a binomial tree
bool searchKey(Node* root, int key)
{
    if (root == nullptr)
        return false;

    if (root->key == key)
        return true;

    if (searchKey(root->child, key))
        return true;

    return searchKey(root->sibling, key);
}

int main()
{
    vector<Node*> heap;
    int n, x, key;

    cout << "Enter number of elements: ";
    cin >> n;

    for (int i = 0; i < n; i++)
    {
        cout << "Enter element: ";
        cin >> x;
        insert(heap, x);
    }

    cout << "Enter key to search: ";
    cin >> key;

    bool found = false;

    for (int i = 0; i < heap.size(); i++)
    {
        if (searchKey(heap[i], key))
        {
            found = true;
            break;
        }
    }

    if (found)
        cout << "Key found in Binomial Heap";
    else
        cout << "Key not found in Binomial Heap";

    return 0;
}
