/*
 * 045. Max Consecutive Ones III (Medium)
 * Input: n, n binary values, k. Print the longest run of 1s after
 * flipping at most k zeroes.
 *
 * Pattern: Sliding window allowing at most k zeroes
 * Sample Input:
 * 11
 * 1 1 1 0 0 0 1 1 1 1 0
 * 2
 * Sample Output:
 * 6
 * Solved — sliding window with at most k zeroes inside, O(n).
 */

#include <stdio.h>

#define MAX 512

int main(void) {
    int a[MAX], n, k, i;

    printf("Enter n: ");
    if (scanf("%d", &n) != 1 || n <= 0 || n > MAX) {
        printf("Invalid size.\n");
        return 1;
    }
    printf("Enter %d binary values: ", n);
    for (i = 0; i < n; i++) {
        if (scanf("%d", &a[i]) != 1) { printf("\nInvalid input.\n"); return 1; }
    }
    printf("Enter k: ");
    if (scanf("%d", &k) != 1 || k < 0) {
        printf("Invalid k.\n");
        return 1;
    }

    int lo = 0, zeroes = 0, best = 0;
    for (i = 0; i < n; i++) {
        if (a[i] == 0) zeroes++;
        while (zeroes > k) {
            if (a[lo] == 0) zeroes--;
            lo++;
        }
        int len = i - lo + 1;
        if (len > best) best = len;
    }
    printf("%d\n", best);
    return 0;
}
