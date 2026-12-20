#include <stdio.h>
#include "export.h"

int exportComparison(int fifoFaults, int lruFaults,
                     int optimalFaults, int pageCount,
                     int frameCount) {

    FILE *file = fopen("comparison_results.csv", "w");

    if (file == NULL) {
        printf("Error: Could not create CSV file.\n");
        return 0;
    }

    fprintf(file, "Algorithm,Frames,References,Faults,Hits,Fault Ratio (%%),Hit Ratio (%%)\n");

    int faults[3] = {fifoFaults, lruFaults, optimalFaults};
    const char *names[3] = {"FIFO", "LRU", "Optimal"};

    for (int i = 0; i < 3; i++) {
        int hits = pageCount - faults[i];

        fprintf(file, "%s,%d,%d,%d,%d,%.2f,%.2f\n",
                names[i],
                frameCount,
                pageCount,
                faults[i],
                hits,
                faults[i] * 100.0 / pageCount,
                hits * 100.0 / pageCount);
    }

    if (fclose(file) != 0) {
        printf("Error: Could not finish writing CSV file.\n");
        return 0;
    }

    printf("\nComparison exported to comparison_results.csv\n");
    return 1;
}