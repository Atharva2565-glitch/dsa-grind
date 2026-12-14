/*
 * 029. Contains Duplicate (Easy)
 * Input: n then n integers. Print YES if any value appears at least
 * twice, else NO.
 *
 * Pattern: Hash set membership
 * Sample Input:
 * 4
 * 1 2 3 1
 * Sample Output:
 * YES
 * Solved — sort, then equal neighbours reveal a duplicate, O(n log n).
 */

#include <stdio.h>
#include <stdlib.h>

#define MAX 512

static int cmp_int(const void *pa, const void *pb) {
    int a = *(const int *)pa, b = *(const int *)pb;
    return (a > b) - (a < b);
}

int main(void) {
    int a[MAX], n, i;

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
    }
    qsort(a, (size_t)n, sizeof(int), cmp_int);
    for (i = 1; i < n; i++) {
        if (a[i] == a[i - 1]) {
            printf("YES\n");
            return 0;
        }
    }
    printf("NO\n");
    return 0;
}
