
#include <stdio.h>
#include "allocation.h"
#include "algorithms.h"

// Distribute physical memory frames among processes
void fixedAllocation(int totalFrames, int processCount) {
    if (processCount <= 0 || totalFrames < processCount) {
        printf("Invalid frame allocation configuration.\n");
        return;
    }

    int baseFrames = totalFrames / processCount;
    int extraFrames = totalFrames % processCount;

    printf("\n===== FIXED FRAME ALLOCATION =====\n");

    for (int i = 0; i < processCount; i++) {
        int allocated = baseFrames;

        if (i < extraFrames) {
            allocated++;
        }

        printf("Process %d: %d frames\n", i + 1, allocated);
    }
}

// Simulate multiple processes using local FIFO page replacement
void multiProcessSimulation(void) {
    int processCount;
    int totalFrames;

    printf("\n===== MULTI-PROCESS SIMULATION =====\n");

    printf("Enter number of processes (2-5): ");
    if (scanf("%d", &processCount) != 1 ||
        processCount < 2 || processCount > 5) {
        printf("Invalid process count.\n");
        return;
    }

    printf("Enter total frames (%d-20): ", processCount);
    if (scanf("%d", &totalFrames) != 1 ||
        totalFrames < processCount || totalFrames > 20) {
        printf("Invalid frame count.\n");
        return;
    }

    int base = totalFrames / processCount;
    int extra = totalFrames % processCount;
    int totalFaults = 0;

    printf("\n===== FRAME DISTRIBUTION =====\n");
    fixedAllocation(totalFrames, processCount);

    for (int p = 0; p < processCount; p++) {
        int allocated = base + (p < extra ? 1 : 0);
        int pages[100];
        int count;

        printf("\nProcess %d allocated %d frames\n",
               p + 1, allocated);

        printf("Number of page references (1-100): ");
        if (scanf("%d", &count) != 1 ||
            count < 1 || count > 100) {
            printf("Invalid reference count.\n");
            return;
        }

        printf("Enter page references:\n");

        for (int i = 0; i < count; i++) {
            if (scanf("%d", &pages[i]) != 1 ||
                pages[i] < 0) {
                printf("Invalid page number.\n");
                return;
            }
        }

        printf("\nProcess %d FIFO results:\n", p + 1);

        int faults = fifo(pages, count, allocated);
        totalFaults += faults;
    }

    printf("\n===== SYSTEM SUMMARY =====\n");
    printf("Processes: %d\n", processCount);
    printf("Total physical frames: %d\n", totalFrames);
    printf("Total page faults: %d\n", totalFaults);
}
