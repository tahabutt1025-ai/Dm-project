/*
 * test_sorting.cpp
 * Unit tests for sorting algorithms using Google Test.
 *
 * Covers: exchange, displayArray, bubbleSort, selectionSort,
 *         insertionSort, mergeSort, quickSort, partitionArray
 *
 * Test categories per algorithm:
 *   - Already sorted input
 *   - Reverse sorted input
 *   - Random / unsorted input
 *   - Array with duplicate values
 *   - Single element array
 *   - Two element array
 *   - Negative numbers
 *   - Comparison count sanity check
 */

#include <gtest/gtest.h>
#include <algorithm>
#include <sstream>
#include "../sorting_algorithms.h"

// Redirect cout during sorting to suppress visualization output
class SuppressCout {
public:
    SuppressCout() : old_(cout.rdbuf(buffer_.rdbuf())) {}
    ~SuppressCout() { cout.rdbuf(old_); }
    std::string str() const { return buffer_.str(); }
private:
    std::stringstream buffer_;
    std::streambuf *old_;
};

// ==================== exchange ====================

TEST(ExchangeTest, SwapsTwoValues) {
    int a = 3, b = 7;
    exchange(a, b);
    EXPECT_EQ(a, 7);
    EXPECT_EQ(b, 3);
}

TEST(ExchangeTest, SwapSameValue) {
    int a = 5, b = 5;
    exchange(a, b);
    EXPECT_EQ(a, 5);
    EXPECT_EQ(b, 5);
}

TEST(ExchangeTest, SwapNegativeValues) {
    int a = -2, b = -8;
    exchange(a, b);
    EXPECT_EQ(a, -8);
    EXPECT_EQ(b, -2);
}

// ==================== displayArray ====================

TEST(DisplayArrayTest, PrintsCorrectOutput) {
    int arr[] = {1, 2, 3};
    std::stringstream buffer;
    std::streambuf *old = cout.rdbuf(buffer.rdbuf());
    displayArray(arr, 3);
    cout.rdbuf(old);
    EXPECT_EQ(buffer.str(), "1 2 3 \n");
}

TEST(DisplayArrayTest, SingleElement) {
    int arr[] = {42};
    std::stringstream buffer;
    std::streambuf *old = cout.rdbuf(buffer.rdbuf());
    displayArray(arr, 1);
    cout.rdbuf(old);
    EXPECT_EQ(buffer.str(), "42 \n");
}

// ==================== Bubble Sort ====================

TEST(BubbleSortTest, AlreadySorted) {
    SuppressCout suppress;
    int arr[] = {1, 2, 3, 4, 5};
    int expected[] = {1, 2, 3, 4, 5};
    bubbleSort(arr, 5);
    for (int i = 0; i < 5; i++)
        EXPECT_EQ(arr[i], expected[i]);
}

TEST(BubbleSortTest, ReverseSorted) {
    SuppressCout suppress;
    int arr[] = {5, 4, 3, 2, 1};
    bubbleSort(arr, 5);
    for (int i = 0; i < 5; i++)
        EXPECT_EQ(arr[i], i + 1);
}

TEST(BubbleSortTest, UnsortedArray) {
    SuppressCout suppress;
    int arr[] = {3, 1, 4, 1, 5, 9, 2, 6};
    bubbleSort(arr, 8);
    for (int i = 0; i < 7; i++)
        EXPECT_LE(arr[i], arr[i + 1]);
}

TEST(BubbleSortTest, Duplicates) {
    SuppressCout suppress;
    int arr[] = {4, 2, 4, 2, 4};
    bubbleSort(arr, 5);
    int expected[] = {2, 2, 4, 4, 4};
    for (int i = 0; i < 5; i++)
        EXPECT_EQ(arr[i], expected[i]);
}

TEST(BubbleSortTest, SingleElement) {
    SuppressCout suppress;
    int arr[] = {42};
    bubbleSort(arr, 1);
    EXPECT_EQ(arr[0], 42);
}

TEST(BubbleSortTest, TwoElements) {
    SuppressCout suppress;
    int arr[] = {7, 3};
    bubbleSort(arr, 2);
    EXPECT_EQ(arr[0], 3);
    EXPECT_EQ(arr[1], 7);
}

TEST(BubbleSortTest, NegativeNumbers) {
    SuppressCout suppress;
    int arr[] = {-3, -1, -7, -4};
    bubbleSort(arr, 4);
    int expected[] = {-7, -4, -3, -1};
    for (int i = 0; i < 4; i++)
        EXPECT_EQ(arr[i], expected[i]);
}

