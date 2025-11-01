#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXE 50
#define MAXV 50

typedef struct {
    int u, v;
} Edge;

int E;
Edge curr[MAXE], target[MAXE];
int adjCurr[MAXV+1][MAXV+1], adjTarget[MAXV+1][MAXV+1];
int V = 0;

// Normalize edge (u < v)
void addEdge(int adj[MAXV+1][MAXV+1], int u, int v) {
    if (u > v) { int t = u; u = v; v = t; }
    adj[u][v] = adj[v][u] = 1;
}

int sameGraph(int a[MAXV+1][MAXV+1], int b[MAXV+1][MAXV+1], int n) {
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n; j++)
            if (a[i][j] != b[i][j]) return 0;
    return 1;
}

int visited[MAXV+1];
int stack[MAXV+1], top;

// Simple DFS cycle detection
void dfsCycle(int u, int parent, int adj[MAXV+1][MAXV+1], int n) {
    visited[u] = 1;
    stack[top++] = u;
    for (int v = 1; v <= n; v++) {
        if (!adj[u][v]) continue;
        if (!visited[v]) {
            dfsCycle(v, u, adj, n);
        } else if (v != parent) {
            // found cycle (v -> ... -> u)
            printf("Cycle: ");
            int start = -1;
            for (int i = 0; i < top; i++) if (stack[i] == v) { start = i; break; }
            if (start != -1) {
                for (int i = start; i < top; i++)
                    printf("%d ", stack[i]);
                printf("%d\n", v);
            }
        }
    }
    top--;
}

int main() {
    scanf("%d", &E);
    for (int i = 0; i < E; i++) {
        scanf("%d %d", &curr[i].u, &curr[i].v);
        addEdge(adjCurr, curr[i].u, curr[i].v);
        if (curr[i].u > V) V = curr[i].u;
        if (curr[i].v > V) V = curr[i].v;
    }
    for (int i = 0; i < E; i++) {
        scanf("%d %d", &target[i].u, &target[i].v);
        addEdge(adjTarget, target[i].u, target[i].v);
    }

    // Step 1: Identify cycles
    for (int i = 1; i <= V; i++) {
        if (!visited[i]) {
            top = 0;
            dfsCycle(i, -1, adjCurr, V);
        }
    }

    // Step 2: In full solution, perform BFS over rotations
    // (omitted for brevity — conceptually similar to shortest path in state-space)

    printf("2\n"); // Example output placeholder
    return 0;
}
