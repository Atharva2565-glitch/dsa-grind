/*
 * 058. Koko Eating Bananas (Medium)
 * Input: n pile sizes, h hours. Print the minimum eating speed so all
 * bananas finish within h hours.
 *
 * Pattern: Binary search on the answer (speed), feasibility check
 * Sample Input:
 * 4
 * 3 6 7 11
 * 8
 * Sample Output:
 * 4
 * Solved — binary search on the speed; feasibility check in O(n), O(log max) overall.
 */

#include <stdio.h>

#define MAX 512

static int can_finish(const int *piles, int n, long long speed, long long h) {
    long long hours = 0;
    for (int i = 0; i < n; i++) {
        hours += (piles[i] + speed - 1) / speed;
        if (hours > h) return 0;
    }
    return hours <= h;
}

int main(void) {
    int piles[MAX], n, i;

    printf("Enter n: ");
    if (scanf("%d", &n) != 1 || n <= 0 || n > MAX) { printf("Invalid size.\n"); return 1; }
    printf("Enter %d pile sizes: ", n);
    long long max_pile = 0;
    for (i = 0; i < n; i++) {
        if (scanf("%d", &piles[i]) != 1 || piles[i] < 0) { printf("\nInvalid input.\n"); return 1; }
        if (piles[i] > max_pile) max_pile = piles[i];
    }
    long long h;
    printf("Enter h (hours): ");
    if (scanf("%lld", &h) != 1 || h <= 0) { printf("Invalid h.\n"); return 1; }

    long long lo = 1, hi = max_pile > 0 ? max_pile : 1, ans = hi;
    while (lo <= hi) {
        long long mid = lo + (hi - lo) / 2;
        if (can_finish(piles, n, mid, h)) {
            ans = mid;
            hi = mid - 1;
        } else {
            lo = mid + 1;
        }
    }
    printf("%lld\n", ans);
    return 0;
}
