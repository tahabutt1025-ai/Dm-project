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

#include "sorting_algorithms.h"

/* ---------- Main Function ---------- */
int main() 
{
    int option;
    int arr[50];
    int size;
    do{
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
            mergeSort(arr, 0, size - 1); 
                break;
        case 5: 
            quickSort(arr, 0, size - 1); 
                break;
        case 6:
        cout<<"Existing Program! Good Bye";
        return 0;
        default:
            cout << "Invalid option!\n";
            return 0;
            
    }
    

    clock_t end = clock();
    double timeTaken = double(end - start) / CLOCKS_PER_SEC * 1000;
    cout << "\nSorted Array:\n";
    displayArray(arr, size);
    cout << "Total Comparisons: " << comparisonCount << endl;
    cout << "Execution Time: " << timeTaken << " ms\n";
     }while(option!=6);

    return 0;
}