TEST(BubbleSortTest, ComparisonCountSorted) {
    SuppressCout suppress;
    int arr[] = {1, 2, 3, 4, 5};
    bubbleSort(arr, 5);
    EXPECT_EQ(comparisonCount, 10); // n*(n-1)/2 = 10
}

// ==================== Selection Sort ====================

TEST(SelectionSortTest, AlreadySorted) {
    SuppressCout suppress;
    int arr[] = {1, 2, 3, 4, 5};
    selectionSort(arr, 5);
    for (int i = 0; i < 5; i++)
        EXPECT_EQ(arr[i], i + 1);
}

TEST(SelectionSortTest, ReverseSorted) {
    SuppressCout suppress;
    int arr[] = {5, 4, 3, 2, 1};
    selectionSort(arr, 5);
    for (int i = 0; i < 5; i++)
        EXPECT_EQ(arr[i], i + 1);
}

TEST(SelectionSortTest, UnsortedArray) {
    SuppressCout suppress;
    int arr[] = {64, 25, 12, 22, 11};
    selectionSort(arr, 5);
    int expected[] = {11, 12, 22, 25, 64};
    for (int i = 0; i < 5; i++)
        EXPECT_EQ(arr[i], expected[i]);
}

TEST(SelectionSortTest, Duplicates) {
    SuppressCout suppress;
    int arr[] = {3, 3, 1, 1, 2};
    selectionSort(arr, 5);
    int expected[] = {1, 1, 2, 3, 3};
    for (int i = 0; i < 5; i++)
        EXPECT_EQ(arr[i], expected[i]);
}

TEST(SelectionSortTest, SingleElement) {
    SuppressCout suppress;
    int arr[] = {99};
    selectionSort(arr, 1);
    EXPECT_EQ(arr[0], 99);
}

TEST(SelectionSortTest, TwoElements) {
    SuppressCout suppress;
    int arr[] = {9, 1};
    selectionSort(arr, 2);
    EXPECT_EQ(arr[0], 1);
    EXPECT_EQ(arr[1], 9);
}

TEST(SelectionSortTest, NegativeNumbers) {
    SuppressCout suppress;
    int arr[] = {0, -5, 3, -2};
    selectionSort(arr, 4);
    int expected[] = {-5, -2, 0, 3};
    for (int i = 0; i < 4; i++)
        EXPECT_EQ(arr[i], expected[i]);
}

TEST(SelectionSortTest, ComparisonCount) {
    SuppressCout suppress;
    int arr[] = {5, 4, 3, 2, 1};
    selectionSort(arr, 5);
    EXPECT_EQ(comparisonCount, 10); // always n*(n-1)/2
}

// ==================== Insertion Sort ====================

TEST(InsertionSortTest, AlreadySorted) {
    SuppressCout suppress;
    int arr[] = {1, 2, 3, 4, 5};
    insertionSort(arr, 5);
    for (int i = 0; i < 5; i++)
        EXPECT_EQ(arr[i], i + 1);
}

TEST(InsertionSortTest, ReverseSorted) {
    SuppressCout suppress;
    int arr[] = {5, 4, 3, 2, 1};
    insertionSort(arr, 5);
    for (int i = 0; i < 5; i++)
        EXPECT_EQ(arr[i], i + 1);
}

TEST(InsertionSortTest, UnsortedArray) {
    SuppressCout suppress;
    int arr[] = {12, 11, 13, 5, 6};
    insertionSort(arr, 5);
    int expected[] = {5, 6, 11, 12, 13};
    for (int i = 0; i < 5; i++)
        EXPECT_EQ(arr[i], expected[i]);
}

TEST(InsertionSortTest, Duplicates) {
    SuppressCout suppress;
    int arr[] = {7, 7, 7, 7};
    insertionSort(arr, 4);
    for (int i = 0; i < 4; i++)
        EXPECT_EQ(arr[i], 7);
}

TEST(InsertionSortTest, SingleElement) {
    SuppressCout suppress;
    int arr[] = {1};
    insertionSort(arr, 1);
    EXPECT_EQ(arr[0], 1);
}

TEST(InsertionSortTest, TwoElements) {
    SuppressCout suppress;
    int arr[] = {10, 2};
    insertionSort(arr, 2);
    EXPECT_EQ(arr[0], 2);
    EXPECT_EQ(arr[1], 10);
}

