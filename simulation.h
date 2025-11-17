#ifndef SIMULATION_H
#define SIMULATION_H

#include <stdbool.h>
#include "blockchain.h"
#include "network.h"

// Path Finding
void findShortestPath(Graph* graph, int src, int dest, Block** blockchainTail, Block** chainHead); // Dijkstra
void bellmanFord(Graph* graph, int src, int dest, Block** blockchainTail);      // Bellman-Ford

// Helper Functions (implemented in simulation.c but not in header)
int minDistance(double dist[], bool visited[], int n);

#endif
