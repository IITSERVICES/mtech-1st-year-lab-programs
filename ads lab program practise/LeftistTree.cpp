#include <iostream>
#include <algorithm>
using namespace std;

// Structure for a node
struct Node
{
    int data;
    int rank;
    Node* left;
    Node* right;

    // Constructor
    Node(int key)
    {
        data = key;
        rank = 1;
        left = nullptr;
        right = nullptr;
    }
};

// Function to merge two Leftist Trees
Node* merge(Node* a, Node* b)
{
    // Base cases
    if (a == nullptr)
        return b;

    if (b == nullptr)
        return a;

    // Maintain min heap property
    if (a->data > b->data)
        swap(a, b);

    // Merge with right subtree
    a->right = merge(a->right, b);

    // Maintain leftist property
    if (a->left == nullptr ||
        (a->right != nullptr &&
         a->left->rank < a->right->rank))
    {
        swap(a->left, a->right);
    }

    // Update rank
    if (a->right == nullptr)
        a->rank = 1;
    else
        a->rank = a->right->rank + 1;

    return a;
}

// Function to insert an element
Node* insert(Node* root, int key)
{
    Node* newNode = new Node(key);

    return merge(root, newNode);
}

// Inorder traversal
void inorder(Node* root)
{
    if (root != nullptr)
    {
        inorder(root->left);
        cout << root->data << " ";
        inorder(root->right);
    }
}

int main()
{
    Node* root = nullptr;
    int n, key;

    cout << "Enter number of elements: ";
    cin >> n;

    for (int i = 0; i < n; i++)
    {
        cout << "Enter element: ";
        cin >> key;

        root = insert(root, key);
    }

    cout << "\nInorder traversal of Leftist Tree: ";
    inorder(root);

    cout << endl;

    return 0;
}