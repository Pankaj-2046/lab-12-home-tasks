#include <stdio.h>
#include <stdlib.h>

int main() {
    int *steps;
    int hours, newHours;
    int i, threshold;

    printf("Enter number of hours you have stored the step count data for: ");
    scanf("%d", &hours);

    steps = (int *)malloc(hours * sizeof(int));
    if (steps == NULL) {
        printf("Memory allocation failed!\n");
        return 0;
    }

    for (i = 0; i < hours; i++) {
        printf("Hour %d steps: ", i + 1);
        scanf("%d", (steps + i));
    }

    printf("\nDo you want to add more hours? Enter number (0 if none): ");
    scanf("%d", &newHours);

    if (newHours > 0) {
        steps = (int *)realloc(steps, (hours + newHours) * sizeof(int));
        if (steps == NULL) {
            printf("Reallocation failed!\n");
            return 0;
        }

        for (i = hours; i < hours + newHours; i++) {
            printf("steps at Hour %d : ", i + 1);
            scanf("%d", (steps + i));
        }

        hours += newHours;
    }

    int maxSteps = *(steps);
    int totalSteps = 0;
    
    for (i = 0; i < hours; i++) {
        int current = *(steps + i);
        totalSteps += current;
        if (current > maxSteps)
            maxSteps = current;
    }

    printf("\nEnter a threshold to check: ");
    scanf("%d", &threshold);

    int countAbove = 0;
    for (i = 0; i < hours; i++) {
        if (*(steps + i) > threshold)
            countAbove++;
    }

    printf("\n========== Fitness Tracker Summary ==========\n");
    printf("Total hours recorded : %d\n", hours);
    printf("Total steps          : %d\n", totalSteps);
    printf("Maximum steps in an hour : %d\n", maxSteps);
    printf("Hours above threshold (%d) : %d\n", threshold, countAbove);

    FILE *fp = fopen("fitness_tracker.txt", "w");
    if (fp == NULL) {
        printf("Error opening file!\n");
        return 0;
    }

    fprintf(fp, "Fitness Tracker Data\n");
    fprintf(fp, "Total hours: %d\n", hours);
    fprintf(fp, "Hourly steps:\n");

    for (i = 0; i < hours; i++) {
        fprintf(fp, "Hour %d: %d steps\n", i + 1, *(steps + i));
    }

    fprintf(fp, "\nTotal steps: %d\n", totalSteps);
    fprintf(fp, "Max steps: %d\n", maxSteps);
    fprintf(fp, "Hours above threshold (%d): %d\n", threshold, countAbove);

    fclose(fp);

    free(steps);

    return 0;
}