TEST(InsertionSortTest, NegativeNumbers) {
    SuppressCout suppress;
    int arr[] = {-1, -10, -5, 0, 3};
    insertionSort(arr, 5);
    int expected[] = {-10, -5, -1, 0, 3};
    for (int i = 0; i < 5; i++)
        EXPECT_EQ(arr[i], expected[i]);
}

TEST(InsertionSortTest, ComparisonCountSorted) {
    SuppressCout suppress;
    int arr[] = {1, 2, 3, 4, 5};
    insertionSort(arr, 5);
    EXPECT_EQ(comparisonCount, 0); // no shifts needed
}

TEST(InsertionSortTest, ComparisonCountReversed) {
    SuppressCout suppress;
    int arr[] = {5, 4, 3, 2, 1};
    insertionSort(arr, 5);
    EXPECT_EQ(comparisonCount, 10); // worst case n*(n-1)/2
}

// ==================== Merge Sort ====================

TEST(MergeSortTest, AlreadySorted) {
    SuppressCout suppress;
    int arr[] = {1, 2, 3, 4, 5};
    mergeSort(arr, 0, 4);
    for (int i = 0; i < 5; i++)
        EXPECT_EQ(arr[i], i + 1);
}

TEST(MergeSortTest, ReverseSorted) {
    SuppressCout suppress;
    int arr[] = {5, 4, 3, 2, 1};
    mergeSort(arr, 0, 4);
    for (int i = 0; i < 5; i++)
        EXPECT_EQ(arr[i], i + 1);
}

TEST(MergeSortTest, UnsortedArray) {
    SuppressCout suppress;
    int arr[] = {38, 27, 43, 3, 9, 82, 10};
    mergeSort(arr, 0, 6);
    int expected[] = {3, 9, 10, 27, 38, 43, 82};
    for (int i = 0; i < 7; i++)
        EXPECT_EQ(arr[i], expected[i]);
}

TEST(MergeSortTest, Duplicates) {
    SuppressCout suppress;
    int arr[] = {5, 2, 5, 2, 1};
    mergeSort(arr, 0, 4);
    int expected[] = {1, 2, 2, 5, 5};
    for (int i = 0; i < 5; i++)
        EXPECT_EQ(arr[i], expected[i]);
}

TEST(MergeSortTest, SingleElement) {
    SuppressCout suppress;
    int arr[] = {42};
    mergeSort(arr, 0, 0);
    EXPECT_EQ(arr[0], 42);
}

TEST(MergeSortTest, TwoElements) {
    SuppressCout suppress;
    int arr[] = {8, 3};
    mergeSort(arr, 0, 1);
    EXPECT_EQ(arr[0], 3);
    EXPECT_EQ(arr[1], 8);
}

TEST(MergeSortTest, NegativeNumbers) {
    SuppressCout suppress;
    int arr[] = {-4, -1, -9, 0, 2};
    mergeSort(arr, 0, 4);
    int expected[] = {-9, -4, -1, 0, 2};
    for (int i = 0; i < 5; i++)
        EXPECT_EQ(arr[i], expected[i]);
}

TEST(MergeSortTest, ComparisonCountIncreases) {
    SuppressCout suppress;
    comparisonCount = 0;
    int arr[] = {4, 3, 2, 1};
    mergeSort(arr, 0, 3);
    EXPECT_GT(comparisonCount, 0);
}

// ==================== mergeArrays ====================

TEST(MergeArraysTest, MergesTwoSortedHalves) {
    SuppressCout suppress;
    comparisonCount = 0;
    int arr[] = {1, 3, 5, 2, 4, 6};
    mergeArrays(arr, 0, 2, 5);
    int expected[] = {1, 2, 3, 4, 5, 6};
    for (int i = 0; i < 6; i++)
        EXPECT_EQ(arr[i], expected[i]);
}

// ==================== Quick Sort ====================

TEST(QuickSortTest, AlreadySorted) {
    SuppressCout suppress;
    int arr[] = {1, 2, 3, 4, 5};
    quickSort(arr, 0, 4);
    for (int i = 0; i < 5; i++)
        EXPECT_EQ(arr[i], i + 1);
}

TEST(QuickSortTest, ReverseSorted) {
    SuppressCout suppress;
    int arr[] = {5, 4, 3, 2, 1};
    quickSort(arr, 0, 4);
    for (int i = 0; i < 5; i++)
        EXPECT_EQ(arr[i], i + 1);
}

