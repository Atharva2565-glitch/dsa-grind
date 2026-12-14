/*
 * 021. Merge Intervals (Medium)
 * Input: n then n intervals as start end pairs. Print the merged non-
 * overlapping intervals sorted by start.
 *
 * Pattern: Sort by start, sweep and merge overlaps
 * Sample Input:
 * 4
 * 1 3
 * 2 6
 * 8 10
 * 15 18
 * Sample Output:
 * [1,6]
 * [8,10]
 * [15,18]
 * Solved — sort by start, sweep and merge overlaps, O(n log n).
 */

#include <stdio.h>
#include <stdlib.h>

#define MAX 512

typedef struct { int s, e; } Interval;

static int cmp_interval(const void *pa, const void *pb) {
    const Interval *a = (const Interval *)pa;
    const Interval *b = (const Interval *)pb;
    if (a->s != b->s) return a->s < b->s ? -1 : 1;
    if (a->e != b->e) return a->e < b->e ? -1 : 1;
    return 0;
}

int main(void) {
    Interval iv[MAX];
    int n, i;

    printf("Enter n: ");
    if (scanf("%d", &n) != 1 || n <= 0 || n > MAX) {
        printf("Invalid size.\n");
        return 1;
    }
    printf("Enter %d intervals (start end per line):\n", n);
    for (i = 0; i < n; i++) {
        if (scanf("%d %d", &iv[i].s, &iv[i].e) != 2) {
            printf("Invalid input.\n");
            return 1;
        }
    }

    qsort(iv, (size_t)n, sizeof(iv[0]), cmp_interval);
    int cs = iv[0].s, ce = iv[0].e;
    for (i = 1; i < n; i++) {
        if (iv[i].s <= ce) {
            if (iv[i].e > ce) ce = iv[i].e;
        } else {
            printf("[%d,%d]\n", cs, ce);
            cs = iv[i].s;
            ce = iv[i].e;
        }
    }
    printf("[%d,%d]\n", cs, ce);
    return 0;
}
