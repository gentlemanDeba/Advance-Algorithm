#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

/* Large constant representing infinity for unconnected pairs */
#define INF INT_MAX

/* Allocate a (rows x cols) int matrix filled with 'init' */
int **allocMatrix(int rows, int cols, int init) {
    int **m = (int **)malloc(rows * sizeof(int *));
    for (int i = 0; i < rows; i++) {
        m[i] = (int *)malloc(cols * sizeof(int));
        for (int j = 0; j < cols; j++) {
            m[i][j] = init;
        }
    }
    return m;
}

void freeMatrix(int **m, int rows) {
    for (int i = 0; i < rows; i++) {
        free(m[i]);
    }
    free(m);
}

/* All-Pairs Shortest Path */
void AllPairsShortestPath(int **C, int n, int **A) {
    /* A^0: A[i][j] = C[i][j] */
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            A[i][j] = C[i][j];
        }
    }

    /* k is the intermediate vertex allowed on paths */
    for (int k = 1; k <= n; k++) {
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= n; j++) {
                if (A[i][k] != INF && A[k][j] != INF) {
                    if (A[i][k] + A[k][j] < A[i][j]) {
                        A[i][j] = A[i][k] + A[k][j];
                    }
                }
            }
        }
    }
}

int main(void) {
    int n, e_count;

    printf("Enter the number of vertices (n): ");
    scanf("%d", &n);

    printf("Enter the total number of edges: ");
    scanf("%d", &e_count);

    /* 1-based cost matrix C */
    int **C = allocMatrix(n + 1, n + 1, INF);

    for (int i = 1; i <= n; i++) {
        C[i][i] = 0;
    }

    printf("\nEnter details for each directed edge (Vertex numbers should be 1-based index):\n");
    for (int idx = 0; idx < e_count; idx++) {
        int u, v, weight;
        printf("Edge %d -> Enter source (u), destination (v), and weight/cost C[u][v]: ", idx + 1);
        scanf("%d %d %d", &u, &v, &weight);
        C[u][v] = weight;
    }

    int **A = allocMatrix(n + 1, n + 1, INF);

    AllPairsShortestPath(C, n, A);

    printf("\n============================================\n");
    printf("Final All-Pairs Shortest Path Matrix (Matrix A):\n");
    printf("============================================\n");

    printf("     ");
    for (int j = 1; j <= n; j++) {
        printf("To %2d ", j);
    }
    printf("\n");

    for (int i = 1; i <= n; i++) {
        printf("From %2d: ", i);
        for (int j = 1; j <= n; j++) {
            if (A[i][j] == INF) {
                printf("%5s", "INF ");
            } else {
                printf("%5d ", A[i][j]);
            }
        }
        printf("\n");
    }
    printf("============================================\n");

    freeMatrix(C, n + 1);
    freeMatrix(A, n + 1);
    return 0;
}
