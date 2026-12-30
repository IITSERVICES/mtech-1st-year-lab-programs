
#include <iostream>
#include <vector>
using namespace std;

const int MAX_KEYS = 3;

struct Node
{
    vector<int> keys;
    vector<Node*> child;
    bool leaf;

    Node(bool l) : leaf(l) {}
};

// Find predecessor
int predecessor(Node* p)
{
    while (!p->leaf)
        p = p->child.back();

    return p->keys.back();
}

// Find successor
int successor(Node* p)
{
    while (!p->leaf)
        p = p->child[0];

    return p->keys[0];
}

// Merge nodes
void merge(Node* p, int i)
{
    Node* a = p->child[i];
    Node* b = p->child[i + 1];

    a->keys.push_back(p->keys[i]);

    for (int x : b->keys)
        a->keys.push_back(x);

    if (!a->leaf)
        for (Node* x : b->child)
            a->child.push_back(x);

    p->keys.erase(p->keys.begin() + i);
    p->child.erase(p->child.begin() + i + 1);

    delete b;
}

// Borrow from left sibling
void borrowLeft(Node* p, int i)
{
    Node* a = p->child[i];
    Node* b = p->child[i - 1];

    a->keys.insert(a->keys.begin(), p->keys[i - 1]);
    p->keys[i - 1] = b->keys.back();
    b->keys.pop_back();

    if (!a->leaf)
    {
        a->child.insert(a->child.begin(), b->child.back());
        b->child.pop_back();
    }
}

// Borrow from right sibling
void borrowRight(Node* p, int i)
{
    Node* a = p->child[i];
    Node* b = p->child[i + 1];

    a->keys.push_back(p->keys[i]);
    p->keys[i] = b->keys.front();
    b->keys.erase(b->keys.begin());

    if (!a->leaf)
    {
        a->child.push_back(b->child.front());
        b->child.erase(b->child.begin());
    }
}

// Fill child
void fill(Node* p, int i)
{
    if (i > 0 && p->child[i - 1]->keys.size() > 1)
        borrowLeft(p, i);

    else if (i < p->keys.size() &&
             p->child[i + 1]->keys.size() > 1)
        borrowRight(p, i);

    else if (i < p->keys.size())
        merge(p, i);

    else
        merge(p, i - 1);
}

void deleteKey(Node* p, int key);

// Delete from internal node
void removeInternal(Node* p, int i)
{
    int key = p->keys[i];

    if (p->child[i]->keys.size() > 1)
    {
        int x = predecessor(p->child[i]);
        p->keys[i] = x;
        deleteKey(p->child[i], x);
    }
    else if (p->child[i + 1]->keys.size() > 1)
    {
        int x = successor(p->child[i + 1]);
        p->keys[i] = x;
        deleteKey(p->child[i + 1], x);
    }
    else
    {
        merge(p, i);
        deleteKey(p->child[i], key);
    }
}

// Main deletion function
void deleteKey(Node* p, int key)
{
    int i = 0;

    while (i < p->keys.size() && key > p->keys[i])
        i++;

    if (i < p->keys.size() && p->keys[i] == key)
    {
        if (p->leaf)
            p->keys.erase(p->keys.begin() + i);
        else
            removeInternal(p, i);
    }
    else
    {
        if (p->leaf)
        {
            cout << "Element not found\n";
            return;
        }

        if (p->child[i]->keys.size() == 1)
            fill(p, i);

        if (i > p->keys.size())
            deleteKey(p->child[i - 1], key);
        else
            deleteKey(p->child[i], key);
    }
}

// Display B-Tree
void display(Node* p)
{
    if (p == NULL)
        return;

    int i;

    for (i = 0; i < p->keys.size(); i++)
    {
        if (!p->leaf)
            display(p->child[i]);

        cout << p->keys[i] << " ";
    }

    if (!p->leaf)
        display(p->child[i]);
}

int main()
{
    Node* root = new Node(false);

    root->keys = {20, 40, 60};

    Node* a = new Node(true);
    Node* b = new Node(true);
    Node* c = new Node(true);
    Node* d = new Node(true);

    a->keys = {10, 15};
    b->keys = {25};
    c->keys = {45};
    d->keys = {65, 70};

    root->child = {a, b, c, d};

    int key;

    cout << "B-Tree before deletion:\n";
    display(root);

    cout << "\nEnter element to delete: ";
    cin >> key;

    deleteKey(root, key);

    if (root->keys.empty())
    {
        Node* temp = root;
        root = root->leaf ? NULL : root->child[0];
        delete temp;
    }

    cout << "\nB-Tree after deletion:\n";
    display(root);

    return 0;
}
