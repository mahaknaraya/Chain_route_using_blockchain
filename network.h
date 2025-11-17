// network.h
#ifndef NETWORK_H
#define NETWORK_H

#define MAX_NAME_LEN 50
#define INF 1e9  // A large number representing infinity

// Structure to represent an Edge in the network
typedef struct Edge {
    int dest;                 // Destination node index
    double base_cost;         // Static cost (like distance or latency)
    double load;              // Current network load on this edge
    struct Edge *next;        // Pointer to next edge (linked list)
} Edge;

// Structure to represent a Node (router/computer)
typedef struct Node {
    int id;
    char name[MAX_NAME_LEN];
    Edge *edges;              // Linked list of outgoing edges
} Node;

// Structure to represent the full network graph
typedef struct Graph {
    int numNodes;
    Node *nodes;              // Dynamic array of nodes
} Graph;

// ===== Function Prototypes =====

// Create a new graph with 'n' nodes
Graph* createGraph(int n);

// Add an edge between two nodes (directed for now)
void addEdge(Graph* graph, int src, int dest, double cost);

// Display the network connections
void displayGraph(const Graph* graph);

// Free all dynamically allocated memory
void freeGraph(Graph* graph);

#endif
