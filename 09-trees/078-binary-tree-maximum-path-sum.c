/*
 * 078. Binary Tree Maximum Path Sum (Hard)
 * Input: level-order tokens (null = missing, values may be negative).
 * Print the maximum path sum over all simple paths.
 *
 * Pattern: Post-order gain, clamp negative gains to 0
 * Sample Input:
 * -10 9 20 null null 15 7
 * Sample Output:
 * 42
 * Solved — post-order gain; clamp negative child gains to 0, O(n).
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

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

static int best_sum;
static int gain(Node *r) {
    if (!r) return 0;
    int lg = gain(r->left);
    if (lg < 0) lg = 0;
    int rg = gain(r->right);
    if (rg < 0) rg = 0;
    int through = r->val + lg + rg;
    if (through > best_sum) best_sum = through;
    return r->val + (lg > rg ? lg : rg);
}

int main(void) {
    static char tokens[1024][16];
    printf("Enter level-order tokens: ");
    int tc = read_tokens(tokens, 1024);
    if (tc < 0) { printf("Invalid input.\n"); return 1; }
    Node *root = build_tree(tokens, tc);
    if (!root) {
        printf("0\n");
        return 0;
    }
    best_sum = INT_MIN;
    gain(root);
    printf("%d\n", best_sum);
    free_tree(root);
    return 0;
}
