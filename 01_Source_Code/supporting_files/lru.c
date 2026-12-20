#include <stdio.h>
#include "algorithms.h"

#define MAX_FRAMES 20

int lru(int pages[], int pageCount, int frameCount) {

    int frames[MAX_FRAMES];
    int lastUsed[MAX_FRAMES];

    int faults = 0;
    int hits = 0;

    for (int i = 0; i < frameCount; i++) {
        frames[i] = -1;
        lastUsed[i] = -1;
    }

    printf("\n========== LRU ALGORITHM ==========\n");
    printf("Page\tStatus\tMemory Frames\n");
    printf("-----------------------------------\n");

    for (int i = 0; i < pageCount; i++) {

        int page = pages[i];
        int found = -1;

        for (int j = 0; j < frameCount; j++) {
            if (frames[j] == page) {
                found = j;
                break;
            }
        }

        if (found != -1) {

            hits++;
            lastUsed[found] = i;
            printf("%d\tHIT\t", page);

        } else {

            faults++;
            int replace = -1;

            // First try finding an empty frame
            for (int j = 0; j < frameCount; j++) {
                if (frames[j] == -1) {
                    replace = j;
                    break;
                }
            }

            // If full, find the least recently used page
            if (replace == -1) {
                replace = 0;

                for (int j = 1; j < frameCount; j++) {
                    if (lastUsed[j] < lastUsed[replace]) {
                        replace = j;
                    }
                }
            }

            frames[replace] = page;
            lastUsed[replace] = i;

            printf("%d\tFAULT\t", page);
        }

        for (int j = 0; j < frameCount; j++) {
            if (frames[j] == -1) {
                printf("- ");
            } else {
                printf("%d ", frames[j]);
            }
        }

        printf("\n");
    }

    printf("\nTotal Page Faults: %d\n", faults);
    printf("Total Page Hits: %d\n", hits);

    printf("Page Fault Ratio: %.2f%%\n",
           (faults * 100.0) / pageCount);

    printf("Page Hit Ratio: %.2f%%\n",
           (hits * 100.0) / pageCount);
    return faults;
}