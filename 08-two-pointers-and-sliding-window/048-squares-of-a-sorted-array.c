/*
 * 048. Squares of a Sorted Array (Easy)
 * Input: n then n sorted integers (may be negative). Print their
 * squares in non-decreasing order.
 *
 * Pattern: Two pointers from both ends picking larger square
 * Sample Input:
 * 5
 * -4 -1 0 3 10
 * Sample Output:
 * 0 1 9 16 100
 * Solved — two pointers from both ends, fill the answer from the back, O(n).
 */

#include <stdio.h>
#include <stdlib.h>

#define MAX 512

int main(void) {
    int a[MAX], out[MAX], n, i;

    printf("Enter n: ");
    if (scanf("%d", &n) != 1 || n <= 0 || n > MAX) {
        printf("Invalid size.\n");
        return 1;
    }
    printf("Enter %d integers: ", n);
    for (i = 0; i < n; i++) {
        if (scanf("%d", &a[i]) != 1) { printf("\nInvalid input.\n"); return 1; }
    }

    int lo = 0, hi = n - 1;
    for (i = n - 1; i >= 0; i--) {
        int la = abs(a[lo]), ra = abs(a[hi]);
        if (la > ra) {
            out[i] = la * la;
            lo++;
        } else {
            out[i] = ra * ra;
            hi--;
        }
    }
    for (i = 0; i < n; i++) printf("%s%d", i ? " " : "", out[i]);
    printf("\n");
    return 0;
}
