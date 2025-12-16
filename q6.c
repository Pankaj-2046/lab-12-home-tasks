#include <stdio.h>
#include <stdlib.h>

int totalRecursive(int arr[], int n) {
    if (n == 0) return 0;
    return arr[n-1] + totalRecursive(arr, n-1);
}

int main() {
    int gates, i;

    printf("Enter number of gates: ");
    scanf("%d", &gates);

    int *attendance = (int*) malloc(gates * sizeof(int));

    if (attendance == NULL) {
        printf("Memory allocation failed!\n");
        return 0;
    }

    printf("Enter attendance for each gate:\n");
    for (i = 0; i < gates; i++) {
        printf("Gate %d: ", i + 1);
        scanf("%d", &attendance[i]);
    }

    int extra;
    printf("How many more gates to add? ");
    scanf("%d", &extra);

    attendance = (int*) realloc(attendance, (gates + extra) * sizeof(int));

    if (attendance == NULL) {
        printf("Reallocation failed!\n");
        return 0;
    }

    printf("Enter attendance for the new gates:\n");
    for (i = gates; i < gates + extra; i++) {
        printf("Gate %d: ", i + 1);
        scanf("%d", &attendance[i]);
    }

    int totalGates = gates + extra;

    int total = totalRecursive(attendance, totalGates);

    int maxGate = 0;
    for (i = 1; i < totalGates; i++) {
        if (attendance[i] > attendance[maxGate])
            maxGate = i;
    }

    FILE *fp = fopen("attendance.txt", "w");
    if (fp == NULL) {
        printf("Could not open file!\n");
        return 0;
    }

    fprintf(fp, "Gate Attendance Report\n\n");
    for (i = 0; i < totalGates; i++) {
        fprintf(fp, "Gate %d: %d\n", i + 1, attendance[i]);
    }

    fprintf(fp, "\nTotal Attendance: %d\n", total);
    fprintf(fp, "Gate with Highest Attendance: Gate %d (%d attendees)\n",
            maxGate + 1, attendance[maxGate]);

    fclose(fp);

    printf("\nSaved to attendance.txt \n");

    free(attendance);
    return 0;
}
