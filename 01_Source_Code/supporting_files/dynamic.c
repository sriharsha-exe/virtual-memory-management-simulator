
#include <stdio.h>
#include "dynamic.h"

#define MAX_PAGES 100
#define MAX_FRAMES 20
#define WINDOW_SIZE 4

// Find a page in a process's resident frames
int findDynamicPage(int frames[], int used, int page) {
    for (int i = 0; i < used; i++) {
        if (frames[i] == page) {
            return i;
        }
    }
    return -1;
}

// Remove the oldest resident page (FIFO)
void removeOldestPage(int frames[], int *used) {
    if (*used == 0) {
        return;
    }

    for (int i = 0; i < *used - 1; i++) {
        frames[i] = frames[i + 1];
    }

    (*used)--;
}

// Display the frames belonging to a process
void showDynamicFrames(int frames[], int used, int capacity) {
    printf("[");

    for (int i = 0; i < capacity; i++) {
        if (i < used) {
            printf("%d", frames[i]);
        } else {
            printf("-");
        }

        if (i < capacity - 1) {
            printf(" ");
        }
    }

    printf("]");
}

void dynamicAllocation(void) {
    int totalFrames;
    int count;

    int pages[2][MAX_PAGES];
    int frames[2][MAX_FRAMES];

    int capacity[2];
    int used[2] = {0, 0};

    int faults[2] = {0, 0};
    int hits[2] = {0, 0};
    int windowFaults[2] = {0, 0};

    printf("\n===== DYNAMIC FRAME ALLOCATION =====\n");
    printf("Policy: Window-based Page Fault Frequency\n");
    printf("Replacement: Local FIFO\n");

    printf("\nEnter total physical frames (2-20): ");
    if (scanf("%d", &totalFrames) != 1 ||
        totalFrames < 2 || totalFrames > MAX_FRAMES) {
        printf("Invalid frame count.\n");
        return;
    }

    printf("Enter references per process (1-100): ");
    if (scanf("%d", &count) != 1 ||
        count < 1 || count > MAX_PAGES) {
        printf("Invalid reference count.\n");
        return;
    }

    // Start with an approximately equal allocation
    capacity[0] = (totalFrames + 1) / 2;
    capacity[1] = totalFrames / 2;

    for (int p = 0; p < 2; p++) {
        printf("\nEnter %d references for Process %d:\n",
               count, p + 1);

        for (int i = 0; i < count; i++) {
            if (scanf("%d", &pages[p][i]) != 1 ||
                pages[p][i] < 0) {
                printf("Invalid page reference.\n");
                return;
            }
        }
    }

    printf("\nInitial Allocation: P1=%d, P2=%d\n",
           capacity[0], capacity[1]);

    // Each round processes one request from each process
    for (int i = 0; i < count; i++) {
        printf("\n--- Round %d ---\n", i + 1);

        for (int p = 0; p < 2; p++) {
            int page = pages[p][i];

            int location = findDynamicPage(
                frames[p], used[p], page
            );

            if (location != -1) {
                hits[p]++;
                printf("P%d Page %d: HIT   ",
                       p + 1, page);
            } else {
                faults[p]++;
                windowFaults[p]++;

                // If full, evict the oldest page
                if (used[p] == capacity[p]) {
                    removeOldestPage(
                        frames[p], &used[p]
                    );
                }

                // Insert the requested page
                frames[p][used[p]] = page;
                used[p]++;

                printf("P%d Page %d: FAULT ",
                       p + 1, page);
            }

            showDynamicFrames(
                frames[p], used[p], capacity[p]
            );

            printf("\n");
        }

        // Reevaluate allocation every four rounds
        if ((i + 1) % WINDOW_SIZE == 0) {
            printf("\nPFF Monitoring Window:\n");
            printf("P1 faults: %d | P2 faults: %d\n",
                   windowFaults[0], windowFaults[1]);

            int receiver = -1;
            int donor = -1;

            if (windowFaults[0] >=
                windowFaults[1] + 2) {
                receiver = 0;
                donor = 1;
            } else if (windowFaults[1] >=
                       windowFaults[0] + 2) {
                receiver = 1;
                donor = 0;
            }

            if (donor != -1 && capacity[donor] > 1) {
                capacity[donor]--;
                capacity[receiver]++;

                // Evict oldest pages if capacity shrinks
                while (used[donor] > capacity[donor]) {
                    removeOldestPage(
                        frames[donor], &used[donor]
                    );
                }

                printf("Reallocation: P%d -> P%d\n",
                       donor + 1, receiver + 1);
            } else {
                printf("No frame transfer performed.\n");
            }

            printf("Current allocation: P1=%d, P2=%d\n",
                   capacity[0], capacity[1]);

            windowFaults[0] = 0;
            windowFaults[1] = 0;
        }
    }

    printf("\n===== DYNAMIC ALLOCATION SUMMARY =====\n");

    for (int p = 0; p < 2; p++) {
        printf("\nProcess %d\n", p + 1);
        printf("Final allocated frames: %d\n",
               capacity[p]);
        printf("Page faults: %d\n", faults[p]);
        printf("Page hits: %d\n", hits[p]);
        printf("Fault ratio: %.2f%%\n",
               faults[p] * 100.0 / count);
    }

    printf("\nTotal page faults: %d\n",
           faults[0] + faults[1]);

    printf("Total allocated frames: %d\n",
           capacity[0] + capacity[1]);
}
