/*
 * 030. Single Number (Easy)
 * Input: n then n integers where every element appears twice except
 * one. Print the single number.
 *
 * Pattern: XOR cancels pairs
 * Sample Input:
 * 5
 * 4 1 2 1 2
 * Sample Output:
 * 4
 * Solved — XOR cancels every pair, leaving the single number, O(n).
 */

#include <stdio.h>

#define MAX 512

int main(void) {
    int a[MAX], n, i, ans = 0;

    printf("Enter n: ");
    if (scanf("%d", &n) != 1 || n <= 0 || n > MAX) {
        printf("Invalid size.\n");
        return 1;
    }
    printf("Enter %d integers: ", n);
    for (i = 0; i < n; i++) {
        if (scanf("%d", &a[i]) != 1) {
            printf("\nInvalid input.\n");
            return 1;
        }
        ans ^= a[i];
    }
    printf("%d\n", ans);
    return 0;
}
