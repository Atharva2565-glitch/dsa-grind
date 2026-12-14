/*
 * 041. Container With Most Water (Medium)
 * Input: n then n heights. Print the maximum area between two lines.
 *
 * Pattern: Two pointers, always move the shorter line
 * Sample Input:
 * 9
 * 1 8 6 2 5 4 8 3 7
 * Sample Output:
 * 49
 * Solved — move the shorter line inward, area only ever shrinks, O(n).
 */

#include <stdio.h>

#define MAX 512

int main(void) {
    int h[MAX], n, i;

    printf("Enter n: ");
    if (scanf("%d", &n) != 1 || n <= 0 || n > MAX) {
        printf("Invalid size.\n");
        return 1;
    }
    printf("Enter %d heights: ", n);
    for (i = 0; i < n; i++) {
        if (scanf("%d", &h[i]) != 1) { printf("\nInvalid input.\n"); return 1; }
    }

    long long best = 0;
    int lo = 0, hi = n - 1;
    while (lo < hi) {
        int height = h[lo] < h[hi] ? h[lo] : h[hi];
        long long area = (long long)height * (hi - lo);
        if (area > best) best = area;
        if (h[lo] < h[hi]) lo++;
        else hi--;
    }
    printf("%lld\n", best);
    return 0;
}
