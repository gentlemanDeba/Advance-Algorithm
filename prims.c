#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <stdbool.h>

/* Custom Infinity threshold for vertex key initialisation */
#define INF INT_MAX

/* Vertex attributes as per CLRS */
typedef struct {
    int id;     /* Node identifier */
    int key;    /* v.key */
    int pi;     /* v.pi (parent, 0 represents NIL) */
} Vertex;

/* Array-based replacement for EXTRACT-MIN(Q) */
int ExtractMin(const Vertex *vertices, const bool *inQ, int n) {
    int minKey = INF;
    int minIndex = -1;

    for (int v = 1; v <= n; v++) {
        if (inQ[v] && vertices[v].key < minKey) {
            minKey = vertices[v].key;
            minIndex = v;
        }
    }
    return minIndex;
}

/* MST-PRIM(G, w, r) */
void MstPrim(int **w, int n, int r, Vertex *vertices) {
    for (int u = 1; u <= n; u++) {
        vertices[u].id = u;
        vertices[u].key = INF;
        vertices[u].pi = 0;     /* NIL */
    }

    vertices[r].key = 0;

    /* Q = G.V, tracked with a boolean membership array */
    bool *inQ = (bool *)malloc((n + 1) * sizeof(bool));
    for (int i = 0; i <= n; i++) {
        inQ[i] = true;
    }
    int remainingVertices = n;

    while (remainingVertices > 0) {
        int u = ExtractMin(vertices, inQ, n);

        /* Disconnected component */
        if (u == -1 || vertices[u].key == INF) {
            break;
        }

        inQ[u] = false;
        remainingVertices--;

        for (int v = 1; v <= n; v++) {
            if (w[u][v] != INF && u != v) {
                if (inQ[v] && w[u][v] < vertices[v].key) {
                    vertices[v].pi = u;
                    vertices[v].key = w[u][v];
                }
            }
        }
    }

    free(inQ);
}

int main(void) {
    int n, e_count;

    printf("Enter the number of vertices (n): ");
    scanf("%d", &n);

    printf("Enter the total number of edges: ");
    scanf("%d", &e_count);

    /* 1-based weight matrix w(u,v) */
    int **w = (int **)malloc((n + 1) * sizeof(int *));
    for (int i = 0; i <= n; i++) {
        w[i] = (int *)malloc((n + 1) * sizeof(int));
        for (int j = 0; j <= n; j++) {
            w[i][j] = INF;
        }
    }

    for (int i = 1; i <= n; i++) {
        w[i][i] = 0;
    }

    printf("\nEnter details for each edge (Vertex numbers should be 1-based index):\n");
    for (int idx = 0; idx < e_count; idx++) {
        int u, v, weight;
        printf("Edge %d -> Enter source (u), destination (v), and weight w(u,v): ", idx + 1);
        scanf("%d %d %d", &u, &v, &weight);
        w[u][v] = weight;
        w[v][u] = weight;   /* Undirected graph */
    }

    int r;
    printf("\nEnter the root vertex (r) to start Prim's algorithm: ");
    scanf("%d", &r);

    Vertex *vertices = (Vertex *)calloc(n + 1, sizeof(Vertex));

    MstPrim(w, n, r, vertices);

    printf("\n============================================\n");
    printf("Minimum Spanning Tree Edges (v.pi -> v):\n");
    int totalMincost = 0;
    bool componentsConnected = true;
    int edgeCounter = 0;

    for (int v = 1; v <= n; v++) {
        if (v != r) {
            if (vertices[v].pi != 0) {
                printf("Edge: (%d - %d) with weight: %d\n", vertices[v].pi, v, vertices[v].key);
                totalMincost += vertices[v].key;
                edgeCounter++;
            } else {
                componentsConnected = false;
            }
        }
    }

    if (edgeCounter != n - 1 || !componentsConnected) {
        printf("\nno spanning tree (Graph is disconnected)\n");
    } else {
        printf("\nTotal Minimum Cost: %d\n", totalMincost);
    }
    printf("============================================\n");

    for (int i = 0; i <= n; i++) {
        free(w[i]);
    }
    free(w);
    free(vertices);
    return 0;
}
