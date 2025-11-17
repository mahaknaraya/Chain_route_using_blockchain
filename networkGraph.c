#include <stdio.h>
#include <stdlib.h>
#include "network.h"

void loadGraphFromFile(Graph* g) {
    // ===== Large Network Topology (20 Nodes) =====

    // Backbone links (high bandwidth, low cost)
    addEdge(g, 0, 1, 2.0);
    addEdge(g, 1, 2, 2.0);
    addEdge(g, 2, 3, 2.5);
    addEdge(g, 3, 4, 3.0);
    addEdge(g, 4, 5, 2.8);
    addEdge(g, 5, 6, 2.4);
    addEdge(g, 6, 7, 2.2);
    addEdge(g, 7, 8, 2.0);
    addEdge(g, 8, 9, 2.0);

    // Cross-connections (medium cost)
    addEdge(g, 0, 5, 5.5);
    addEdge(g, 2, 7, 6.0);
    addEdge(g, 4, 9, 6.5);
    addEdge(g, 1, 6, 5.0);
    addEdge(g, 3, 8, 5.5);

    // City clusters (higher cost, long distance)
    addEdge(g, 10, 11, 4.5);
    addEdge(g, 11, 12, 4.8);
    addEdge(g, 12, 13, 5.0);
    addEdge(g, 13, 14, 4.7);

    addEdge(g, 14, 15, 6.2);
    addEdge(g, 15, 16, 6.5);
    addEdge(g, 16, 17, 6.8);
    addEdge(g, 17, 18, 7.0);
    addEdge(g, 18, 19, 7.3);

    // Interconnecting city clusters to backbone
    addEdge(g, 5, 10, 8.5);
    addEdge(g, 7, 12, 9.2);
    addEdge(g, 9, 14, 10.0);
    addEdge(g, 8, 15, 10.5);
    addEdge(g, 6, 13, 9.8);

    // Dense mesh inside second half (simulate metro area)
    addEdge(g, 10, 12, 5.2);
    addEdge(g, 11, 13, 5.5);
    addEdge(g, 12, 14, 5.1);
    addEdge(g, 13, 15, 5.3);
    addEdge(g, 14, 16, 5.6);
    addEdge(g, 15, 17, 5.7);
    addEdge(g, 16, 18, 6.0);
    addEdge(g, 17, 19, 6.2);

    // Random cross-links for complexity
    addEdge(g, 0, 10, 12.0);
    addEdge(g, 3, 13, 11.0);
    addEdge(g, 6, 17, 13.0);
    addEdge(g, 8, 19, 12.5);
    addEdge(g, 2, 11, 9.9);
    addEdge(g, 4, 16, 10.8);
    addEdge(g, 5, 18, 14.0);

    // Redundant paths for load balancing tests
    addEdge(g, 1, 3, 4.0);
    addEdge(g, 2, 4, 4.5);
    addEdge(g, 3, 5, 4.8);
    addEdge(g, 4, 6, 5.0);
    addEdge(g, 5, 7, 5.3);
    addEdge(g, 6, 8, 5.6);
    addEdge(g, 7, 9, 5.8);

    // High-latency inter-continental links (optional)
    addEdge(g, 0, 19, 20.0);
    addEdge(g, 9, 18, 17.5);

    printf("Topology loaded successfully!\n");
}
