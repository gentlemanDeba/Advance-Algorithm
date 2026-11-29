#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

/* Tree node z as defined in CLRS */
typedef struct {
    char character; /* Leaf character (if applicable) */
    int freq;       /* z.freq */
    int left;       /* Index of left[z]  (0 represents NIL) */
    int right;      /* Index of right[z] (0 represents NIL) */
} Node;

/* Global node pool (replaces the global vector) */
Node *tree = NULL;
int treeSize = 0;

/* Linear replacement for EXTRACT-MIN(Q); returns the position inside Q */
int ExtractMin(const int *Q, int qSize) {
    int minFreq = INT_MAX;
    int qPos = -1;

    for (int i = 0; i < qSize; i++) {
        int nodeIdx = Q[i];
        if (tree[nodeIdx].freq < minFreq) {
            minFreq = tree[nodeIdx].freq;
            qPos = i;
        }
    }
    return qPos;
}

/* Remove element at position pos from Q (replaces vector::erase) */
void RemoveAt(int *Q, int *qSize, int pos) {
    for (int i = pos; i < *qSize - 1; i++) {
        Q[i] = Q[i + 1];
    }
    (*qSize)--;
}

/* HUFFMAN(C) */
int Huffman(int n) {
    /* Q holds indices into the node pool; at most n entries at any time */
    int *Q = (int *)malloc(n * sizeof(int));
    int qSize = 0;

    for (int i = 1; i <= n; i++) {
        Q[qSize++] = i;     /* Q = C */
    }

    for (int i = 1; i <= n - 1; i++) {
        /* Allocate a new internal node z */
        int zIdx = treeSize++;
        tree[zIdx].character = '\0';
        tree[zIdx].left = 0;
        tree[zIdx].right = 0;

        /* x = EXTRACT-MIN(Q) */
        int pos = ExtractMin(Q, qSize);
        int x = Q[pos];
        RemoveAt(Q, &qSize, pos);

        /* y = EXTRACT-MIN(Q) */
        pos = ExtractMin(Q, qSize);
        int y = Q[pos];
        RemoveAt(Q, &qSize, pos);

        tree[zIdx].left = x;
        tree[zIdx].right = y;
        tree[zIdx].freq = tree[x].freq + tree[y].freq;

        /* INSERT(Q, z) */
        Q[qSize++] = zIdx;
    }

    int root = Q[0];
    free(Q);
    return root;
}

/* Print codes by traversing left/right links; 'code' is a reusable buffer */
void printCodes(int nodeIdx, char *code, int depth) {
    if (nodeIdx == 0) return;

    /* Leaf node */
    if (tree[nodeIdx].left == 0 && tree[nodeIdx].right == 0) {
        code[depth] = '\0';
        printf("Character '%c' -> Code: %s\n", tree[nodeIdx].character, code);
        return;
    }

    code[depth] = '0';
    printCodes(tree[nodeIdx].left, code, depth + 1);
    code[depth] = '1';
    printCodes(tree[nodeIdx].right, code, depth + 1);
}

int main(void) {
    int n;

    printf("Enter the number of distinct characters (n): ");
    scanf("%d", &n);

    if (n < 1) {
        printf("Need at least one character.\n");
        return 1;
    }

    /* n leaves + (n - 1) internal nodes + index 0 as NIL = 2n entries */
    tree = (Node *)calloc(2 * n + 1, sizeof(Node));
    if (tree == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return 1;
    }
    treeSize = n + 1;

    printf("\nEnter details for each alphabet element (Character and Frequency):\n");
    for (int i = 1; i <= n; i++) {
        printf("Element %d -> Enter Character and Frequency: ", i);
        scanf(" %c %d", &tree[i].character, &tree[i].freq);
        tree[i].left = 0;
        tree[i].right = 0;
    }

    int rootNodeIndex = Huffman(n);

    /* Code length can never exceed n - 1; +1 for the terminator */
    char *code = (char *)malloc(n + 1);

    printf("\n============================================\n");
    printf("Generated Huffman Prefix Binary Tree Codes:\n");
    printCodes(rootNodeIndex, code, 0);
    printf("============================================\n");

    free(code);
    free(tree);
    return 0;
}
