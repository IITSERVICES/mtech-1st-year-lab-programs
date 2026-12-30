
#include <iostream>
using namespace std;

// Structure of a Leftist Tree node
struct Node {
    int data;
    int rank;
    Node* left;
    Node* right;

    Node(int key)
    {
        data = key;
        rank = 1;
        left = nullptr;
        right = nullptr;
    }
};

// Merge two Leftist Trees
Node* merge(Node* h1, Node* h2)
{
    if (h1 == nullptr)
        return h2;

    if (h2 == nullptr)
        return h1;

    // Ensure smaller element is the root
    if (h1->data > h2->data)
    {
        Node* temp = h1;
        h1 = h2;
        h2 = temp;
    }

    // Merge with right subtree
    h1->right = merge(h1->right, h2);

    // Maintain Leftist Tree property
    if (h1->left == nullptr ||
        h1->left->rank < h1->right->rank)
    {
        Node* temp = h1->left;
        h1->left = h1->right;
        h1->right = temp;
    }

    // Update rank
    if (h1->right == nullptr)
        h1->rank = 1;
    else
        h1->rank = h1->right->rank + 1;

    return h1;
}

// Search for an element
bool search(Node* root, int key)
{
    if (root == nullptr)
        return false;

    // Element found
    if (root->data == key)
        return true;

    // Search left subtree
    if (search(root->left, key))
        return true;

    // Search right subtree
    return search(root->right, key);
}

int main()
{
    Node* root = nullptr;

    int n, value, key;

    cout << "Enter number of elements: ";
    cin >> n;

    // Insert elements
    for (int i = 0; i < n; i++)
    {
        cout << "Enter element: ";
        cin >> value;

        root = merge(root, new Node(value));
    }

    // Search an element
    cout << "\nEnter element to search: ";
    cin >> key;

    if (search(root, key))
        cout << key << " is found in the Leftist Tree." << endl;
    else
        cout << key << " is not found in the Leftist Tree." << endl;

    return 0;
}
