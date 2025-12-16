#include <stdio.h>
#include <stdlib.h>

int main() {
    int n, more, i, threshold;
    float *temp;

    printf("Enter number of temperature readings: ");
    scanf("%d", &n);

    temp = (float *)malloc(n * sizeof(float));
    if (temp == NULL) return 0;

    for (i = 0; i < n; i++) {
        printf("Reading %d: ", i + 1);
        scanf("%f", (temp + i));
    }

    printf("\nAdd more readings? Enter number (0 if none): ");
    scanf("%d", &more);

    if (more > 0) {
        temp = (float *)realloc(temp, (n + more) * sizeof(float));
        if (temp == NULL) return 0;

        for (i = n; i < n + more; i++) {
            printf("Reading %d: ", i + 1);
            scanf("%f", (temp + i));
        }

        n += more;
    }

    float max = *(temp);
    float min = *(temp);

    for (i = 0; i < n; i++) {
        float v = *(temp + i);
        if (v > max) max = v;
        if (v < min) min = v;
    }

    printf("\nEnter alert threshold: ");
    scanf("%d", &threshold);

    int alerts = 0;
    for (i = 0; i < n; i++) {
        if (*(temp + i) > threshold)
            alerts++;
    }

    FILE *fp = fopen("temperature_summary.txt", "w");
    if (fp == NULL) return 0;

    fprintf(fp, "Temperature Summary Report\n\n");
    fprintf(fp, "Total readings: %d\n", n);
    fprintf(fp, "Highest temperature: %.2f\n", max);
    fprintf(fp, "Lowest temperature: %.2f\n", min);
    fprintf(fp, "Readings above threshold (%d): %d\n\n", threshold, alerts);
    fprintf(fp, "All readings:\n");

    for (i = 0; i < n; i++) {
        fprintf(fp, "%.2f\n", *(temp + i));
    }

    fclose(fp);
    free(temp);

    printf("\nReport saved to temperature_summary.txt\n");
    return 0;
}
