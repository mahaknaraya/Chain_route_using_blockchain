#include <stdio.h>
#include <stdlib.h>
#include "network.h"
#include "simulation.h"
#include "blockchain.h"
#include "networkGraph.h"


int main() {
    // Create a sample graph (you can later load from file)
    Graph* g = createGraph(20);
    loadGraphFromFile(g);

    // Setup blockchain (genesis)
    Block* chainHead;
    Block* chainTail; // keep tail pointer for fast append

    chainHead = loadBlockchain("ledger.txt", &chainTail);
    if (chainHead == NULL) {
        chainHead = createGenesisBlock();
        chainTail = chainHead;
    }


    int choice = 0;
    while (1) {
        printf("\n=== RouteChain Menu ===\n");
        printf("1) Find route (Dijkstra)\n");
        printf("2) Find route (Bellman-Ford)\n");
        printf("3) Display network\n");
        printf("4) Print blockchain ledger\n");
        printf("5) Exit\n");
        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1) { // basic input sanity
            while (getchar() != '\n'); // clear input
            continue;
        }

        if (choice == 1 || choice == 2) {
            int src, dst;
            printf("Enter source node id (0 to %d): ", g->numNodes - 1);
            scanf("%d", &src);
            printf("Enter destination node id (0 to %d): ", g->numNodes - 1);
            scanf("%d", &dst);

            if (src < 0 || src >= g->numNodes || dst < 0 || dst >= g->numNodes) {
                printf("Invalid node ids.\n");
                continue;
            }

            if (choice == 1) {
                findShortestPath(g, src, dst, &chainTail, &chainHead);
            } else {
                bellmanFord(g, src, dst, &chainTail);
            }
        } else if (choice == 3) {
            displayGraph(g);
        } else if (choice == 4) {
            printBlockchain(chainHead);
        } else if (choice == 5) {
            break;
        } else {
            printf("Invalid choice.\n");
        }
    }

    // Cleanup
    freeBlockchain(chainHead);
    freeGraph(g);
    return 0;
}
