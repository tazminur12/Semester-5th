#include <stdio.h>

int max(int a, int b) {
    return (a > b) ? a : b;
}

int main() {
    int n, W;

    printf("Enter number of items: ");
    scanf("%d", &n);

    int weight[n+1], profit[n+1];

    printf("Enter weights of items:\n");
    for (int i = 1; i <= n; i++) {
        scanf("%d", &weight[i]);
    }

    printf("Enter profits of items:\n");
    for (int i = 1; i <= n; i++) {
        scanf("%d", &profit[i]);
    }

    printf("Enter capacity of Knapsack: ");
    scanf("%d", &W);

    int dp[n+1][W+1];

    for (int i = 0; i <= n; i++) {
        for (int w = 0; w <= W; w++) {
            if (i == 0 || w == 0)
                dp[i][w] = 0;
            else if (weight[i] <= w)
                dp[i][w] = max(dp[i-1][w], profit[i] + dp[i-1][w - weight[i]]);
            else
                dp[i][w] = dp[i-1][w];
        }
    }

    printf("\nDP Table:\n");
    for (int i = 0; i <= n; i++) {
        for (int w = 0; w <= W; w++) {
            printf("%4d ", dp[i][w]);
        }
        printf("\n");
    }

    printf("\nMaximum Profit = %d\n", dp[n][W]);

    printf("Chosen Items: ");
    int w = W;
    for (int i = n; i > 0; i--) {
        if (dp[i][w] != dp[i-1][w]) {
            printf("Item%d ", i);
            w -= weight[i];
        }
    }
    printf("\n");

    return 0;
}
