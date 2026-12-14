/*
 * 064. Swap Nodes in Pairs (Medium)
 * Input: n then n values. Swap every adjacent pair and print the list.
 *
 * Pattern: Iterative dummy-pointer rewiring
 * Sample Input:
 * 4
 * 1 2 3 4
 * Sample Output:
 * 2 1 4 3
 * Solved — iterative dummy-pointer rewiring of each adjacent pair, O(n).
 */

#include <stdio.h>
#include <stdlib.h>

typedef struct Node { int val; struct Node *next; } Node;

int main(void) {
    int n, i;
    printf("Enter n: ");
    if (scanf("%d", &n) != 1 || n <= 0) { printf("Invalid size.\n"); return 1; }
    printf("Enter %d values: ", n);

    Node dummy, *tail = &dummy;
    dummy.next = NULL;
    for (i = 0; i < n; i++) {
        int x;
        if (scanf("%d", &x) != 1) { printf("\nInvalid input.\n"); return 1; }
        Node *node = (Node *)malloc(sizeof(Node));
        if (!node) { printf("Out of memory.\n"); return 1; }
        node->val = x;
        node->next = NULL;
        tail->next = node;
        tail = node;
    }

    Node *prev = &dummy;
    while (prev->next && prev->next->next) {
        Node *a = prev->next;
        Node *b = a->next;
        a->next = b->next;
        b->next = a;
        prev->next = b;
        prev = a;
    }

    int first = 1;
    Node *cur = dummy.next;
    while (cur) {
        Node *nx = cur->next;
        printf("%s%d", first ? "" : " ", cur->val);
        first = 0;
        free(cur);
        cur = nx;
    }
    printf("\n");
    return 0;
}
