
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// Heapify a subtree rooted at index root
void heapify(vector<int>& arr, int n, int root)
{
    int largest = root;

    int left = 2 * root + 1;
    int right = 2 * root + 2;

    // Check if left child is greater than root
    if (left < n && arr[left] > arr[largest])
    {
        largest = left;
    }

    // Check if right child is greater than largest
    if (right < n && arr[right] > arr[largest])
    {
        largest = right;
    }

    // If largest is not root, swap
    if (largest != root)
    {
        swap(arr[root], arr[largest]);

        // Recursively heapify affected subtree
        heapify(arr, n, largest);
    }
}

// Function to perform Heap Sort
void heapSort(vector<int>& arr)
{
    int n = arr.size();

    // Build Max Heap
    for (int i = n / 2 - 1; i >= 0; i--)
    {
        heapify(arr, n, i);
    }

    // Extract elements one by one
    for (int i = n - 1; i > 0; i--)
    {
        // Move largest element to the end
        swap(arr[0], arr[i]);

        // Heapify the reduced heap
        heapify(arr, i, 0);
    }
}

// Function to print array
void printArray(const vector<int>& arr)
{
    for (int num : arr)
    {
        cout << num << " ";
    }
    cout << endl;
}

int main()
{
    int n;

    cout << "Enter number of elements: ";
    cin >> n;

    vector<int> arr(n);

    cout << "Enter " << n << " elements: ";

    for (int i = 0; i < n; i++)
    {
        cin >> arr[i];
    }

    cout << "Original array: ";
    printArray(arr);

    heapSort(arr);

    cout << "Sorted array: ";
    printArray(arr);

    return 0;
}
