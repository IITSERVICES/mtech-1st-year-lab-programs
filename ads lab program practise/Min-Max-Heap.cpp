#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

class MinMaxHeap
{
private:
    vector<int> heap;

    // Get parent index
    int parent(int i)
    {
        return (i - 1) / 2;
    }

    // Find the level of a node
    int getLevel(int i)
    {
        int level = 0;

        while (i > 0)
        {
            i = parent(i);
            level++;
        }

        return level;
    }

    // Move element upward on Min levels
    void bubbleUpMin(int i)
    {
        while (i >= 3)
        {
            int gp = parent(parent(i));

            if (heap[i] < heap[gp])
            {
                swap(heap[i], heap[gp]);
                i = gp;
            }
            else
                break;
        }
    }

    // Move element upward on Max levels
    void bubbleUpMax(int i)
    {
        while (i >= 3)
        {
            int gp = parent(parent(i));

            if (heap[i] > heap[gp])
            {
                swap(heap[i], heap[gp]);
                i = gp;
            }
            else
                break;
        }
    }

    // Maintain Min-Max Heap property
    void percolateUp(int i)
    {
        if (i == 0)
            return;

        int p = parent(i);

        // Even level - Min level
        if (getLevel(i) % 2 == 0)
        {
            if (heap[i] > heap[p])
            {
                swap(heap[i], heap[p]);
                bubbleUpMax(p);
            }
            else
            {
                bubbleUpMin(i);
            }
        }

        // Odd level - Max level
        else
        {
            if (heap[i] < heap[p])
            {
                swap(heap[i], heap[p]);
                bubbleUpMin(p);
            }
            else
            {
                bubbleUpMax(i);
            }
        }
    }

public:

    // Insert element into Min-Max Heap
    void insert(int element)
    {
        heap.push_back(element);

        percolateUp(heap.size() - 1);
    }

    // Display heap elements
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
    MinMaxHeap minMaxHeap;

    int n, element;

    cout << "Enter number of elements: ";
    cin >> n;

    for (int i = 0; i < n; i++)
    {
        cout << "Enter element: ";
        cin >> element;

        minMaxHeap.insert(element);
    }

    cout << "Min-Max Heap: ";
    minMaxHeap.printHeap();

    return 0;
}