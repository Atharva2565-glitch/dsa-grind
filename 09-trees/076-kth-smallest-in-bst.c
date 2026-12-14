/*
 * 076. Kth Smallest Element in a BST (Medium)
 * Input: level-order tokens (null = missing) on line 1, k on line 2.
 * Print the kth smallest value (1-indexed).
 *
 * Pattern: Inorder traversal, stop at k
 * Sample Input:
 * 3 1 4 null 2
 * 1
 * Sample Output:
 * 1
 * Solved — inorder traversal visits keys in sorted order; stop at k, O(n).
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

static int kth_val, seen_count, found_val, found_flag;
static void inorder_kth(Node *r) {
    if (!r || found_flag) return;
    inorder_kth(r->left);
    if (found_flag) return;
    seen_count++;
    if (seen_count == kth_val) {
        found_val = r->val;
        found_flag = 1;
        return;
    }
    inorder_kth(r->right);
}

int main(void) {
    static char tokens[1024][16];
    printf("Enter level-order tokens: ");
    int tc = read_tokens(tokens, 1024);
    if (tc < 0) { printf("Invalid input.\n"); return 1; }
    printf("Enter k: ");
    if (scanf("%d", &kth_val) != 1 || kth_val < 1) { printf("Invalid k.\n"); return 1; }
    Node *root = build_tree(tokens, tc);
    seen_count = 0;
    found_flag = 0;
    found_val = -1;
    inorder_kth(root);
    printf("%d\n", found_val);
    free_tree(root);
    return 0;
}
