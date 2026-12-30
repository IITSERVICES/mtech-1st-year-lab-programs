#include <iostream>
#include <algorithm>
using namespace std;

struct Node {
    int key, height;
    Node *left, *right;

    Node(int k) {
        key = k;
        height = 1;
        left = right = nullptr;
    }
};

// Get height
int height(Node* n) {
    if (n == nullptr)
        return 0;
    return n->height;
}

// Balance factor
int balance(Node* n) {
    if (n == nullptr)
        return 0;
    return height(n->left) - height(n->right);
}

// Update height
void update(Node* n) {
    n->height = 1 + max(height(n->left),
                        height(n->right));
}

// Right rotation
Node* rightRotate(Node* y) {
    Node* x = y->left;
    Node* T = x->right;

    x->right = y;
    y->left = T;

    update(y);
    update(x);

    return x;
}

// Left rotation
Node* leftRotate(Node* x) {
    Node* y = x->right;
    Node* T = y->left;

    y->left = x;
    x->right = T;

    update(x);
    update(y);

    return y;
}

// Insert an element
Node* insert(Node* root, int key) {
    if (root == nullptr)
        return new Node(key);

    if (key < root->key)
        root->left = insert(root->left, key);
    else if (key > root->key)
        root->right = insert(root->right, key);
    else
        return root;

    update(root);
    int b = balance(root);

    // LL case
    if (b > 1 && key < root->left->key)
        return rightRotate(root);

    // RR case
    if (b < -1 && key > root->right->key)
        return leftRotate(root);

    // LR case
    if (b > 1 && key > root->left->key) {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }

    // RL case
    if (b < -1 && key < root->right->key) {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

// Find minimum element
Node* findMin(Node* root) {
    while (root->left != nullptr)
        root = root->left;

    return root;
}

// Delete an element
Node* deleteNode(Node* root, int key) {
    if (root == nullptr)
        return root;

    if (key < root->key)
        root->left = deleteNode(root->left, key);

    else if (key > root->key)
        root->right = deleteNode(root->right, key);

    else {
        // Zero or one child
        if (root->left == nullptr ||
            root->right == nullptr) {

            Node* temp = root->left ?
                         root->left : root->right;

            delete root;
            return temp;
        }

        // Two children
        Node* temp = findMin(root->right);

        root->key = temp->key;

        root->right = deleteNode(root->right,
                                 temp->key);
    }

    update(root);
    int b = balance(root);

    // LL case
    if (b > 1 && balance(root->left) >= 0)
        return rightRotate(root);

    // LR case
    if (b > 1 && balance(root->left) < 0) {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }

    // RR case
    if (b < -1 && balance(root->right) <= 0)
        return leftRotate(root);

    // RL case
    if (b < -1 && balance(root->right) > 0) {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

// Inorder traversal
void inorder(Node* root) {
    if (root != nullptr) {
        inorder(root->left);
        cout << root->key << " ";
        inorder(root->right);
    }
}

int main() {
    Node* root = nullptr;
    int n, key;

    cout << "Enter number of elements: ";
    cin >> n;

    for (int i = 0; i < n; i++) {
        cout << "Enter element: ";
        cin >> key;
        root = insert(root, key);
    }

    cout << "\nBefore deletion: ";
    inorder(root);

    cout << "\nEnter element to delete: ";
    cin >> key;

    root = deleteNode(root, key);

    cout << "After deletion: ";
    inorder(root);

    return 0;
}