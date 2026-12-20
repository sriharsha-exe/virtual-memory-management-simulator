
#include <stdio.h>

#include "supporting_files/algorithms.h"
#include "supporting_files/allocation.h"
#include "supporting_files/dynamic.h"
#include "supporting_files/export.h"

#define MAX_PAGES 100
#define MAX_FRAMES 20

// Read page-reference inputs for single-process simulations
int readSimulationInput(int pages[], int *pageCount,
                        int *frameCount) {

    printf("\nEnter number of pages (1-100): ");

    if (scanf("%d", pageCount) != 1 ||
        *pageCount < 1 || *pageCount > MAX_PAGES) {
        printf("Invalid number of pages.\n");
        return 0;
    }

    printf("Enter page reference string:\n");

    for (int i = 0; i < *pageCount; i++) {
        if (scanf("%d", &pages[i]) != 1 ||
            pages[i] < 0) {
            printf("Invalid page reference.\n");
            return 0;
        }
    }

    printf("Enter number of frames (1-20): ");

    if (scanf("%d", frameCount) != 1 ||
        *frameCount < 1 || *frameCount > MAX_FRAMES) {
        printf("Invalid number of frames.\n");
        return 0;
    }

    return 1;
}

// Run all algorithms and compare their results
void compareAlgorithms(int pages[], int pageCount,
                       int frameCount) {

    int fifoFaults = fifo(pages, pageCount, frameCount);
    int lruFaults = lru(pages, pageCount, frameCount);
    int optimalFaults = optimal(pages, pageCount, frameCount);

    printf("\n========== PERFORMANCE COMPARISON ==========\n");
    printf("Algorithm\tFaults\tHits\tHit Ratio\n");
    printf("------------------------------------------------\n");

    printf("FIFO\t\t%d\t%d\t%.2f%%\n",
           fifoFaults,
           pageCount - fifoFaults,
           (pageCount - fifoFaults) * 100.0 / pageCount);

    printf("LRU\t\t%d\t%d\t%.2f%%\n",
           lruFaults,
           pageCount - lruFaults,
           (pageCount - lruFaults) * 100.0 / pageCount);

    printf("Optimal\t\t%d\t%d\t%.2f%%\n",
           optimalFaults,
           pageCount - optimalFaults,
           (pageCount - optimalFaults) * 100.0 / pageCount);
    exportComparison(
           fifoFaults,
           lruFaults,
           optimalFaults,
           pageCount,
           frameCount
    );
}

int main(void) {
    int choice;
    int pages[MAX_PAGES];
    int pageCount;
    int frameCount;

    while (1) {
        printf("\n============================================\n");
        printf("   VIRTUAL MEMORY MANAGEMENT SIMULATOR\n");
        printf("============================================\n");
        printf("1. FIFO Page Replacement\n");
        printf("2. LRU Page Replacement\n");
        printf("3. Optimal Page Replacement\n");
        printf("4. Compare All Algorithms\n");
        printf("5. Multi-Process Simulation\n");
        printf("6. Dynamic Frame Allocation\n");
        printf("0. Exit\n");
        printf("============================================\n");

        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Exiting.\n");
            return 1;
        }

        if (choice == 0) {
            printf("\nThank you for using the simulator!\n");
            break;
        }

        if (choice >= 1 && choice <= 4) {
            if (!readSimulationInput(
                    pages, &pageCount, &frameCount)) {
                continue;
            }
        }

        switch (choice) {
            case 1:
                fifo(pages, pageCount, frameCount);
                break;

            case 2:
                lru(pages, pageCount, frameCount);
                break;

            case 3:
                optimal(pages, pageCount, frameCount);
                break;

            case 4:
                compareAlgorithms(
                    pages, pageCount, frameCount);
                break;

            case 5:
                multiProcessSimulation();
                break;

            case 6:
                dynamicAllocation();
                break;

            default:
                printf("Invalid menu choice.\n");
        }
    }

    return 0;
}
