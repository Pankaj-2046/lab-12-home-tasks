#include <stdio.h>
#include <stdlib.h>

struct Rental {
    char customer[50];
    float duration;
    float cost;
};

int main() {
    int n, more, i;
    float rate;
    struct Rental *arr;

    printf("Enter number of rentals: ");
    scanf("%d", &n);

    printf("Enter cost rate per hour/day: ");
    scanf("%f", &rate);

    arr = (struct Rental *)malloc(n * sizeof(struct Rental));
    if (arr == NULL) return 0;

    for (i = 0; i < n; i++) {
        printf("\nCustomer name: ");
        scanf("%s", arr[i].customer);

        printf("Rental duration (hours/days): ");
        scanf("%f", &arr[i].duration);

        arr[i].cost = arr[i].duration * rate;
    }

    printf("\nAdd more rentals? Enter number (0 if none): ");
    scanf("%d", &more);

    if (more > 0) {
        arr = (struct Rental *)realloc(arr, (n + more) * sizeof(struct Rental));
        if (arr == NULL) return 0;

        for (i = n; i < n + more; i++) {
            printf("\nCustomer name: ");
            scanf("%s", arr[i].customer);

            printf("Rental duration (hours/days): ");
            scanf("%f", &arr[i].duration);

            arr[i].cost = arr[i].duration * rate;
        }

        n += more;
    }

    float total = 0;
    float max = arr[0].duration;

    for (i = 0; i < n; i++) {
        total += arr[i].duration;
        if (arr[i].duration > max)
            max = arr[i].duration;
    }

    FILE *fp = fopen("Rental_Invoices.txt", "w");
    if (fp == NULL) return 0;

    fprintf(fp, "Car Rental Invoices\n\n");

    for (i = 0; i < n; i++) {
        fprintf(fp, "Customer: %s\n", arr[i].customer);
        fprintf(fp, "Duration: %.2f\n", arr[i].duration);
        fprintf(fp, "Cost: %.2f\n\n", arr[i].cost);
    }

    fprintf(fp, "Total rental time today: %.2f\n", total);
    fprintf(fp, "Longest rental duration: %.2f\n", max);

    fclose(fp);
    free(arr);

    printf("\nInvoices saved to Rental_Invoices.txt\n");
    return 0;
}
