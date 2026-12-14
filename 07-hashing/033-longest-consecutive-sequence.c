/*
 * 033. Longest Consecutive Sequence (Medium)
 * Input: n then n integers. Print the length of the longest
 * consecutive-elements sequence (run in O(n) using a hash set).
 *
 * Pattern: Hash set, only expand from sequence starts
 * Sample Input:
 * 6
 * 100 4 200 1 3 2
 * Sample Output:
 * 4
 * Solved — hash set; only expand runs from sequence starts, O(n) average.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 512

static int *table;
static unsigned char *used;
static int tsize;

static unsigned int hash_int(int x) {
    unsigned int ux = (unsigned int)x;
    ux *= 2654435761u;
    return ux & (unsigned int)(tsize - 1);
}

static void set_insert(int x) {
    unsigned int idx = hash_int(x);
    while (used[idx]) {
        if (table[idx] == x) return;
        idx = (idx + 1) & (unsigned int)(tsize - 1);
    }
    used[idx] = 1;
    table[idx] = x;
}

static int set_contains(int x) {
    unsigned int idx = hash_int(x);
    while (used[idx]) {
        if (table[idx] == x) return 1;
        idx = (idx + 1) & (unsigned int)(tsize - 1);
    }
    return 0;
}

int main(void) {
    static int a[MAX];
    int n, i, best = 0;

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

    tsize = 16;
    while (tsize < 4 * n) tsize <<= 1;
    table = (int *)malloc(sizeof(int) * (size_t)tsize);
    used = (unsigned char *)calloc((size_t)tsize, 1);
    if (!table || !used) {
        printf("Out of memory.\n");
        return 1;
    }
    for (i = 0; i < n; i++) set_insert(a[i]);

    for (i = 0; i < n; i++) {
        if (!set_contains(a[i] - 1)) {
            int cur = a[i], len = 0;
            while (set_contains(cur)) {
                len++;
                cur++;
            }
            if (len > best) best = len;
        }
    }
    free(table);
    free(used);
    printf("%d\n", best);
    return 0;
}
