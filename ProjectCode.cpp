/*
Project: Sorting Algorithm Visualizer
Course: Discrete Mathematics
Author: Taha Butt & Rehan Ullah Khan

Description:
This program visualizes different sorting algorithms step by step.
It also measures execution time and counts comparisons.

Algorithms Included:
1. Bubble Sort
2. Selection Sort
3. Insertion Sort
4. Merge Sort
5. Quick Sort
*/

#include <iostream>
#include <ctime>
#include <cstdlib>
#include <limits>
#include <stdexcept>

using namespace std;

/* ---------- Constants ---------- */
const int MAX_ARRAY_SIZE = 50;

/* ---------- Global Variables ---------- */
int comparisonCount = 0;

/* ---------- Helper Functions ---------- */

// Read an integer from stdin, re-prompting on invalid (non-integer) input
int readInt(const char *prompt)
{
    int value;
    while (true)
    {
        cout << prompt;
        if (cin >> value)
            return value;
        cerr << "Error: expected an integer. Please try again.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// Display array elements
void displayArray(int arr[], int size) 
{
    for (int i = 0; i < size; i++)
        cout << arr[i] << " ";
    cout << endl;
}

// Swap two values
void exchange(int &x, int &y) 
{
    int temp = x;
    x = y;
    y = temp;
}

/* ---------- Bubble Sort ---------- */
/*
Best Case: O(n)
Worst Case: O(n^2)
*/
void bubbleSort(int arr[], int size) 
{
    comparisonCount = 0;
    cout << "\nBubble Sort Visualization:\n";
    for (int i = 0; i < size - 1; i++) 
    {
        for (int j = 0; j < size - i - 1; j++) 
        {
            comparisonCount++;
            if (arr[j] > arr[j + 1]) 
            {
                exchange(arr[j], arr[j + 1]);
                displayArray(arr, size);
            }
        }
    }
}

/* ---------- Selection Sort ---------- */
/*
Time Complexity: O(n^2)
*/
void selectionSort(int arr[], int size) 
{
    comparisonCount = 0;
    cout << "\nSelection Sort Visualization:\n";
    for (int i = 0; i < size - 1; i++) 
    {
        int smallest = i;
        for (int j = i + 1; j < size; j++) 
        {
            comparisonCount++;
            if (arr[j] < arr[smallest])
                smallest = j;
        }
        exchange(arr[i], arr[smallest]);
        displayArray(arr, size);
    }
}

/* ---------- Insertion Sort ---------- */
/*
Best Case: O(n)
Worst Case: O(n^2)
*/
void insertionSort(int arr[], int size) 
{
    comparisonCount = 0;
    cout << "\nInsertion Sort Visualization:\n";
    for (int i = 1; i < size; i++) 
    {
        int current = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > current) 
        {
            comparisonCount++;
            arr[j + 1] = arr[j];
            j--;
            displayArray(arr, size);
        }
        arr[j + 1] = current;
    }
}

/* ---------- Merge Sort ---------- */
/*
Time Complexity: O(n log n)
*/
void mergeArrays(int arr[], int left, int mid, int right, int totalSize) 
{
    if (left < 0 || mid < left || right < mid || right >= totalSize)
    {
        cerr << "Error: mergeArrays called with out-of-range indices ("
             << left << ", " << mid << ", " << right << ").\n";
        return;
    }

    int n1 = mid - left + 1;
    int n2 = right - mid;

    int *L = NULL;
    int *R = NULL;
    try
    {
        L = new int[n1];
        R = new int[n2];
    }
    catch (const bad_alloc &e)
    {
        cerr << "Error: memory allocation failed in mergeArrays: "
             << e.what() << "\n";
        delete[] L;
        return;
    }

    for (int i = 0; i < n1; i++)
        L[i] = arr[left + i];
    for (int j = 0; j < n2; j++)
        R[j] = arr[mid + 1 + j];

    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) 
    {
        comparisonCount++;
        if (L[i] <= R[j])
            arr[k++] = L[i++];
        else
            arr[k++] = R[j++];
        displayArray(arr, totalSize);
    }
    while (i < n1)
        arr[k++] = L[i++];
    while (j < n2)
        arr[k++] = R[j++];

    delete[] L;
    delete[] R;
}

