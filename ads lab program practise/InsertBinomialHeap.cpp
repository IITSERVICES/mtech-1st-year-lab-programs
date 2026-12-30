
#include <iostream>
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

// Merge two binomial heaps based on degree
Node* mergeBinomialHeaps(Node* h1, Node* h2)
{
    if (h1 == nullptr)
        return h2;

    if (h2 == nullptr)
        return h1;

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
        {
            head = temp;
            tail = temp;
        }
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

// Make one binomial tree a child of another
void linkTrees(Node* y, Node* z)
{
    y->parent = z;
    y->sibling = z->child;
    z->child = y;
    z->degree++;
}

// Union of two binomial heaps
Node* unionBinomialHeaps(Node* h1, Node* h2)
{
    Node* head = mergeBinomialHeaps(h1, h2);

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
        else
        {
            if (curr->key <= next->key)
            {
                curr->sibling = next->sibling;
                linkTrees(next, curr);
            }
            else
            {
                if (prev == nullptr)
                    head = next;
                else
                    prev->sibling = next;

                linkTrees(curr, next);
                curr = next;
            }
        }

        next = curr->sibling;
    }

    return head;
}

// Insert an element into Binomial Heap
Node* insertIntoBinomialHeap(Node* heap, int key)
{
    Node* newNode = new Node(key);

    return unionBinomialHeaps(heap, newNode);
}

// Display Binomial Heap
void printBinomialHeap(Node* heap)
{
    while (heap != nullptr)
    {
        cout << "\nB" << heap->degree << ": ";

        cout << heap->key << " ";

        printBinomialHeap(heap->child);

        heap = heap->sibling;
    }
}

int main()
{
    Node* binomialHeap = nullptr;

    int n, key;

    cout << "Enter number of elements: ";
    cin >> n;

    for (int i = 0; i < n; i++)
    {
        cout << "Enter element: ";
        cin >> key;

        binomialHeap =
            insertIntoBinomialHeap(binomialHeap, key);
    }

    cout << "\nBinomial Heap:";
    printBinomialHeap(binomialHeap);

    cout << endl;

    return 0;
}
