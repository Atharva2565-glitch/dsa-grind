/*
 * 065. Copy List With Random Pointer (Medium)
 * Input: n, then n lines each: value randomIndex (0-based index the
 * random pointer refers to, -1 for null). Print the cloned list values
 * in order.
 *
 * Pattern: Interleave clones, then split (O(1) extra)
 * Sample Input:
 * 3
 * 7 -1
 * 13 0
 * 11 0
 * Sample Output:
 * 7 13 11
 * Solved — interleave clones after each node, copy random pointers to
 * the clone behind the target, then split the two lists, O(n).
 */

#include <stdio.h>
#include <stdlib.h>

typedef struct Node { int val; struct Node *next; struct Node *random; } Node;

#define MAX 512

static Node *new_node(int val) {
    Node *n = (Node *)malloc(sizeof(Node));
    if (!n) { printf("Out of memory.\n"); exit(1); }
    n->val = val;
    n->next = NULL;
    n->random = NULL;
    return n;
}

static void free_list(Node *h) {
    while (h) { Node *nx = h->next; free(h); h = nx; }
}

int main(void) {
    static Node *nodes[MAX];
    static int vals[MAX], ridx[MAX];
    int n, i;

    printf("Enter n: ");
    if (scanf("%d", &n) != 1 || n <= 0 || n > MAX) { printf("Invalid size.\n"); return 1; }
    printf("Enter %d lines (value randomIndex, -1 for null):\n", n);
    for (i = 0; i < n; i++) {
        if (scanf("%d %d", &vals[i], &ridx[i]) != 2 || ridx[i] < -1 || ridx[i] >= n) {
            printf("Invalid input.\n");
            return 1;
        }
        nodes[i] = new_node(vals[i]);
    }
    for (i = 0; i < n; i++) {
        nodes[i]->next = (i + 1 < n) ? nodes[i + 1] : NULL;
        nodes[i]->random = (ridx[i] >= 0) ? nodes[ridx[i]] : NULL;
    }

    /* 1) interleave: orig -> clone -> orig -> clone ... */
    for (i = 0; i < n; i++) {
        Node *clone = new_node(nodes[i]->val);
        clone->next = nodes[i]->next;
        nodes[i]->next = clone;
    }
    /* 2) copy random pointers via the clones */
    for (i = 0; i < n; i++) {
        Node *clone = nodes[i]->next;
        clone->random = (ridx[i] >= 0) ? nodes[ridx[i]]->next : NULL;
    }
    /* 3) split back into original and copy */
    Node *copy_head = n > 0 ? nodes[0]->next : NULL;
    for (i = 0; i < n; i++) {
        Node *clone = nodes[i]->next;
        nodes[i]->next = clone->next;
        clone->next = (i + 1 < n) ? nodes[i + 1]->next : NULL;
    }

    int first = 1;
    for (Node *cur = copy_head; cur; cur = cur->next) {
        printf("%s%d", first ? "" : " ", cur->val);
        first = 0;
    }
    printf("\n");
    free_list(nodes[0]);
    free_list(copy_head);
    return 0;
}
