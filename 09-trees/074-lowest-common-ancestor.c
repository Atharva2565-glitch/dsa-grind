/*
 * 074. Lowest Common Ancestor of a Binary Tree (Medium)
 * Input: level-order tokens (null = missing) on line 1, then values p
 * q on line 2. Print the LCA value of nodes p and q.
 *
 * Pattern: DFS returns the first matching subtree root
 * Sample Input:
 * 3 5 1 6 2 null null null null 7 4
 * 5 1
 * Sample Output:
 * 3
 * Solved — DFS returns the first matching subtree's root upward, O(n).
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node { int val; struct Node *left, *right; } Node;

static Node *new_node(int val) {
    Node *n = (Node *)malloc(sizeof(Node));
    if (!n) { printf("Out of memory.\n"); exit(1); }
    n->val = val;
    n->left = n->right = NULL;
    return n;
}

static void free_tree(Node *r) {
    if (!r) return;
    free_tree(r->left);
    free_tree(r->right);
    free(r);
}

static int read_tokens(char tokens[][16], int maxtok) {
    char line[8192];
    if (!fgets(line, sizeof(line), stdin)) return -1;
    int count = 0;
    char *tok = strtok(line, " \t\r\n");
    while (tok && count < maxtok) {
        strncpy(tokens[count], tok, 15);
        tokens[count][15] = '\0';
        count++;
        tok = strtok(NULL, " \t\r\n");
    }
    return count;
}

static Node *build_tree(char tokens[][16], int tc) {
    if (tc <= 0 || strcmp(tokens[0], "null") == 0) return NULL;
    Node **q = (Node **)malloc(sizeof(Node *) * (size_t)tc);
    if (!q) { printf("Out of memory.\n"); exit(1); }
    Node *root = new_node(atoi(tokens[0]));
    int qh = 0, qt = 0, idx = 1;
    q[qt++] = root;
    while (idx < tc && qh < qt) {
        Node *cur = q[qh++];
        if (idx < tc) {
            if (strcmp(tokens[idx], "null") != 0) { cur->left = new_node(atoi(tokens[idx])); q[qt++] = cur->left; }
            idx++;
        }
        if (idx < tc) {
            if (strcmp(tokens[idx], "null") != 0) { cur->right = new_node(atoi(tokens[idx])); q[qt++] = cur->right; }
            idx++;
        }
    }
    free(q);
    return root;
}

static Node *lca(Node *r, int p, int q) {
    if (!r || r->val == p || r->val == q) return r;
    Node *left = lca(r->left, p, q);
    Node *right = lca(r->right, p, q);
    if (left && right) return r;
    return left ? left : right;
}

int main(void) {
    static char tokens[1024][16];
    printf("Enter level-order tokens: ");
    int tc = read_tokens(tokens, 1024);
    if (tc < 0) { printf("Invalid input.\n"); return 1; }
    int p, q;
    printf("Enter p and q: ");
    if (scanf("%d %d", &p, &q) != 2) { printf("Invalid input.\n"); return 1; }
    Node *root = build_tree(tokens, tc);
    Node *ans = lca(root, p, q);
    printf("%d\n", ans ? ans->val : -1);
    free_tree(root);
    return 0;
}
