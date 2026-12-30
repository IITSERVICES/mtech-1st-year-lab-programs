#include <iostream>
#include <algorithm>
using namespace std;

// Node structure
struct Node
{
    int key;
    Node* left;
    Node* right;
    int height;

    Node(int k)
    {
        key = k;
        left = right = nullptr;
        height = 1;
    }
};

// Get height
int getHeight(Node* node)
{
    if (node == nullptr)
        return 0;

    return node->height;
}

// Update height
void updateHeight(Node* node)
{
    node->height = 1 + max(getHeight(node->left),
                           getHeight(node->right));
}

// Balance factor
int getBalance(Node* node)
{
    if (node == nullptr)
        return 0;

    return getHeight(node->left) -
           getHeight(node->right);
}

// Right rotation
Node* rightRotate(Node* y)
{
    Node* x = y->left;
    Node* T = x->right;

    x->right = y;
    y->left = T;

    updateHeight(y);
    updateHeight(x);

    return x;
}

// Left rotation
Node* leftRotate(Node* x)
{
    Node* y = x->right;
    Node* T = y->left;

    y->left = x;
    x->right = T;

    updateHeight(x);
    updateHeight(y);

    return y;
}

// Insert element
Node* insert(Node* root, int key)
{
    if (root == nullptr)
        return new Node(key);

    if (key < root->key)
        root->left = insert(root->left, key);

    else if (key > root->key)
        root->right = insert(root->right, key);

    else
        return root;

    updateHeight(root);

    int balance = getBalance(root);

    // LL Case
    if (balance > 1 && key < root->left->key)
        return rightRotate(root);

    // RR Case
    if (balance < -1 && key > root->right->key)
        return leftRotate(root);

    // LR Case
    if (balance > 1 && key > root->left->key)
    {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }

    // RL Case
    if (balance < -1 && key < root->right->key)
    {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

// Inorder traversal
void inorder(Node* root)
{
    if (root != nullptr)
    {
        inorder(root->left);
        cout << root->key << " ";
        inorder(root->right);
    }
}

// Main function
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

    cout << "\nInorder traversal of AVL Tree: ";
    inorder(root);

    return 0;
}