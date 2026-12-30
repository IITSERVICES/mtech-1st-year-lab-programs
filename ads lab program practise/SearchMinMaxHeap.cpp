#include <iostream>
#include <vector>
using namespace std;

class SearchMinMaxHeap
{
private:
    vector<int> heap;

    // Left child index
    int leftChild(int i)
    {
        return 2 * i + 1;
    }

    // Right child index
    int rightChild(int i)
    {
        return 2 * i + 2;
    }

    // Check whether the level is a Min level
    bool isMinLevel(int i)
    {
        int level = 0;

        while (i > 0)
        {
            i = (i - 1) / 2;
            level++;
        }

        return level % 2 == 0;
    }

    // Swap two elements
    void swapElements(int i, int j)
    {
        int temp = heap[i];
        heap[i] = heap[j];
        heap[j] = temp;
    }

    // Move element up in Min level
    void bubbleUpMin(int i)
    {
        while (i >= 3)
        {
            int grandparent = (i - 3) / 4;

            if (heap[i] < heap[grandparent])
            {
                swapElements(i, grandparent);
                i = grandparent;
            }
            else
                break;
        }
    }

    // Move element up in Max level
    void bubbleUpMax(int i)
    {
        while (i >= 3)
        {
            int grandparent = (i - 3) / 4;

            if (heap[i] > heap[grandparent])
            {
                swapElements(i, grandparent);
                i = grandparent;
            }
            else
                break;
        }
    }

    // Maintain Min-Max Heap property
    void bubbleUp(int i)
    {
        if (i == 0)
            return;

        int parent = (i - 1) / 2;

        if (isMinLevel(i))
        {
            if (heap[i] > heap[parent])
            {
                swapElements(i, parent);
                bubbleUpMax(parent);
            }
            else
                bubbleUpMin(i);
        }
        else
        {
            if (heap[i] < heap[parent])
            {
                swapElements(i, parent);
                bubbleUpMin(parent);
            }
            else
                bubbleUpMax(i);
        }
    }

    // Helper function for searching
    bool searchUtil(int index, int key)
    {
        // Check heap boundary
        if (index >= heap.size())
            return false;

        // Key found
        if (heap[index] == key)
            return true;

        // Search left subtree
        if (searchUtil(leftChild(index), key))
            return true;

        // Search right subtree
        if (searchUtil(rightChild(index), key))
            return true;

        return false;
    }

public:

    // Insert element into Min-Max Heap
    void insert(int element)
    {
        heap.push_back(element);

        bubbleUp(heap.size() - 1);
    }

    // Search for a key element
    bool search(int key)
    {
        return searchUtil(0, key);
    }

    // Print Min-Max Heap
    void printHeap()
    {
        for (int i = 0; i < heap.size(); i++)
        {
            cout << heap[i] << " ";
        }

        cout << endl;
    }
};

int main()
{
    SearchMinMaxHeap minMaxHeap;

    int n, element, key;

    cout << "Enter number of elements: ";
    cin >> n;

    // Insert elements dynamically
    for (int i = 0; i < n; i++)
    {
        cout << "Enter element: ";
        cin >> element;

        minMaxHeap.insert(element);
    }

    cout << "\nMin-Max Heap: ";
    minMaxHeap.printHeap();

    // Search for a key
    cout << "\nEnter key element to search: ";
    cin >> key;

    if (minMaxHeap.search(key))
    {
        cout << key << " is found in the Min-Max Heap." << endl;
    }
    else
    {
        cout << key << " is not found in the Min-Max Heap." << endl;
    }

    return 0;
}