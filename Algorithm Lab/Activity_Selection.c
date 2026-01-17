#include <stdio.h>

void swap(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

void sortByFinishTime(int s[], int f[], int n)
{
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - i - 1; j++)
        {
            if (f[j] > f[j + 1])
            {
                swap(&f[j], &f[j + 1]);
                swap(&s[j], &s[j + 1]);
            }
        }
    }
}

void printMaxActivities(int s[], int f[], int n)
{
    int i, j, count = 1;

    printf("\nSelected activities are:\n");
    i = 0;
    printf("Activity %d: Start = %d, Finish = %d\n", i + 1, s[i], f[i]);

    for (j = 1; j < n; j++)
    {
        if (s[j] >= f[i])
        {
            printf("Activity %d: Start = %d, Finish = %d\n", j + 1, s[j], f[j]);
            count++;
            i = j;
        }
    }

    printf("\nTotal number of non-overlapping activities: %d\n", count);
}

int main()
{
    int n, s[100], f[100];

    printf("Enter number of activities: ");
    scanf("%d", &n);

    printf("Enter start times:\n");
    for (int i = 0; i < n; i++)
    {
        scanf("%d", &s[i]);
    }

    printf("Enter finish times:\n");
    for (int i = 0; i < n; i++)
    {
        scanf("%d", &f[i]);
    }

    printf("\nBefore Sorting:\n");
    for (int i = 0; i < n; i++)
    {
        printf("Activity %d: Start = %d, Finish = %d\n", i + 1, s[i], f[i]);
    }

    sortByFinishTime(s, f, n);

    printf("\nAfter Sorting by Finish Time:\n");
    for (int i = 0; i < n; i++)
    {
        printf("Activity %d: Start = %d, Finish = %d\n", i + 1, s[i], f[i]);
    }

    printMaxActivities(s, f, n);
    return 0;
}
