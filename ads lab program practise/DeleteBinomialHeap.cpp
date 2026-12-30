
#include <iostream>
#include <limits>
using namespace std;

// Structure of a Binomial Heap Node
struct Node
{
    int key;
    int degree;
    Node* parent;
    Node* child;
    Node* sibling;

    Node(int k)
    {
        key = k;
        degree = 0;
        parent = nullptr;
        child = nullptr;
        sibling = nullptr;
    }
};

// Merge two Binomial Heap root lists
Node* mergeHeaps(Node* h1, Node* h2)
{
    if (h1 == nullptr) return h2;
    if (h2 == nullptr) return h1;

    Node* head = nullptr;
    Node* tail = nullptr;

    while (h1 != nullptr && h2 != nullptr)
    {
        Node* temp;

        if (h1->degree <= h2->degree)
        {
            temp = h1;
            h1 = h1->sibling;
        }
        else
        {
            temp = h2;
            h2 = h2->sibling;
        }

        if (head == nullptr)
            head = tail = temp;
        else
        {
            tail->sibling = temp;
            tail = temp;
        }
    }

    if (h1 != nullptr)
        tail->sibling = h1;
    else
        tail->sibling = h2;

    return head;
}

// Link two Binomial Trees
void linkTree(Node* y, Node* z)
{
    y->parent = z;
    y->sibling = z->child;
    z->child = y;
    z->degree++;
}

// Union two Binomial Heaps
Node* unionHeaps(Node* h1, Node* h2)
{
    Node* head = mergeHeaps(h1, h2);

    if (head == nullptr)
        return nullptr;

    Node* prev = nullptr;
    Node* curr = head;
    Node* next = curr->sibling;

    while (next != nullptr)
    {
        if (curr->degree != next->degree ||
            (next->sibling != nullptr &&
             next->sibling->degree == curr->degree))
        {
            prev = curr;
            curr = next;
        }
        else if (curr->key <= next->key)
        {
            curr->sibling = next->sibling;
            linkTree(next, curr);
        }
        else
        {
            if (prev == nullptr)
                head = next;
            else
                prev->sibling = next;

            linkTree(curr, next);
            curr = next;
        }

        next = curr->sibling;
    }

    return head;
}

// Insert an element
Node* insert(Node* heap, int key)
{
    Node* newNode = new Node(key);

    return unionHeaps(heap, newNode);
}

// Search for an element
Node* search(Node* heap, int key)
{
    if (heap == nullptr)
        return nullptr;

    if (heap->key == key)
        return heap;

    Node* result = search(heap->child, key);

    if (result != nullptr)
        return result;

    return search(heap->sibling, key);
}

// Decrease Key
void decreaseKey(Node* node, int newKey)
{
    node->key = newKey;

    Node* parent = node->parent;

    while (parent != nullptr && node->key < parent->key)
    {
        swap(node->key, parent->key);

        node = parent;
        parent = node->parent;
    }
}

// Reverse the child list
Node* reverseSiblings(Node* node)
{
    Node* prev = nullptr;

    while (node != nullptr)
    {
        Node* next = node->sibling;

        node->sibling = prev;
        node->parent = nullptr;

        prev = node;
        node = next;
    }

    return prev;
}

// Extract Minimum Element
Node* extractMin(Node*& heap)
{
    if (heap == nullptr)
        return nullptr;

    Node* minNode = heap;
    Node* minPrev = nullptr;

    Node* prev = nullptr;
    Node* curr = heap;

    while (curr != nullptr)
    {
        if (curr->key < minNode->key)
        {
            minNode = curr;
            minPrev = prev;
        }

        prev = curr;
        curr = curr->sibling;
    }

    if (minPrev != nullptr)
        minPrev->sibling = minNode->sibling;
    else
        heap = minNode->sibling;

    Node* children = reverseSiblings(minNode->child);

    heap = unionHeaps(heap, children);

    minNode->child = nullptr;
    delete minNode;

    return heap;
}

// Delete an element
Node* deleteNode(Node* heap, int key)
{
    Node* node = search(heap, key);

    if (node == nullptr)
    {
        cout << "Element not found!" << endl;
        return heap;
    }

    decreaseKey(node, numeric_limits<int>::min());

    return extractMin(heap);
}

// Print a single Binomial Tree
void printTree(Node* root, int level = 0)
{
    if (root == nullptr)
        return;

    for (int i = 0; i < level; i++)
        cout << "    ";

    cout << root->key << endl;

    Node* temp = root->child;

    while (temp != nullptr)
    {
        printTree(temp, level + 1);
        temp = temp->sibling;
    }
}

// Display Binomial Heap
void display(Node* heap)
{
    while (heap != nullptr)
    {
        cout << "\nB" << heap->degree << ":\n";

        printTree(heap);

        heap = heap->sibling;
    }
}

// Main Function
int main()
{
    Node* heap = nullptr;

    int n, key;

    cout << "Enter number of elements: ";
    cin >> n;

    // Insert elements
    for (int i = 0; i < n; i++)
    {
        cout << "Enter element: ";
        cin >> key;

        heap = insert(heap, key);
    }

    // Display before deletion
    cout << "\nBinomial Heap before deletion:\n";
    display(heap);

    // Delete an element
    cout << "\nEnter element to delete: ";
    cin >> key;

    heap = deleteNode(heap, key);

    // Display after deletion
    cout << "\nBinomial Heap after deletion:\n";
    display(heap);

    cout << endl;

    return 0;
}
