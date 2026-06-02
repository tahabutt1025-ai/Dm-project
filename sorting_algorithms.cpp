/*
 * sorting_algorithms.cpp
 * Implementations of sorting algorithms, extracted from ProjectCode.cpp
 * so they can be linked into both the main program and the test suite.
 */

#include "sorting_algorithms.h"

/* ---------- Global Variables ---------- */
int comparisonCount = 0;

/* ---------- Helper Functions ---------- */
void displayArray(int arr[], int size)
{
    for (int i = 0; i < size; i++)
        cout << arr[i] << " ";
    cout << endl;
}

void exchange(int &x, int &y)
{
    int temp = x;
    x = y;
    y = temp;
}

/* ---------- Bubble Sort ---------- */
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
void mergeArrays(int arr[], int left, int mid, int right)
{
    int n1 = mid - left + 1;
    int n2 = right - mid;
    int *L = new int[n1];
    int *R = new int[n2];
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
        displayArray(arr, right + 1);
    }
    while (i < n1)
        arr[k++] = L[i++];
    while (j < n2)
        arr[k++] = R[j++];
    delete[] L;
    delete[] R;
}

void mergeSort(int arr[], int left, int right)
{
    if (left < right)
    {
        int mid = (left + right) / 2;
        mergeSort(arr, left, mid);
        mergeSort(arr, mid + 1, right);
        mergeArrays(arr, left, mid, right);
    }
}

/* ---------- Quick Sort ---------- */
int partitionArray(int arr[], int low, int high)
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
            displayArray(arr, high + 1);
        }
    }
    exchange(arr[index + 1], arr[high]);
    return index + 1;
}

void quickSort(int arr[], int low, int high)
{
    if (low < high)
    {
        int pivotIndex = partitionArray(arr, low, high);
        quickSort(arr, low, pivotIndex - 1);
        quickSort(arr, pivotIndex + 1, high);
    }
}
