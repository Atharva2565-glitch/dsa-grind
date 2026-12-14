/*
 * 042. Trapping Rain Water (Hard)
 * Input: n then n elevation heights. Print total trapped rain water.
 *
 * Pattern: Prefix maxima / two pointers with leftMax rightMax
 * Sample Input:
 * 12
 * 0 1 0 2 1 0 1 3 2 1 2 1
 * Sample Output:
 * 6
 * Solved — two pointers with running left/right maxima, O(n).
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

    long long water = 0;
    int lmax = 0, rmax = 0, lo = 0, hi = n - 1;
    while (lo < hi) {
        if (h[lo] < h[hi]) {
            if (h[lo] > lmax) lmax = h[lo];
            else water += (lmax - h[lo]);
            lo++;
        } else {
            if (h[hi] > rmax) rmax = h[hi];
            else water += (rmax - h[hi]);
            hi--;
        }
    }
    printf("%lld\n", water);
    return 0;
}
