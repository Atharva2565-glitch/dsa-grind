/*
 * 073. Symmetric Tree (Easy)
 * Input: level-order tokens (null = missing). Print YES if the tree is
 * a mirror of itself, else NO.
 *
 * Pattern: Recursively compare mirror subtrees
 * Sample Input:
 * 1 2 2 3 4 4 3
 * Sample Output:
 * YES
 * Solved — recursively compare mirror pairs (a.left with b.right), O(n).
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

static int is_mirror(Node *a, Node *b) {
    if (!a && !b) return 1;
    if (!a || !b) return 0;
    if (a->val != b->val) return 0;
    return is_mirror(a->left, b->right) && is_mirror(a->right, b->left);
}

int main(void) {
    static char tokens[1024][16];
    printf("Enter level-order tokens: ");
    int tc = read_tokens(tokens, 1024);
    if (tc < 0) { printf("Invalid input.\n"); return 1; }
    Node *root = build_tree(tokens, tc);
    int ok = !root || is_mirror(root->left, root->right);
    printf("%s\n", ok ? "YES" : "NO");
    free_tree(root);
    return 0;
}
