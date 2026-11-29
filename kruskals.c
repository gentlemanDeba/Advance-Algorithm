#include <stdio.h>
#include <stdlib.h>

/* Edge set 'E' from the book */
typedef struct {
    int u;
    int v;
    double cost;    /* cost[u,v] */
} Edge;

/* Comparator for qsort: non-decreasing order of cost */
int compareEdges(const void *pa, const void *pb) {
    const Edge *a = (const Edge *)pa;
    const Edge *b = (const Edge *)pb;
    if (a->cost < b->cost) return -1;
    if (a->cost > b->cost) return 1;
    return 0;
}

/* Global parent array matching the book's naming */
int *parent = NULL;

/* Find(i) */
int Find(int i) {
    while (parent[i] > 0) {
        i = parent[i];
    }
    return i;
}

/* Union(i, j) */
void Union(int i, int j) {
    parent[i] = j;
}

/* Kruskal(E, cost, n, t) */
double Kruskal(Edge *E, int e_count, int n, int **t) {
    /* Sort all edges instead of using a heap */
    qsort(E, e_count, sizeof(Edge), compareEdges);

    /* Each vertex starts in its own set */
    parent = (int *)malloc((n + 1) * sizeof(int));
    for (int k = 0; k <= n; k++) {
        parent[k] = -1;
    }

    int i = 0;              /* Count of tree edges added */
    double mincost = 0.0;
    int edgeIndex = 0;      /* Next sorted edge to examine */

    while ((i < n - 1) && (edgeIndex < e_count)) {
        Edge currentEdge = E[edgeIndex++];
        int u = currentEdge.u;
        int v = currentEdge.v;

        int j = Find(u);
        int k = Find(v);

        /* Different roots: adding this edge forms no cycle */
        if (j != k) {
            i = i + 1;
            t[i][1] = u;
            t[i][2] = v;
            mincost = mincost + currentEdge.cost;
            Union(j, k);
        }
    }

    free(parent);
    parent = NULL;

    if (i != n - 1) {
        printf("\nno spanning tree\n");
        return -1;
    } else {
        return mincost;
    }
}

int main(void) {
    int n, e_count;

    printf("Enter the number of vertices (n): ");
    scanf("%d", &n);

    printf("Enter the total number of edges: ");
    scanf("%d", &e_count);

    Edge *E = (Edge *)malloc((e_count > 0 ? e_count : 1) * sizeof(Edge));
    if (E == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return 1;
    }

    printf("\nEnter details for each edge (Vertex numbers should be 1-based index):\n");
    for (int idx = 0; idx < e_count; idx++) {
        printf("Edge %d -> Enter source (u), destination (v), and weight (cost): ", idx + 1);
        scanf("%d %d %lf", &E[idx].u, &E[idx].v, &E[idx].cost);
    }

    /* t has n rows and 3 columns, all zero-initialised */
    int **t = (int **)malloc((n > 0 ? n : 1) * sizeof(int *));
    for (int i = 0; i < n; i++) {
        t[i] = (int *)calloc(3, sizeof(int));
    }

    double totalMincost = Kruskal(E, e_count, n, t);

    if (totalMincost != -1) {
        printf("\n============================================\n");
        printf("Edges included in the Minimum Cost Spanning Tree (t):\n");
        for (int idx = 1; idx < n; idx++) {
            printf("Edge %d: (%d, %d)\n", idx, t[idx][1], t[idx][2]);
        }
        printf("\nTotal Minimum Cost (mincost): %g\n", totalMincost);
        printf("============================================\n");
    }

    for (int i = 0; i < n; i++) {
        free(t[i]);
    }
    free(t);
    free(E);
    return 0;
}
