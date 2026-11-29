#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <stdbool.h>

/* Custom high-value threshold representing Infinity (INF) for unlinked nodes */
#define INF INT_MAX

/* Edge component in set E as defined in CLRS */
typedef struct {
    int u;      /* Source vertex u */
    int v;      /* Destination vertex v */
    int w;      /* Edge weight w(u, v) */
} Edge;

/* Vertex attributes */
typedef struct {
    int d;      /* v.d  (shortest-path estimate) */
    int pi;     /* v.pi (predecessor, 0 represents NIL) */
} Vertex;

/* INITIALIZE-SINGLE-SOURCE(G, s) */
void InitializeSingleSource(int n, int s, Vertex *vertices) {
    for (int v = 1; v <= n; v++) {
        vertices[v].d = INF;
        vertices[v].pi = 0;
    }
    vertices[s].d = 0;
}

/* RELAX(u, v, w) */
void Relax(int u, int v, int weight, Vertex *vertices) {
    if (vertices[u].d != INF && vertices[v].d > vertices[u].d + weight) {
        vertices[v].d = vertices[u].d + weight;
        vertices[v].pi = u;
    }
}

/* BELLMAN-FORD(G, w, s) */
bool BellmanFord(const Edge *E, int n, int e_count, int s, Vertex *vertices) {
    InitializeSingleSource(n, s, vertices);

    for (int i = 1; i <= n - 1; i++) {
        for (int j = 0; j < e_count; j++) {
            Relax(E[j].u, E[j].v, E[j].w, vertices);
        }
    }

    /* Check for negative-weight cycles */
    for (int j = 0; j < e_count; j++) {
        int u = E[j].u;
        int v = E[j].v;
        int weight = E[j].w;

        if (vertices[u].d != INF && vertices[v].d > vertices[u].d + weight) {
            return false;
        }
    }
    return true;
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
        printf("Edge %d -> Enter source (u), destination (v), and weight w(u,v): ", idx + 1);
        scanf("%d %d %d", &E[idx].u, &E[idx].v, &E[idx].w);
    }

    int s;
    printf("\nEnter the source vertex (s): ");
    scanf("%d", &s);

    Vertex *vertices = (Vertex *)calloc(n + 1, sizeof(Vertex));
    if (vertices == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        free(E);
        return 1;
    }

    bool success = BellmanFord(E, n, e_count, s, vertices);

    printf("\n============================================\n");
    if (!success) {
        printf("Graph contains a negative-weight cycle! (No shortest paths exist)\n");
    } else {
        printf("Shortest path results from source vertex %d:\n\n", s);
        for (int v = 1; v <= n; v++) {
            printf("Vertex %d -> Distance: ", v);
            if (vertices[v].d == INF) {
                printf("INF (Unreachable)");
            } else {
                printf("%d", vertices[v].d);
            }

            printf(" | Predecessor (pi): ");
            if (vertices[v].pi == 0) {
                printf("NIL\n");
            } else {
                printf("%d\n", vertices[v].pi);
            }
        }
    }
    printf("============================================\n");

    free(E);
    free(vertices);
    return 0;
}
