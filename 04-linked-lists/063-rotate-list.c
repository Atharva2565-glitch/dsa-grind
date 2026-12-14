/*
 * 063. Rotate List (Medium)
 * Input: n, n values, k. Rotate right by k and print the list.
 *
 * Pattern: Close into a ring, break at the new tail
 * Sample Input:
 * 5
 * 1 2 3 4 5
 * 2
 * Sample Output:
 * 4 5 1 2 3
 * Solved — close the list into a ring, break it at the new tail, O(n).
 */

#include <stdio.h>
#include <stdlib.h>

typedef struct Node { int val; struct Node *next; } Node;

static Node *new_node(int val) {
    Node *n = (Node *)malloc(sizeof(Node));
    if (!n) { printf("Out of memory.\n"); exit(1); }
    n->val = val;
    n->next = NULL;
    return n;
}

static void print_and_free(Node *h) {
    int first = 1;
    while (h) {
        Node *nx = h->next;
        printf("%s%d", first ? "" : " ", h->val);
        first = 0;
        free(h);
        h = nx;
    }
    printf("\n");
}

int main(void) {
    int n, i;
    long long k_input;

    printf("Enter n: ");
    if (scanf("%d", &n) != 1 || n <= 0) { printf("Invalid size.\n"); return 1; }
    printf("Enter %d values: ", n);
    Node *head = NULL, **tail = &head, *last = NULL;
    for (i = 0; i < n; i++) {
        int x;
        if (scanf("%d", &x) != 1) { printf("\nInvalid input.\n"); return 1; }
        *tail = new_node(x);
        last = *tail;
        tail = &(*tail)->next;
    }
    printf("Enter k: ");
    if (scanf("%lld", &k_input) != 1 || k_input < 0) { printf("Invalid k.\n"); return 1; }

    int k = (int)(k_input % n);
    if (k == 0) {
        print_and_free(head);
        return 0;
    }
    last->next = head;
    Node *new_tail = head;
    for (i = 0; i < n - k - 1; i++) new_tail = new_tail->next;
    Node *new_head = new_tail->next;
    new_tail->next = NULL;
    print_and_free(new_head);
    return 0;
}
