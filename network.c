#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "network.h"

// Graph Creation & Management Functions

Graph* createGraph(int n) {
    Graph* graph = (Graph*)malloc(sizeof(Graph));
    graph->numNodes = n;
    graph->nodes = (Node*)malloc(n * sizeof(Node));

    for (int i = 0; i < n; i++) {
        graph->nodes[i].id = i;
        snprintf(graph->nodes[i].name, MAX_NAME_LEN, "Node_%d", i);
        graph->nodes[i].edges = NULL;
    }
    return graph;
}

void addEdge(Graph* graph, int src, int dest, double cost) {
    if (src >= graph->numNodes || dest >= graph->numNodes) {
        printf("Invalid edge (%d -> %d)\n", src, dest);
        return;
    }

    Edge* newEdge = (Edge*)malloc(sizeof(Edge));
    newEdge->dest = dest;
    newEdge->base_cost = cost;
    newEdge->load = 0;
    newEdge->next = graph->nodes[src].edges;
    graph->nodes[src].edges = newEdge;
}

void displayGraph(const Graph* graph) {
    printf("\n--- Network Topology ---\n");
    for (int i = 0; i < graph->numNodes; i++) {
        printf("%s -> ", graph->nodes[i].name);
        Edge* temp = graph->nodes[i].edges;
        while (temp) {
            printf("(%d, cost=%.2f, load=%.1f) ", temp->dest, temp->base_cost, temp->load);
            temp = temp->next;
        }
        printf("\n");
    }
}

void freeGraph(Graph* graph) {
    for (int i = 0; i < graph->numNodes; i++) {
        Edge* temp = graph->nodes[i].edges;
        while (temp) {
            Edge* next = temp->next;
            free(temp);
            temp = next;
        }
    }
    free(graph->nodes);
    free(graph);
}
