#include <stdio.h>
#include <stdlib.h>
#include <float.h>
#include <stdbool.h>
#include <string.h>
#include "simulation.h"

// ---------- Helper: minDistance (for Dijkstra) ----------
int minDistance(double dist[], bool visited[], int n) {
    double min = DBL_MAX;
    int min_index = -1;
    for (int v = 0; v < n; v++) {
        if (!visited[v] && dist[v] <= min) {
            min = dist[v];
            min_index = v;
        }
    }
    return min_index;
}

// ---------- Dijkstra (as before) ----------
void findShortestPath(Graph* graph, int src, int dest, Block** blockchainTail, Block** chainHead) {
    int n = graph->numNodes;

    double* dist = malloc(n * sizeof(double));
    bool* visited = malloc(n * sizeof(bool));
    int* parent = malloc(n * sizeof(int));

    if (!dist || !visited || !parent) {
        printf("Memory allocation failed\n");
        return;
    }

    // Initialize
    for (int i = 0; i < n; i++) {
        dist[i] = DBL_MAX;
        visited[i] = false;
        parent[i] = -1;
    }

    dist[src] = 0.0;

    // Dijkstra main loop
    for (int count = 0; count < n - 1; count++) {
        int u = minDistance(dist, visited, n);
        if (u == -1) break;
        visited[u] = true;

        Edge* e = graph->nodes[u].edges;
        while (e != NULL) {
            int v = e->dest;
            double cost = e->base_cost + e->load;

            if (!visited[v] && dist[u] != DBL_MAX && dist[u] + cost < dist[v]) {
                dist[v] = dist[u] + cost;
                parent[v] = u;
            }
            e = e->next;
        }
    }

    // No path
    if (dist[dest] == DBL_MAX) {
        printf("\nNo path exists from %s to %s.\n", graph->nodes[src].name, graph->nodes[dest].name);
        char log[256];
        snprintf(log, sizeof(log), "ROUTE_FAIL src=%d dest=%d", src, dest);
        *blockchainTail = addBlock(*blockchainTail, log);
        goto cleanup_dijkstra;
    }

    // Reconstruct path
    int path[256];
    int idx = 0;
    for (int v = dest; v != -1; v = parent[v]) {
        path[idx++] = v;
    }

    printf("\n[Dijkstra] Shortest path from %s to %s: ", graph->nodes[src].name, graph->nodes[dest].name);
    for (int i = idx - 1; i >= 0; i--) {
        printf("%s", graph->nodes[path[i]].name);
        if (i != 0) printf(" -> ");
    }
    printf("\nTotal cost: %.2f\n", dist[dest]);

    // Log to blockchain
    {
        char log[256];
        char pathStr[256] = "";
        for (int i = idx - 1; i >= 0; i--) {
            char tmp[16];
            snprintf(tmp, sizeof(tmp), "%d", path[i]);
            strcat(pathStr, tmp);
            if (i > 0) strcat(pathStr, "-");
        }
        snprintf(log, sizeof(log), "ALGO=Dijkstra SRC=%d DST=%d PATH=%s COST=%.2f",
                 src, dest, pathStr, dist[dest]);
        *blockchainTail = addBlock(*blockchainTail, log);
        saveBlockchain(*chainHead, "ledger.txt");
    }

cleanup_dijkstra:
    free(dist);
    free(visited);
    free(parent);
}

// ---------- Bellman-Ford ----------
void bellmanFord(Graph* graph, int src, int dest, Block** blockchainTail) {
    int n = graph->numNodes;

    double* dist = malloc(n * sizeof(double));
    int* parent = malloc(n * sizeof(int));

    if (!dist || !parent) {
        printf("Memory allocation failed\n");
        return;
    }

    // Initialize
    for (int i = 0; i < n; i++) {
        dist[i] = DBL_MAX;
        parent[i] = -1;
    }
    dist[src] = 0.0;

    // Relax edges up to (n-1) times
    for (int iter = 0; iter < n - 1; iter++) {
        bool changed = false;
        for (int u = 0; u < n; u++) {
            Edge* e = graph->nodes[u].edges;
            while (e != NULL) {
                int v = e->dest;
                double weight = e->base_cost + e->load;
                if (dist[u] != DBL_MAX && dist[u] + weight < dist[v]) {
                    dist[v] = dist[u] + weight;
                    parent[v] = u;
                    changed = true;
                }
                e = e->next;
            }
        }
        if (!changed) break;
    }

    // Check for negative-weight cycles (not likely in this simulation but included for correctness)
    bool negativeCycle = false;
    for (int u = 0; u < n; u++) {
        Edge* e = graph->nodes[u].edges;
        while (e != NULL) {
            int v = e->dest;
            double weight = e->base_cost + e->load;
            if (dist[u] != DBL_MAX && dist[u] + weight < dist[v]) {
                negativeCycle = true;
                break;
            }
            e = e->next;
        }
        if (negativeCycle) break;
    }

    if (negativeCycle) {
        printf("\n[Bellman-Ford] Negative weight cycle detected. Cannot compute shortest path reliably.\n");
        char log[256];
        snprintf(log, sizeof(log), "ALGO=BellmanFord NEGATIVE_CYCLE src=%d", src);
        *blockchainTail = addBlock(*blockchainTail, log);
        goto cleanup_bf;
    }

    if (dist[dest] == DBL_MAX) {
        printf("\n[Bellman-Ford] No path exists from %s to %s.\n", graph->nodes[src].name, graph->nodes[dest].name);
        char log[256];
        snprintf(log, sizeof(log), "ALGO=BellmanFord ROUTE_FAIL src=%d dest=%d", src, dest);
        *blockchainTail = addBlock(*blockchainTail, log);
        goto cleanup_bf;
    }

    // Reconstruct path
    int path[256];
    int idx = 0;
    for (int v = dest; v != -1; v = parent[v]) {
        path[idx++] = v;
    }

    printf("\n[Bellman-Ford] Shortest path from %s to %s: ", graph->nodes[src].name, graph->nodes[dest].name);
    for (int i = idx - 1; i >= 0; i--) {
        printf("%s", graph->nodes[path[i]].name);
        if (i != 0) printf(" -> ");
    }
    printf("\nTotal cost: %.2f\n", dist[dest]);

    // Log to blockchain
    {
        char log[256];
        char pathStr[256] = "";
        for (int i = idx - 1; i >= 0; i--) {
            char tmp[16];
            snprintf(tmp, sizeof(tmp), "%d", path[i]);
            strcat(pathStr, tmp);
            if (i > 0) strcat(pathStr, "-");
        }
        snprintf(log, sizeof(log), "ALGO=BellmanFord SRC=%d DST=%d PATH=%s COST=%.2f",
                 src, dest, pathStr, dist[dest]);
        *blockchainTail = addBlock(*blockchainTail, log);
    }

cleanup_bf:
    free(dist);
    free(parent);
}
