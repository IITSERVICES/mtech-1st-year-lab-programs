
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

// Find minimum value node
Node* findMin(Node* root)
{
    while (root != NULL && root->left != NULL)
        root = root->left;

    return root;
}

// Delete element from BST
Node* deleteNode(Node* root, int key)
{
    if (root == NULL)
        return root;

    if (key < root->data)
        root->left = deleteNode(root->left, key);

    else if (key > root->data)
        root->right = deleteNode(root->right, key);

    else
    {
        // Case 1: No child
        if (root->left == NULL &&
            root->right == NULL)
        {
            delete root;
            return NULL;
        }

        // Case 2: Only right child
        else if (root->left == NULL)
        {
            Node* temp = root->right;
            delete root;
            return temp;
        }

        // Case 2: Only left child
        else if (root->right == NULL)
        {
            Node* temp = root->left;
            delete root;
            return temp;
        }

        // Case 3: Two children
        Node* temp = findMin(root->right);

        root->data = temp->data;

        root->right =
            deleteNode(root->right, temp->data);
    }

    return root;
}

// Inorder traversal
void inorder(Node* root)
{
    if (root != NULL)
    {
        inorder(root->left);
        cout << root->data << " ";
        inorder(root->right);
    }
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

    cout << "\nBST before deletion: ";
    inorder(root);

    cout << "\n\nEnter element to delete: ";
    cin >> key;

    if (findMin(root) == NULL)
    {
        cout << "BST is empty.";
    }
    else
    {
        // Check whether key exists
        Node* temp = root;
        bool found = false;

        while (temp != NULL)
        {
            if (temp->data == key)
            {
                found = true;
                break;
            }
            else if (key < temp->data)
                temp = temp->left;
            else
                temp = temp->right;
        }

        if (found)
        {
            root = deleteNode(root, key);

            cout << "Element deleted successfully.";

            cout << "\nBST after deletion: ";
            inorder(root);
        }
        else
        {
            cout << "Element not found.";
        }
    }

    return 0;
}
