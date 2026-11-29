#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

/* Infinite representation threshold for unlinked matrix pairs */
#define INF 999999.0

/* Dijkstra Single-Source Shortest Path Algorithm */
void Dijkstra(int n, int v0, double **l, double *D) {
    /* S tracks vertices whose shortest paths from v0 are determined */
    bool *S = (bool *)calloc(n + 1, sizeof(bool));
    if (S == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }

    S[v0] = true;   /* S = {v0} */

    for (int v = 1; v <= n; v++) {
        D[v] = l[v0][v];
    }

    for (int step = 1; step <= n - 1; step++) {
        /* Choose a vertex w in V - S such that D[w] is a minimum */
        int w = -1;
        double minDistance = INF;

        for (int v = 1; v <= n; v++) {
            if (!S[v] && D[v] < minDistance) {
                minDistance = D[v];
                w = v;
            }
        }

        /* Stop if remaining nodes are unreachable */
        if (w == -1 || minDistance >= INF) {
            break;
        }

        S[w] = true;

        for (int v = 1; v <= n; v++) {
            if (!S[v]) {
                if (D[w] + l[w][v] < D[v]) {
                    D[v] = D[w] + l[w][v];
                }
            }
        }
    }

    free(S);
}

int main(void) {
    int n, e_count;

    printf("Enter the number of vertices (n): ");
    scanf("%d", &n);

    printf("Enter the total number of edges: ");
    scanf("%d", &e_count);

    /* 1-based edge label matrix l(u, v) */
    double **l = (double **)malloc((n + 1) * sizeof(double *));
    for (int i = 0; i <= n; i++) {
        l[i] = (double *)malloc((n + 1) * sizeof(double));
        for (int j = 0; j <= n; j++) {
            l[i][j] = INF;
        }
    }

    for (int i = 1; i <= n; i++) {
        l[i][i] = 0.0;
    }

    printf("\nEnter details for each edge (Vertex numbers should be 1-based index):\n");
    for (int idx = 0; idx < e_count; idx++) {
        int u, v;
        double weight;
        printf("Edge %d -> Enter source (u), destination (v), and weight l(u,v): ", idx + 1);
        scanf("%d %d %lf", &u, &v, &weight);
        l[u][v] = weight;   /* Directed graph */
    }

    int v0;
    printf("\nEnter the source vertex (v0): ");
    scanf("%d", &v0);

    double *D = (double *)malloc((n + 1) * sizeof(double));
    for (int i = 0; i <= n; i++) {
        D[i] = INF;
    }

    Dijkstra(n, v0, l, D);

    printf("\n============================================\n");
    printf("Shortest path distances from source vertex %d:\n", v0);
    for (int v = 1; v <= n; v++) {
        printf("To vertex %d -> Minimum Distance (D[%d]): ", v, v);
        if (D[v] >= INF) {
            printf("INF (Unreachable)\n");
        } else {
            printf("%g\n", D[v]);
        }
    }
    printf("============================================\n");

    for (int i = 0; i <= n; i++) {
        free(l[i]);
    }
    free(l);
    free(D);
    return 0;
}
