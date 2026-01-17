#include <stdio.h>

float profit[100] = {12, 10, 20, 15, 5};
float weight[100] = {2, 1, 3, 2, 1};
float itemfraction[100];

void knapsack(int maxWeight, int n)
{
    int i, j, max;
    float temp, tempo;

    for (i = 0; i < n - 1; i++)
    {
        max = i;
        for (j = i + 1; j < n; j++)
        {
            if (profit[j] / weight[j] > profit[max] / weight[max])
            {
                max = j;
            }
        }
        if (max != i)
        {
            temp = profit[max];
            profit[max] = profit[i];
            profit[i] = temp;

            tempo = weight[max];
            weight[max] = weight[i];
            weight[i] = tempo;
        }
    }
    float capacity = maxWeight;
    for (i = 0; i < n; i++)
        itemfraction[i] = 0.0;

    for (i = 0; i < n; i++)
    {
        if (weight[i] > capacity)
            break;
        itemfraction[i] = 1.0;
        capacity -= weight[i];
    }

    if (i < n)
        itemfraction[i] = capacity / weight[i];
}

void profitcalculation(int n)
{
    float totalprofit = 0;
    for (int i = 0; i < n; i++)
        totalprofit += itemfraction[i] * profit[i];

    printf("Total profit is: %.2f\n", totalprofit);
}
int main()
{
    knapsack(5, 5);
    profitcalculation(5);
    return 0;
}
