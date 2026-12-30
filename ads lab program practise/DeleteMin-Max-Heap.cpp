#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

class DeleteMinMaxHeap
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

    // Move element upward on Min level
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

    // Move element upward on Max level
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

    // Maintain heap property after insertion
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

    // Restore heap property after deletion
    void percolateDown(int i)
    {
        int n = heap.size();

        while (true)
        {
            bool isMin = (getLevel(i) % 2 == 0);
            int m = i;

            // Check children and grandchildren
            int candidates[] = {
                2*i+1, 2*i+2,
                4*i+3, 4*i+4,
                4*i+5, 4*i+6
            };

            for (int j : candidates)
            {
                if (j < n)
                {
                    if (isMin && heap[j] < heap[m])
                        m = j;

                    if (!isMin && heap[j] > heap[m])
                        m = j;
                }
            }

            if (m == i)
                break;

            // If selected node is a grandchild
            if (m >= 4*i + 3)
            {
                swap(heap[i], heap[m]);

                int p = parent(m);

                // Correct parent relationship
                if (isMin && heap[m] > heap[p])
                    swap(heap[m], heap[p]);

                else if (!isMin && heap[m] < heap[p])
                    swap(heap[m], heap[p]);

                i = m;
            }
            else
            {
                // Selected node is a child
                swap(heap[i], heap[m]);
                break;
            }
        }
    }

public:

    // Insert element
    void insert(int element)
    {
        heap.push_back(element);

        percolateUp(heap.size() - 1);
    }

    // Delete particular element
    void deleteElement(int element)
    {
        auto it = find(heap.begin(),
                       heap.end(), element);

        if (it == heap.end())
        {
            cout << "Element not found in heap" << endl;
            return;
        }

        int index = it - heap.begin();

        // Replace with last element
        heap[index] = heap.back();

        // Remove last element
        heap.pop_back();

        // Restore Min-Max Heap property
        if (index < heap.size())
        {
            percolateUp(index);
            percolateDown(index);
        }

        cout << "Element deleted successfully" << endl;
    }

    // Display heap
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
    DeleteMinMaxHeap deleteMinMaxHeap;

    int n, element, delElement;

    cout << "Enter number of elements: ";
    cin >> n;

    for (int i = 0; i < n; i++)
    {
        cout << "Enter element: ";
        cin >> element;

        deleteMinMaxHeap.insert(element);
    }

    cout << "\nMin-Max Heap: ";
    deleteMinMaxHeap.printHeap();

    cout << "\nEnter element to delete: ";
    cin >> delElement;

    deleteMinMaxHeap.deleteElement(delElement);

    cout << "\nMin-Max Heap after deletion: ";
    deleteMinMaxHeap.printHeap();

    return 0;
}