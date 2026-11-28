#include <stdio.h>
#include <stdlib.h>

#define MAXV 100
#define MAXE 1000
#define INF 1000000000

typedef struct {
    int u, v, w;
} Edge;

int parent[MAXV], rankSet[MAXV];

// Find operation
int findSet(int x) {
    if (parent[x] != x)
        parent[x] = findSet(parent[x]);

    return parent[x];
}

// Union operation
void unionSet(int a, int b) {
    a = findSet(a);
    b = findSet(b);

    if (a == b) return;

    if (rankSet[a] < rankSet[b])
        parent[a] = b;

    else if (rankSet[a] > rankSet[b])
        parent[b] = a;

    else {
        parent[b] = a;
        rankSet[a]++;
    }
}

// Compare edges
int cmp(const void *a, const void *b) {
    const Edge *x = a, *y = b;

    return (x->w > y->w) - (x->w < y->w);
}

// Kruskal's Algorithm
void kruskal(int V, int E, Edge e[]) {
    int i, count = 0, total = 0;

    qsort(e, E, sizeof(Edge), cmp);

    for (i = 0; i < V; i++) {
        parent[i] = i;
        rankSet[i] = 0;
    }

    printf("\\nKruskal MST edges:\\n");

    for (i = 0; i < E && count < V - 1; i++) {
        int a = findSet(e[i].u);
        int b = findSet(e[i].v);

        if (a != b) {
            printf("%d - %d : %d\\n",
                   e[i].u, e[i].v, e[i].w);

            total += e[i].w;
            count++;

            unionSet(a, b);
        }
    }

    if (count == V - 1)
        printf("Total weight = %d\\n", total);
    else
        printf("Graph is disconnected; no MST exists.\\n");
}

// Prim's Algorithm
void prim(int V, int g[MAXV][MAXV]) {
    int key[MAXV], used[MAXV] = {0}, par[MAXV];

    int i, count, total = 0;

    for (i = 0; i < V; i++) {
        key[i] = INF;
        par[i] = -1;
    }

    key[0] = 0;

    for (count = 0; count < V; count++) {
        int u = -1, best = INF;

        for (i = 0; i < V; i++) {
            if (!used[i] && key[i] < best) {
                best = key[i];
                u = i;
            }
        }

        if (u == -1) break;

        used[u] = 1;

        for (i = 0; i < V; i++) {
            if (g[u][i] > 0 && !used[i] &&
                g[u][i] < key[i]) {

                key[i] = g[u][i];
                par[i] = u;
            }
        }
    }

    printf("\\nPrim MST edges:\\n");

    for (i = 1; i < V; i++) {
        if (par[i] == -1) {
            printf("Graph is disconnected; no MST exists.\\n");
            return;
        }

        printf("%d - %d : %d\\n", par[i], i, key[i]);

        total += key[i];
    }

    printf("Total weight = %d\\n", total);
}

// Main Function
int main(void) {
    int V, E, i;
    int g[MAXV][MAXV] = {{0}};

    Edge edges[MAXE];

    printf("Enter number of vertices and edges: ");

    if (scanf("%d%d", &V, &E) != 2 ||
        V < 1 || V > MAXV ||
        E < 0 || E > MAXE) {

        printf("Invalid graph size.\\n");
        return 1;
    }

    printf("Enter edges as: u v weight\\n");

    for (i = 0; i < E; i++) {
        int u, v, w;

        if (scanf("%d%d%d", &u, &v, &w) != 3 ||
            u < 0 || u >= V ||
            v < 0 || v >= V ||
            u == v || w <= 0) {

            printf("Invalid edge input.\\n");
            return 1;
        }

        edges[i] = (Edge){u, v, w};

        g[u][v] = g[v][u] = w;
    }

    if (V == 1) {
        printf("Single vertex: MST weight = 0\\n");
        return 0;
    }

    kruskal(V, E, edges);
    prim(V, g);

    return 0;
}
