#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <stdbool.h>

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

/* Copy capacity matrix into a fresh residual graph G_f (initially G_f = G) */
int **copyMatrix(int **src, int n) {
    int **dst = allocMatrix(n + 1, n + 1, 0);
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            dst[i][j] = src[i][j];
        }
    }
    return dst;
}

/* Print the flow on each original edge: flow(u,v) = c(u,v) - residual(u,v) */
void printFlow(int **cap, int **residual, int n) {
    printf("Flow on each edge (flow/capacity):\n");
    for (int u = 1; u <= n; u++) {
        for (int v = 1; v <= n; v++) {
            if (cap[u][v] > 0) {
                int f = cap[u][v] - residual[u][v];
                if (f < 0) f = 0;   /* flow cancelled by an antiparallel edge */
                printf("  (%d -> %d): %d/%d\n", u, v, f, cap[u][v]);
            }
        }
    }
}

/* ---------------------------------------------------------------
   FORD-FULKERSON: augmenting path found with DFS
   --------------------------------------------------------------- */

/* DFS in residual graph; records the path in parent[] */
bool dfsFindPath(int **residual, int n, int u, int t, bool *visited, int *parent) {
    visited[u] = true;
    if (u == t) {
        return true;
    }
    for (int v = 1; v <= n; v++) {
        if (!visited[v] && residual[u][v] > 0) {
            parent[v] = u;
            if (dfsFindPath(residual, n, v, t, visited, parent)) {
                return true;
            }
        }
    }
    return false;
}

int FordFulkerson(int **cap, int n, int s, int t, int **residual) {
    /* Residual graph G_f starts as a copy of G */
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            residual[i][j] = cap[i][j];
        }
    }

    bool *visited = (bool *)malloc((n + 1) * sizeof(bool));
    int *parent = (int *)malloc((n + 1) * sizeof(int));
    int maxFlow = 0;
    int paths = 0;

    while (1) {
        for (int i = 0; i <= n; i++) {
            visited[i] = false;
            parent[i] = 0;
        }

        /* Find any augmenting path p from s to t using DFS */
        if (!dfsFindPath(residual, n, s, t, visited, parent)) {
            break;
        }

        /* Bottleneck: residual capacity c_f(p) = min over path edges */
        int pathFlow = INT_MAX;
        for (int v = t; v != s; v = parent[v]) {
            int u = parent[v];
            if (residual[u][v] < pathFlow) {
                pathFlow = residual[u][v];
            }
        }

        /* Augment: reduce forward edges, increase backward edges */
        for (int v = t; v != s; v = parent[v]) {
            int u = parent[v];
            residual[u][v] -= pathFlow;
            residual[v][u] += pathFlow;
        }

        maxFlow += pathFlow;
        paths++;
    }

    printf("Augmenting paths used (DFS): %d\n", paths);

    free(visited);
    free(parent);
    return maxFlow;
}

/* ---------------------------------------------------------------
   EDMONDS-KARP: augmenting path found with BFS (fewest edges)
   --------------------------------------------------------------- */

bool bfsFindPath(int **residual, int n, int s, int t, int *parent) {
    bool *visited = (bool *)calloc(n + 1, sizeof(bool));
    int *queue = (int *)malloc((n + 1) * sizeof(int));
    int head = 0, tail = 0;

    for (int i = 0; i <= n; i++) {
        parent[i] = 0;
    }

    queue[tail++] = s;
    visited[s] = true;

    while (head < tail && !visited[t]) {
        int u = queue[head++];
        for (int v = 1; v <= n; v++) {
            if (!visited[v] && residual[u][v] > 0) {
                visited[v] = true;
                parent[v] = u;
                queue[tail++] = v;
            }
        }
    }

    bool found = visited[t];
    free(visited);
    free(queue);
    return found;
}

int EdmondsKarp(int **cap, int n, int s, int t, int **residual) {
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            residual[i][j] = cap[i][j];
        }
    }

    int *parent = (int *)malloc((n + 1) * sizeof(int));
    int maxFlow = 0;
    int paths = 0;

    /* Shortest (fewest-edge) augmenting path via BFS */
    while (bfsFindPath(residual, n, s, t, parent)) {
        int pathFlow = INT_MAX;
        for (int v = t; v != s; v = parent[v]) {
            int u = parent[v];
            if (residual[u][v] < pathFlow) {
                pathFlow = residual[u][v];
            }
        }

        for (int v = t; v != s; v = parent[v]) {
            int u = parent[v];
            residual[u][v] -= pathFlow;
            residual[v][u] += pathFlow;
        }

        maxFlow += pathFlow;
        paths++;
    }

    printf("Augmenting paths used (BFS): %d\n", paths);

    free(parent);
    return maxFlow;
}

int main(void) {
    int n, e_count;

    printf("Enter the number of vertices (n): ");
    scanf("%d", &n);

    printf("Enter the total number of edges: ");
    scanf("%d", &e_count);

    /* 1-based capacity matrix c(u, v); 0 means no edge */
    int **cap = allocMatrix(n + 1, n + 1, 0);

    printf("\nEnter details for each directed edge (Vertex numbers should be 1-based index):\n");
    for (int idx = 0; idx < e_count; idx++) {
        int u, v, c;
        printf("Edge %d -> Enter source (u), destination (v), and capacity c(u,v): ", idx + 1);
        scanf("%d %d %d", &u, &v, &c);
        cap[u][v] += c;     /* parallel edges are merged */
    }

    int s, t;
    printf("\nEnter the source vertex (s): ");
    scanf("%d", &s);
    printf("Enter the sink vertex (t): ");
    scanf("%d", &t);

    if (s == t) {
        printf("Source and sink must be different.\n");
        freeMatrix(cap, n + 1);
        return 1;
    }

    int **residual = allocMatrix(n + 1, n + 1, 0);

    printf("\n============================================\n");
    printf("FORD-FULKERSON (DFS)\n");
    printf("============================================\n");
    int flowFF = FordFulkerson(cap, n, s, t, residual);
    printf("Maximum flow from %d to %d: %d\n\n", s, t, flowFF);
    printFlow(cap, residual, n);

    printf("\n============================================\n");
    printf("EDMONDS-KARP (BFS)\n");
    printf("============================================\n");
    int flowEK = EdmondsKarp(cap, n, s, t, residual);
    printf("Maximum flow from %d to %d: %d\n\n", s, t, flowEK);
    printFlow(cap, residual, n);
    printf("============================================\n");

    freeMatrix(cap, n + 1);
    freeMatrix(residual, n + 1);
    return 0;
}