void mergeSort(int arr[], int left, int right, int totalSize) 
{
    if (left < 0 || right >= totalSize)
    {
        cerr << "Error: mergeSort called with out-of-range indices ("
             << left << ", " << right << ").\n";
        return;
    }
    if (left < right) 
    {
        int mid = left + (right - left) / 2;
        mergeSort(arr, left, mid, totalSize);
        mergeSort(arr, mid + 1, right, totalSize);
        mergeArrays(arr, left, mid, right, totalSize);
    }
}

/* ---------- Quick Sort ---------- */
/*
Best Case: O(n log n)
Worst Case: O(n^2)
*/
int partitionArray(int arr[], int low, int high, int totalSize) 
{
    int pivot = arr[high];
    int index = low - 1;
    for (int j = low; j < high; j++) 
    {
        comparisonCount++;
        if (arr[j] < pivot) 
        {
            index++;
            exchange(arr[index], arr[j]);
            displayArray(arr, totalSize);
        }
    }
    exchange(arr[index + 1], arr[high]);
    return index + 1;
}

void quickSort(int arr[], int low, int high, int totalSize) 
{
    if (low < 0 || high >= totalSize)
    {
        cerr << "Error: quickSort called with out-of-range indices ("
             << low << ", " << high << ").\n";
        return;
    }
    if (low < high) 
    {
        int pivotIndex = partitionArray(arr, low, high, totalSize);
        quickSort(arr, low, pivotIndex - 1, totalSize);
        quickSort(arr, pivotIndex + 1, high, totalSize);
    }
}

/* ---------- Main Function ---------- */
int main() 
{
    int option;
    int arr[MAX_ARRAY_SIZE];
    int size;

    do
    {
        cout << "===== Sorting Algorithm Visualizer =====\n";

        // Validate array size
        while (true)
        {
            size = readInt("Enter number of elements (1-50): ");
            if (size >= 1 && size <= MAX_ARRAY_SIZE)
                break;
            cerr << "Error: size must be between 1 and " << MAX_ARRAY_SIZE
                 << ". You entered " << size << ".\n";
        }

        cout << "Enter elements:\n";
        for (int i = 0; i < size; i++)
            arr[i] = readInt("");

        cout << "\nOriginal Array:\n";
        displayArray(arr, size);

        cout << "\nSelect Algorithm:\n";
        cout << "1. Bubble Sort\n";
        cout << "2. Selection Sort\n";
        cout << "3. Insertion Sort\n";
        cout << "4. Merge Sort\n";
        cout << "5. Quick Sort\n";
        cout << "6. Exit\n";

        option = readInt("Choice: ");

        if (option == 6)
        {
            cout << "Exiting Program! Good Bye\n";
            return 0;
        }

        if (option < 1 || option > 5)
        {
            cerr << "Error: invalid option " << option
                 << ". Please choose 1-6.\n\n";
            continue;
        }

        clock_t start = clock();
        switch (option) 
        {
            case 1: 
                bubbleSort(arr, size);
                break;
            case 2: 
                selectionSort(arr, size); 
                break;
            case 3: 
                insertionSort(arr, size); 
                break;
            case 4: 
                mergeSort(arr, 0, size - 1, size); 
                break;
            case 5: 
                quickSort(arr, 0, size - 1, size); 
                break;
        }

        clock_t end = clock();
        double timeTaken = double(end - start) / CLOCKS_PER_SEC * 1000;
        cout << "\nSorted Array:\n";
        displayArray(arr, size);
        cout << "Total Comparisons: " << comparisonCount << endl;
        cout << "Execution Time: " << timeTaken << " ms\n\n";
    } while (option != 6);

    return 0;
}
