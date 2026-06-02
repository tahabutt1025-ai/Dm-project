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
#include <string>

using namespace std;

/* ---------- Global Variables ---------- */
int comparisonCount = 0;

/* ---------- Shared Utilities ---------- */

// Reset the comparison counter
void resetComparisons() {
    comparisonCount = 0;
}

// Counted comparison helpers: auto-increment comparisonCount
bool isGreater(int a, int b) {
    comparisonCount++;
    return a > b;
}

bool isLess(int a, int b) {
    comparisonCount++;
    return a < b;
}

bool isLessOrEqual(int a, int b) {
    comparisonCount++;
    return a <= b;
}

// Display array elements
void displayArray(int arr[], int size) {
    for (int i = 0; i < size; i++)
        cout << arr[i] << " ";
    cout << endl;
}

// Swap two values
void exchange(int &x, int &y) {
    int temp = x;
    x = y;
    y = temp;
}

// Initialize a sort: reset counter and print header
void initSort(const string& algorithmName) {
    resetComparisons();
    cout << "\n" << algorithmName << " Visualization:\n";
}

// Print sort results: sorted array, comparison count, and execution time
void printResults(int arr[], int size, clock_t startTime) {
    clock_t endTime = clock();
    double timeTaken = double(endTime - startTime) / CLOCKS_PER_SEC * 1000;
    cout << "\nSorted Array:\n";
    displayArray(arr, size);
    cout << "Total Comparisons: " << comparisonCount << endl;
    cout << "Execution Time: " << timeTaken << " ms\n";
}

/* ---------- Bubble Sort ---------- */
/*
Best Case: O(n)
Worst Case: O(n^2)
*/
void bubbleSort(int arr[], int size) {
    initSort("Bubble Sort");
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (isGreater(arr[j], arr[j + 1])) {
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
void selectionSort(int arr[], int size) {
    initSort("Selection Sort");
    for (int i = 0; i < size - 1; i++) {
        int smallest = i;
        for (int j = i + 1; j < size; j++) {
            if (isLess(arr[j], arr[smallest]))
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
void insertionSort(int arr[], int size) {
    initSort("Insertion Sort");
    for (int i = 1; i < size; i++) {
        int current = arr[i];
        int j = i - 1;
        while (j >= 0 && isGreater(arr[j], current)) {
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
void mergeArrays(int arr[], int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;
    int *L = new int[n1];
    int *R = new int[n2];
    for (int i = 0; i < n1; i++)
        L[i] = arr[left + i];
    for (int j = 0; j < n2; j++)
        R[j] = arr[mid + 1 + j];
    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        if (isLessOrEqual(L[i], R[j]))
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

void mergeSortHelper(int arr[], int left, int right) {
    if (left < right) {
        int mid = (left + right) / 2;
        mergeSortHelper(arr, left, mid);
        mergeSortHelper(arr, mid + 1, right);
        mergeArrays(arr, left, mid, right);
    }
}

void mergeSort(int arr[], int size) {
    initSort("Merge Sort");
    mergeSortHelper(arr, 0, size - 1);
}

/* ---------- Quick Sort ---------- */
/*
Best Case: O(n log n)
Worst Case: O(n^2)
*/
int partitionArray(int arr[], int low, int high) {
    int pivot = arr[high];
    int index = low - 1;
    for (int j = low; j < high; j++) {
        if (isLess(arr[j], pivot)) {
            index++;
            exchange(arr[index], arr[j]);
            displayArray(arr, high + 1);
        }
    }
    exchange(arr[index + 1], arr[high]);
    return index + 1;
}

void quickSortHelper(int arr[], int low, int high) {
    if (low < high) {
        int pivotIndex = partitionArray(arr, low, high);
        quickSortHelper(arr, low, pivotIndex - 1);
        quickSortHelper(arr, pivotIndex + 1, high);
    }
}

void quickSort(int arr[], int size) {
    initSort("Quick Sort");
    quickSortHelper(arr, 0, size - 1);
}

/* ---------- Main Function ---------- */
int main() {
    int option;
    int arr[50];
    int size;
    do {
        cout << "===== Sorting Algorithm Visualizer =====\n";
        cout << "Enter number of elements (max 50): ";
        cin >> size;
        cout << "Enter elements:\n";
        for (int i = 0; i < size; i++)
            cin >> arr[i];
        cout << "\nOriginal Array:\n";
        displayArray(arr, size);

        cout << "\nSelect Algorithm:\n";
        cout << "1. Bubble Sort\n";
        cout << "2. Selection Sort\n";
        cout << "3. Insertion Sort\n";
        cout << "4. Merge Sort\n";
        cout << "5. Quick Sort\n";
        cout << "6. Exit\n";
        cout << "Choice: ";
        cin >> option;

        clock_t start = clock();
        switch (option) {
            case 1: bubbleSort(arr, size); break;
            case 2: selectionSort(arr, size); break;
            case 3: insertionSort(arr, size); break;
            case 4: mergeSort(arr, size); break;
            case 5: quickSort(arr, size); break;
            case 6:
                cout << "Exiting Program! Good Bye\n";
                return 0;
            default:
                cout << "Invalid option!\n";
                continue;
        }

        printResults(arr, size, start);
    } while (option != 6);

    return 0;
}
