#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int comparisons = 0; 


void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

int partition(int arr[], int low, int high) {
    int pivotIndex = low + rand() % (high - low + 1); 
    int pivot = arr[pivotIndex];


    swap(&arr[pivotIndex], &arr[high]);

    int i = low - 1;
    for (int j = low; j < high; j++) {
        comparisons++; 
        if (arr[j] <= pivot) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return (i + 1);
}

void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);

        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

int main() {
    int n;

    printf("Enter number of elements: ");
    scanf("%d", &n);

    int arr[n];

    printf("Enter %d elements:\n", n);
    for (int i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    srand(time(0)); 

    quickSort(arr, 0, n - 1);

    printf("\nSorted Array (Ascending Order): ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }

    printf("\nTotal Comparisons: %d\n", comparisons);

    return 0;
}
