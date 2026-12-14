/*
 * 054. Top K Frequent Elements (Medium)
 * Input: n, n integers, k. Print the k most frequent values, most
 * frequent first.
 *
 * Pattern: Hash map frequency + bucket sort / heap
 * Sample Input:
 * 6
 * 1 1 1 2 2 3
 * 2
 * Sample Output:
 * 1 2
 * Solved — count frequencies after sorting, then pick the k largest counts, O(n log n).
 */

#include <stdio.h>
#include <stdlib.h>

#define MAX 512

static int cmp_int(const void *pa, const void *pb) {
    int a = *(const int *)pa, b = *(const int *)pb;
    return (a > b) - (a < b);
}

int main(void) {
    int a[MAX], vals[MAX], counts[MAX];
    int n, k, i, u = 0;

    printf("Enter n: ");
    if (scanf("%d", &n) != 1 || n <= 0 || n > MAX) {
        printf("Invalid size.\n");
        return 1;
    }
    printf("Enter %d integers: ", n);
    for (i = 0; i < n; i++) {
        if (scanf("%d", &a[i]) != 1) { printf("\nInvalid input.\n"); return 1; }
    }
    printf("Enter k: ");
    if (scanf("%d", &k) != 1 || k < 1 || k > n) {
        printf("Invalid k.\n");
        return 1;
    }

    qsort(a, (size_t)n, sizeof(int), cmp_int);
    for (i = 0; i < n; ) {
        int j = i;
        while (j < n && a[j] == a[i]) j++;
        vals[u] = a[i];
        counts[u] = j - i;
        u++;
        i = j;
    }
    for (i = 0; i < k; i++) {
        int best = i;
        for (int j = i + 1; j < u; j++) {
            if (counts[j] > counts[best]) best = j;
        }
        int tv = vals[i]; vals[i] = vals[best]; vals[best] = tv;
        int tc = counts[i]; counts[i] = counts[best]; counts[best] = tc;
        printf("%s%d", i ? " " : "", vals[i]);
    }
    printf("\n");
    return 0;
}
