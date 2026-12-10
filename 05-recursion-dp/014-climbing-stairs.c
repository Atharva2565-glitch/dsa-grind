/*
 * 014. Climbing Stairs (Easy) — DP.
 * You can climb 1 or 2 steps at a time. How many distinct ways to
 * reach the top? ways(n) = ways(n-1) + ways(n-2). Time O(n), Space O(1).
 *
 * Sample: n=5 -> Number of ways: 8
 */

#include <stdio.h>

int main(void) {
    int n;

    printf("Enter number of stairs: ");
    if (scanf("%d", &n) != 1 || n <= 0 || n > 90) {
        printf("Invalid input (use 1 to 90).\n");
        return 1;
    }

    long long oneStepBack = 1, twoStepsBack = 1, ways = 1;
    if (n == 1) {
        ways = 1;
    } else {
        for (int i = 2; i <= n; i++) {
            ways = oneStepBack + twoStepsBack;
            twoStepsBack = oneStepBack;
            oneStepBack = ways;
        }
    }

    printf("Number of ways: %lld\n", ways);
    return 0;
}
