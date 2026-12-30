
#include <iostream>
using namespace std;

struct Node
{
    int data;
    Node *left, *right;
};

// Create a new node
Node* createNode(int value)
{
    Node* newNode = new Node();

    newNode->data = value;
    newNode->left = NULL;
    newNode->right = NULL;

    return newNode;
}

// Insert element into BST
Node* insert(Node* root, int value)
{
    if (root == NULL)
        return createNode(value);

    if (value < root->data)
        root->left = insert(root->left, value);

    else if (value > root->data)
        root->right = insert(root->right, value);

    return root;
}

// Search element in BST
bool search(Node* root, int key)
{
    if (root == NULL)
        return false;

    if (root->data == key)
        return true;

    if (key < root->data)
        return search(root->left, key);

    return search(root->right, key);
}

int main()
{
    Node* root = NULL;
    int n, value, key;

    cout << "Enter number of elements: ";
    cin >> n;

    for (int i = 0; i < n; i++)
    {
        cout << "Enter element: ";
        cin >> value;

        root = insert(root, value);
    }

    cout << "\nEnter element to search: ";
    cin >> key;

    if (search(root, key))
        cout << "Element found in BST.";
    else
        cout << "Element not found in BST.";

    return 0;
}
