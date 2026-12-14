/*
 * 031. Intersection of Two Arrays (Easy)
 * Input: n, m, then array1 (n values), then array2 (m values). Print
 * common values, sorted ascending, no duplicates.
 *
 * Pattern: Hash set of the smaller array
 * Sample Input:
 * 4
 * 1 2 2 1
 * 2
 * 2 2
 * Sample Output:
 * 2
 * Solved — sort both arrays, sweep for common values once, O(n log n).
 */

#include <stdio.h>
#include <stdlib.h>

#define MAX 512

static int cmp_int(const void *pa, const void *pb) {
    int a = *(const int *)pa, b = *(const int *)pb;
    return (a > b) - (a < b);
}

int main(void) {
    static int a[MAX], b[MAX];
    int n, m, i, j, first = 1;

    printf("Enter n: ");
    if (scanf("%d", &n) != 1 || n <= 0 || n > MAX) {
        printf("Invalid size.\n");
        return 1;
    }
    printf("Enter %d integers: ", n);
    for (i = 0; i < n; i++) {
        if (scanf("%d", &a[i]) != 1) { printf("\nInvalid input.\n"); return 1; }
    }
    printf("Enter m: ");
    if (scanf("%d", &m) != 1 || m <= 0 || m > MAX) {
        printf("Invalid size.\n");
        return 1;
    }
    printf("Enter %d integers: ", m);
    for (i = 0; i < m; i++) {
        if (scanf("%d", &b[i]) != 1) { printf("\nInvalid input.\n"); return 1; }
    }

    qsort(a, (size_t)n, sizeof(int), cmp_int);
    qsort(b, (size_t)m, sizeof(int), cmp_int);
    i = j = 0;
    while (i < n && j < m) {
        if (a[i] == b[j]) {
            printf("%s%d", first ? "" : " ", a[i]);
            first = 0;
            while (i + 1 < n && a[i + 1] == a[i]) i++;
            while (j + 1 < m && b[j + 1] == b[j]) j++;
            i++;
            j++;
        } else if (a[i] < b[j]) {
            i++;
        } else {
            j++;
        }
    }
    printf("\n");
    return 0;
}
