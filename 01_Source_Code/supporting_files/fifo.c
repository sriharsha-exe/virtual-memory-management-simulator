#include <stdio.h>
#include "algorithms.h"

#define MAX_FRAMES 20

int fifo(int pages[], int pageCount, int frameCount) {

    int frames[MAX_FRAMES];
    int next = 0;
    int faults = 0;
    int hits = 0;

    for (int i = 0; i < frameCount; i++) {
        frames[i] = -1;
    }

    printf("\n========== FIFO ALGORITHM ==========\n");
    printf("Page\tStatus\tMemory Frames\n");
    printf("------------------------------------\n");

    for (int i = 0; i < pageCount; i++) {

        int page = pages[i];
        int found = 0;

        for (int j = 0; j < frameCount; j++) {
            if (frames[j] == page) {
                found = 1;
                break;
            }
        }

        if (found == 0) {
            frames[next] = page;
            next = (next + 1) % frameCount;
            faults++;
            printf("%d\tFAULT\t", page);
        } else {
            hits++;
            printf("%d\tHIT\t", page);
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