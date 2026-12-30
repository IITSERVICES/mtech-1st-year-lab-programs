
#include <iostream>
using namespace std;

// Enumeration for node color
enum Color { RED, BLACK };

// Structure for a node
struct Node {
    int key;
    Color color;
    Node* left;
    Node* right;
    Node* parent;

    Node(int k) {
        key = k;
        color = RED;
        left = right = parent = nullptr;
    }
};

class RedBlackTree {
private:
    Node* root;

    // Insert node using BST logic
    Node* insertUtil(Node* node, int key) {
        if (node == nullptr)
            return new Node(key);

        if (key < node->key)
            node->left = insertUtil(node->left, key);
        else if (key > node->key)
            node->right = insertUtil(node->right, key);

        return node;
    }

    // Search function
    Node* searchUtil(Node* node, int key) {
        if (node == nullptr || node->key == key)
            return node;

        if (key < node->key)
            return searchUtil(node->left, key);

        return searchUtil(node->right, key);
    }

    // Inorder traversal
    void inorder(Node* node) {
        if (node == nullptr)
            return;

        inorder(node->left);
        cout << node->key << " ";
        inorder(node->right);
    }

public:
    // Constructor
    RedBlackTree() {
        root = nullptr;
    }

    // Insert function
    void insert(int key) {
        root = insertUtil(root, key);
    }

    // Search function
    Node* search(int key) {
        return searchUtil(root, key);
    }

    // Print function
    void print() {
        cout << "Tree elements: ";
        inorder(root);
        cout << endl;
    }
};

int main() {
    RedBlackTree rbTree;
    int n, value, key;

    cout << "Enter number of elements: ";
    cin >> n;

    // Dynamic insertion
    for (int i = 0; i < n; i++) {
        cout << "Enter element: ";
        cin >> value;
        rbTree.insert(value);
    }

    rbTree.print();

    // Search operation
    cout << "Enter key to search: ";
    cin >> key;

    Node* result = rbTree.search(key);

    if (result != nullptr)
        cout << "Key " << key << " found in the Red-Black Tree.";
    else
        cout << "Key " << key << " not found in the Red-Black Tree.";

    return 0;
}
