/*
 * 017. Product of Array Except Self (Medium)
 * Input: n then n integers. Print ans where ans[i] is the product of
 * all elements except nums[i].
 *
 * Pattern: Prefix/suffix products, no division
 * Sample Input:
 * 4
 * 1 2 3 4
 * Sample Output:
 * 24 12 8 6
 * Solved — prefix/suffix products, O(n) time, O(n) space for the answer.
 */

#include <stdio.h>

#define MAX 512

int main(void) {
    long long a[MAX], ans[MAX];
    int n, i;

    printf("Enter n: ");
    if (scanf("%d", &n) != 1 || n <= 0 || n > MAX) {
        printf("Invalid size.\n");
        return 1;
    }
    printf("Enter %d integers: ", n);
    for (i = 0; i < n; i++) {
        if (scanf("%lld", &a[i]) != 1) {
            printf("\nInvalid input.\n");
            return 1;
        }
    }

    long long suffix = 1;
    for (i = n - 1; i >= 0; i--) {
        ans[i] = suffix;
        suffix *= a[i];
    }
    long long prefix = 1;
    for (i = 0; i < n; i++) {
        ans[i] *= prefix;
        prefix *= a[i];
        printf("%s%lld", i ? " " : "", ans[i]);
    }
    printf("\n");
    return 0;
}
