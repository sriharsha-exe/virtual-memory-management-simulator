#include <stdio.h>
#include "algorithms.h"

#define MAX_FRAMES 20

int optimal(int pages[], int pageCount, int frameCount) {

    int frames[MAX_FRAMES];
    int faults = 0;
    int hits = 0;

    for (int i = 0; i < frameCount; i++) {
        frames[i] = -1;
    }

    printf("\n======== OPTIMAL ALGORITHM ========\n");
    printf("Page\tStatus\tMemory Frames\n");
    printf("-----------------------------------\n");

    for (int i = 0; i < pageCount; i++) {

        int page = pages[i];
        int found = 0;

        for (int j = 0; j < frameCount; j++) {
            if (frames[j] == page) {
                found = 1;
                break;
            }
        }

        if (found) {

            hits++;
            printf("%d\tHIT\t", page);

        } else {

            faults++;
            int replace = -1;

            for (int j = 0; j < frameCount; j++) {
                if (frames[j] == -1) {
                    replace = j;
                    break;
                }
            }

            if (replace == -1) {

                int farthest = -1;

                for (int j = 0; j < frameCount; j++) {

                    int nextUse = pageCount;

                    for (int k = i + 1; k < pageCount; k++) {
                        if (pages[k] == frames[j]) {
                            nextUse = k;
                            break;
                        }
                    }

                    if (nextUse > farthest) {
                        farthest = nextUse;
                        replace = j;
                    }
                }
            }

            frames[replace] = page;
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