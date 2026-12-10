/*
 * 005. Best Time to Buy and Sell Stock (Easy).
 * One pass: track the lowest price so far, maximize sell - buy.
 *
 * Sample: prices 7 1 5 3 6 4 -> Maximum profit: 5 (buy 1, sell 6)
 */

#include <stdio.h>

#define MAX 256

int main(void) {
    int prices[MAX], n, i;

    printf("Enter number of days: ");
    if (scanf("%d", &n) != 1 || n <= 0 || n > MAX) {
        printf("Invalid size.\n");
        return 1;
    }
    for (i = 0; i < n; i++) {
        printf("Price on day %d: ", i + 1);
        if (scanf("%d", &prices[i]) != 1 || prices[i] < 0) {
            printf("Invalid price.\n");
            return 1;
        }
    }

    int minPrice = prices[0], bestProfit = 0;
    for (i = 1; i < n; i++) {
        int profit = prices[i] - minPrice;
        if (profit > bestProfit) bestProfit = profit;
        if (prices[i] < minPrice) minPrice = prices[i];
    }

    printf("Maximum profit: %d\n", bestProfit);
    return 0;
}
