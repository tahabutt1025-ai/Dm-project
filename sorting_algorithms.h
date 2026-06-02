/*
 * sorting_algorithms.h
 * Declarations for sorting algorithm functions extracted from ProjectCode.cpp
 * for unit testing purposes.
 */

#ifndef SORTING_ALGORITHMS_H
#define SORTING_ALGORITHMS_H

#include <iostream>
#include <ctime>
#include <cstdlib>

using namespace std;

/* ---------- Global Variables ---------- */
extern int comparisonCount;

/* ---------- Helper Functions ---------- */
void displayArray(int arr[], int size);
void exchange(int &x, int &y);

/* ---------- Sorting Algorithms ---------- */
void bubbleSort(int arr[], int size);
void selectionSort(int arr[], int size);
void insertionSort(int arr[], int size);

void mergeArrays(int arr[], int left, int mid, int right);
void mergeSort(int arr[], int left, int right);

int partitionArray(int arr[], int low, int high);
void quickSort(int arr[], int low, int high);

#endif // SORTING_ALGORITHMS_H
