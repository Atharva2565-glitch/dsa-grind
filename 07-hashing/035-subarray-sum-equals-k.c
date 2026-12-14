/*
 * 035. Subarray Sum Equals K (Medium)
 * Input: n, n integers, k. Print how many subarrays sum to k.
 *
 * Pattern: Prefix sums + hash map of seen prefix sums
 * Sample Input:
 * 3
 * 1 1 1
 * 2
 * Sample Output:
 * 2
 * Solved — prefix sums + frequency counts of seen prefixes, O(n log n).
 */

#include <stdio.h>
#include <stdlib.h>

#define MAX 512

static int cmp_ll(const void *pa, const void *pb) {
    long long a = *(const long long *)pa, b = *(const long long *)pb;
    return (a > b) - (a < b);
}

static int find_value(const long long *vals, int count, long long target) {
    int lo = 0, hi = count - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (vals[mid] == target) return mid;
        if (vals[mid] < target) lo = mid + 1;
        else hi = mid - 1;
    }
    return -1;
}

int main(void) {
    static long long pref[MAX + 1], sorted[MAX + 1], uniq[MAX + 1];
    static int counts[MAX + 1];
    int n, i, ucount = 0;
    long long k;

    printf("Enter n: ");
    if (scanf("%d", &n) != 1 || n <= 0 || n > MAX) {
        printf("Invalid size.\n");
        return 1;
    }
    printf("Enter %d integers: ", n);
    pref[0] = 0;
    for (i = 0; i < n; i++) {
        long long x;
        if (scanf("%lld", &x) != 1) {
            printf("\nInvalid input.\n");
            return 1;
        }
        pref[i + 1] = pref[i] + x;
    }
    printf("Enter k: ");
    if (scanf("%lld", &k) != 1) {
        printf("Invalid k.\n");
        return 1;
    }

    for (i = 0; i <= n; i++) sorted[i] = pref[i];
    qsort(sorted, (size_t)(n + 1), sizeof(long long), cmp_ll);
    for (i = 0; i <= n; i++) {
        if (ucount > 0 && uniq[ucount - 1] == sorted[i]) {
            counts[ucount - 1]++;
        } else {
            uniq[ucount] = sorted[i];
            counts[ucount] = 1;
            ucount++;
        }
    }

    long long ans = 0;
    for (i = 0; i <= n; i++) {
        int idx = find_value(uniq, ucount, pref[i] - k);
        if (idx >= 0) ans += counts[idx];
    }
    printf("%lld\n", ans);
    return 0;
}
