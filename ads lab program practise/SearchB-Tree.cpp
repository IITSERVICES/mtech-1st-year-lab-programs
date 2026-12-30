
#include <iostream>
using namespace std;

const int ORDER = 3;

struct Node
{
    int keys[ORDER - 1];
    Node* children[ORDER];
    int numKeys;
    bool isLeaf;
};

// Search a key in B-Tree
Node* search(Node* root, int key)
{
    if (root == nullptr)
        return nullptr;

    int i = 0;

    while (i < root->numKeys && key > root->keys[i])
    {
        i++;
    }

    if (i < root->numKeys && key == root->keys[i])
        return root;

    if (root->isLeaf)
        return nullptr;

    return search(root->children[i], key);
}

// Create a new node
Node* createNode()
{
    Node* newNode = new Node;

    newNode->numKeys = 0;
    newNode->isLeaf = true;

    for (int i = 0; i < ORDER; i++)
    {
        newNode->children[i] = nullptr;
    }

    return newNode;
}

// Insert function (not implemented)
Node* insert(Node* root, int key)
{
    return root;
}

// Deallocate B-Tree memory
void destroyBTree(Node* root)
{
    if (root == nullptr)
        return;

    for (int i = 0; i <= root->numKeys; i++)
    {
        destroyBTree(root->children[i]);
    }

    delete root;
}

int main()
{
    Node* root = createNode();

    // Manually insert keys into root
    root->keys[0] = 10;
    root->keys[1] = 20;
    root->numKeys = 2;

    int keyToSearch = 20;

    Node* result = search(root, keyToSearch);

    if (result != nullptr)
        cout << "Key " << keyToSearch
             << " found in the B-Tree!" << endl;
    else
        cout << "Key " << keyToSearch
             << " not found in the B-Tree." << endl;

    destroyBTree(root);

    return 0;
}
