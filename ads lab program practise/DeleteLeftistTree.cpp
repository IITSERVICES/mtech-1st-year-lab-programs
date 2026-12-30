
#include <iostream>
using namespace std;

// Structure for a node
struct Node
{
    int data, rank;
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

// Function to merge two Leftist Trees
Node* merge(Node* a, Node* b)
{
    if (a == nullptr)
        return b;

    if (b == nullptr)
        return a;

    // Smaller element becomes the root
    if (a->data > b->data)
        swap(a, b);

    // Merge with right subtree
    a->right = merge(a->right, b);

    // Maintain Leftist property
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

// Function to delete an element
Node* deleteNode(Node* root, int key)
{
    if (root == nullptr)
        return nullptr;

    // Element found
    if (root->data == key)
    {
        Node* temp = root;

        // Merge left and right subtrees
        root = merge(root->left, root->right);

        delete temp;

        return root;
    }

    // Search in left subtree
    root->left = deleteNode(root->left, key);

    // Search in right subtree
    root->right = deleteNode(root->right, key);

    return root;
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

    // Insert elements
    root = merge(root, new Node(3));
    root = merge(root, new Node(8));
    root = merge(root, new Node(5));
    root = merge(root, new Node(1));
    root = merge(root, new Node(10));

    // Display before deletion
    cout << "Inorder traversal before deletion: ";
    inorder(root);

    cout << endl;

    // Delete element 5
    root = deleteNode(root, 5);

    // Display after deletion
    cout << "Inorder traversal after deletion: ";
    inorder(root);

    cout << endl;

    return 0;
}
