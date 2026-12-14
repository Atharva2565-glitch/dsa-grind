/*
 * 059. Merge Two Sorted Lists (Easy)
 * Input: n then n sorted values (list 1), m then m sorted values (list
 * 2). Print the merged sorted list.
 *
 * Pattern: Dummy head node, splice smaller node each time
 * Sample Input:
 * 3
 * 1 2 4
 * 3
 * 1 3 4
 * Sample Output:
 * 1 1 2 3 4 4
 * Solved — dummy head, splice the smaller node each step, O(n + m).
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

static void free_list(Node *h) {
    while (h) { Node *nx = h->next; free(h); h = nx; }
}

static Node *read_list(const char *label) {
    int n, i;
    printf("Enter %s count: ", label);
    if (scanf("%d", &n) != 1 || n < 0) { printf("Invalid size.\n"); exit(1); }
    printf("Enter %d values: ", n);
    Node *head = NULL, **tail = &head;
    for (i = 0; i < n; i++) {
        int x;
        if (scanf("%d", &x) != 1) { printf("\nInvalid input.\n"); exit(1); }
        *tail = new_node(x);
        tail = &(*tail)->next;
    }
    return head;
}

int main(void) {
    Node *a = read_list("first list");
    Node *b = read_list("second list");

    Node dummy, *tail = &dummy;
    while (a && b) {
        if (a->val <= b->val) { tail->next = a; a = a->next; }
        else { tail->next = b; b = b->next; }
        tail = tail->next;
    }
    tail->next = a ? a : b;

    int first = 1;
    for (Node *cur = dummy.next; cur; cur = cur->next) {
        printf("%s%d", first ? "" : " ", cur->val);
        first = 0;
    }
    printf("\n");
    free_list(dummy.next);
    return 0;
}