TEST(QuickSortTest, UnsortedArray) {
    SuppressCout suppress;
    int arr[] = {10, 7, 8, 9, 1, 5};
    quickSort(arr, 0, 5);
    int expected[] = {1, 5, 7, 8, 9, 10};
    for (int i = 0; i < 6; i++)
        EXPECT_EQ(arr[i], expected[i]);
}

TEST(QuickSortTest, Duplicates) {
    SuppressCout suppress;
    int arr[] = {3, 3, 1, 2, 2};
    quickSort(arr, 0, 4);
    int expected[] = {1, 2, 2, 3, 3};
    for (int i = 0; i < 5; i++)
        EXPECT_EQ(arr[i], expected[i]);
}

TEST(QuickSortTest, SingleElement) {
    SuppressCout suppress;
    int arr[] = {77};
    quickSort(arr, 0, 0);
    EXPECT_EQ(arr[0], 77);
}

TEST(QuickSortTest, TwoElements) {
    SuppressCout suppress;
    int arr[] = {6, 1};
    quickSort(arr, 0, 1);
    EXPECT_EQ(arr[0], 1);
    EXPECT_EQ(arr[1], 6);
}

TEST(QuickSortTest, NegativeNumbers) {
    SuppressCout suppress;
    int arr[] = {-2, -8, 0, -5, 3};
    quickSort(arr, 0, 4);
    int expected[] = {-8, -5, -2, 0, 3};
    for (int i = 0; i < 5; i++)
        EXPECT_EQ(arr[i], expected[i]);
}

TEST(QuickSortTest, ComparisonCountIncreases) {
    SuppressCout suppress;
    comparisonCount = 0;
    int arr[] = {9, 7, 5, 3, 1};
    quickSort(arr, 0, 4);
    EXPECT_GT(comparisonCount, 0);
}

// ==================== partitionArray ====================

TEST(PartitionArrayTest, PartitionsCorrectly) {
    SuppressCout suppress;
    int arr[] = {3, 8, 2, 5, 1, 4};
    int pivotIdx = partitionArray(arr, 0, 5);
    int pivot = arr[pivotIdx];
    for (int i = 0; i < pivotIdx; i++)
        EXPECT_LT(arr[i], pivot);
    for (int i = pivotIdx + 1; i < 6; i++)
        EXPECT_GE(arr[i], pivot);
}

// ==================== Large Array Stress ====================

TEST(StressTest, BubbleSortLargeArray) {
    SuppressCout suppress;
    const int N = 100;
    int arr[N];
    srand(42);
    for (int i = 0; i < N; i++) arr[i] = rand() % 1000;
    bubbleSort(arr, N);
    for (int i = 0; i < N - 1; i++)
        EXPECT_LE(arr[i], arr[i + 1]);
}

TEST(StressTest, SelectionSortLargeArray) {
    SuppressCout suppress;
    const int N = 100;
    int arr[N];
    srand(42);
    for (int i = 0; i < N; i++) arr[i] = rand() % 1000;
    selectionSort(arr, N);
    for (int i = 0; i < N - 1; i++)
        EXPECT_LE(arr[i], arr[i + 1]);
}

TEST(StressTest, InsertionSortLargeArray) {
    SuppressCout suppress;
    const int N = 100;
    int arr[N];
    srand(42);
    for (int i = 0; i < N; i++) arr[i] = rand() % 1000;
    insertionSort(arr, N);
    for (int i = 0; i < N - 1; i++)
        EXPECT_LE(arr[i], arr[i + 1]);
}

TEST(StressTest, MergeSortLargeArray) {
    SuppressCout suppress;
    const int N = 100;
    int arr[N];
    srand(42);
    for (int i = 0; i < N; i++) arr[i] = rand() % 1000;
    mergeSort(arr, 0, N - 1);
    for (int i = 0; i < N - 1; i++)
        EXPECT_LE(arr[i], arr[i + 1]);
}

TEST(StressTest, QuickSortLargeArray) {
    SuppressCout suppress;
    const int N = 100;
    int arr[N];
    srand(42);
    for (int i = 0; i < N; i++) arr[i] = rand() % 1000;
    quickSort(arr, 0, N - 1);
    for (int i = 0; i < N - 1; i++)
        EXPECT_LE(arr[i], arr[i + 1]);
}
