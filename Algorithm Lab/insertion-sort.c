#include <stdio.h>

void insertionSort(char arr[], int n) {
    for (int i = 1; i < n; i++) {
        char key = arr[i];
        int j = i - 1;

        // Move elements that are smaller than key
        while (j >= 0 && arr[j] < key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

int main() {
    int n;
    printf("Enter number of characters: ");
    scanf("%d", &n);

    char arr[n];
    printf("Enter %d characters:\n", n);
    for (int i = 0; i < n; i++) {
        scanf(" %c", &arr[i]);
    }

    insertionSort(arr, n);

    printf("Sorted characters (Descending): ");
    for (int i = 0; i < n; i++) {
        printf("%c ", arr[i]);
    }
    return 0;
}
