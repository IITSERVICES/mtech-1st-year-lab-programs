
#include <iostream>
using namespace std;

const int ORDER = 3;

struct Node
{
    int keys[ORDER];
    Node* children[ORDER + 1];
    int numKeys;
    bool isLeaf;
};

// Create a new node
Node* createNode()
{
    Node* newNode = new Node;

    newNode->numKeys = 0;
    newNode->isLeaf = true;

    for (int i = 0; i <= ORDER; i++)
        newNode->children[i] = nullptr;

    return newNode;
}

// Insert key and split overflowing nodes
Node* insert(Node* root, int key, int &promoted)
{
    if (root == nullptr)
    {
        root = createNode();
        root->keys[0] = key;
        root->numKeys = 1;
        return nullptr;
    }

    int i = 0;

    while (i < root->numKeys && key > root->keys[i])
        i++;

    if (root->isLeaf)
    {
        for (int j = root->numKeys; j > i; j--)
            root->keys[j] = root->keys[j - 1];

        root->keys[i] = key;
        root->numKeys++;
    }
    else
    {
        int middle;
        Node* right = insert(root->children[i],
                             key, middle);

        if (right != nullptr)
        {
            for (int j = root->numKeys; j > i; j--)
                root->keys[j] = root->keys[j - 1];

            for (int j = root->numKeys + 1; j > i + 1; j--)
                root->children[j] = root->children[j - 1];

            root->keys[i] = middle;
            root->children[i + 1] = right;
            root->numKeys++;
        }
    }

    // Split when node has 3 keys
    if (root->numKeys == ORDER)
    {
        Node* right = createNode();

        right->isLeaf = root->isLeaf;
        right->numKeys = 1;
        right->keys[0] = root->keys[2];

        if (!root->isLeaf)
        {
            right->children[0] = root->children[2];
            right->children[1] = root->children[3];

            root->children[2] = nullptr;
            root->children[3] = nullptr;
        }

        promoted = root->keys[1];
        root->numKeys = 1;

        return right;
    }

    return nullptr;
}

// Search an element
Node* search(Node* root, int key)
{
    if (root == nullptr)
        return nullptr;

    int i = 0;

    while (i < root->numKeys && key > root->keys[i])
        i++;

    if (i < root->numKeys && key == root->keys[i])
        return root;

    if (root->isLeaf)
        return nullptr;

    return search(root->children[i], key);
}

// Display B-Tree in sorted order
void display(Node* root)
{
    if (root == nullptr)
        return;

    for (int i = 0; i < root->numKeys; i++)
    {
        if (!root->isLeaf)
            display(root->children[i]);

        cout << root->keys[i] << " ";
    }

    if (!root->isLeaf)
        display(root->children[root->numKeys]);
}

// Delete allocated memory
void destroyBTree(Node* root)
{
    if (root == nullptr)
        return;

    if (!root->isLeaf)
    {
        for (int i = 0; i <= root->numKeys; i++)
            destroyBTree(root->children[i]);
    }

    delete root;
}

int main()
{
    Node* root = nullptr;
    int n, key, keyToSearch;

    cout << "Enter number of elements: ";
    cin >> n;

    for (int i = 0; i < n; i++)
    {
        cout << "Enter element: ";
        cin >> key;

        if (search(root, key) != nullptr)
        {
            cout << "Duplicate element ignored.\n";
            continue;
        }

        if (root == nullptr)
        {
            root = createNode();
            root->keys[0] = key;
            root->numKeys = 1;
        }
        else
        {
            int promoted;
            Node* right = insert(root, key, promoted);

            if (right != nullptr)
            {
                Node* newRoot = createNode();

                newRoot->keys[0] = promoted;
                newRoot->numKeys = 1;
                newRoot->isLeaf = false;

                newRoot->children[0] = root;
                newRoot->children[1] = right;

                root = newRoot;
            }
        }
    }

    cout << "\nB-Tree elements: ";
    display(root);

    cout << "\nEnter element to search: ";
    cin >> keyToSearch;

    Node* result = search(root, keyToSearch);

    if (result != nullptr)
        cout << "Key " << keyToSearch
             << " found in the B-Tree!\n";
    else
        cout << "Key " << keyToSearch
             << " not found in the B-Tree.\n";

    destroyBTree(root);

    return 0;
}
