#include <iostream>
#include <vector>
using namespace std;

const int MAX_KEYS = 3; // Maximum number of keys in a node

struct Node
{
    vector<int> keys;
    vector<Node*> children;
    bool leaf;

    Node(bool _leaf) : leaf(_leaf) {}
};

// Function to create a new node
Node* createNode(bool leaf)
{
    return new Node(leaf);
}

// Function to insert a key into the B-Tree
void insert(Node*& root, int key)
{
    // If the root is empty
    if (root->keys.empty())
    {
        root->keys.push_back(key);
        return;
    }

    // If the root is full, split it
    // and promote the middle key
    if (root->keys.size() == MAX_KEYS)
    {
        Node* newRoot = createNode(false);
        Node* newNode = createNode(root->leaf);

        int middle = root->keys[MAX_KEYS / 2];

        // Promote the middle key
        newRoot->keys.push_back(middle);

        newRoot->children.push_back(root);
        newRoot->children.push_back(newNode);

        // Split the keys
        for (int i = 0; i < MAX_KEYS / 2; ++i)
        {
            newNode->keys.push_back(
                root->keys[i + MAX_KEYS / 2 + 1]);
        }

        // Split the children
        if (!root->leaf)
        {
            for (int i = 0; i <= MAX_KEYS / 2; ++i)
            {
                newNode->children.push_back(
                    root->children[i + MAX_KEYS / 2 + 1]);
            }
        }

        root->keys.resize(MAX_KEYS / 2);

        if (!root->leaf)
        {
            root->children.resize(MAX_KEYS / 2 + 1);
        }

        root = newRoot; // Update the root
    }

    // Find the child to insert the key into
    int i = 0;

    while (i < root->keys.size() && key > root->keys[i])
    {
        ++i;
    }

    // If the node is a leaf
    if (root->leaf)
    {
        root->keys.insert(root->keys.begin() + i, key);
    }
    else
    {
        // Recursively insert into the child
        insert(root->children[i], key);
    }
}

// Function to print the keys of the B-Tree
void printBTree(Node* root)
{
    if (root != nullptr)
    {
        for (int key : root->keys)
        {
            cout << key << " ";
        }

        cout << endl;

        if (!root->leaf)
        {
            for (Node* child : root->children)
            {
                printBTree(child);
            }
        }
    }
}

int main()
{
    // Create an empty B-Tree
    Node* root = createNode(true);

    // Insert elements into the B-Tree
    insert(root, 10);
    insert(root, 20);
    insert(root, 5);
    insert(root, 30);
    insert(root, 15);

    // Print the B-Tree
    cout << "B-Tree after insertion:" << endl;

    printBTree(root);

    return 0;
}