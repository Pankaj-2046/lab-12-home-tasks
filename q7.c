#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Medicine {
    char name[50];
    int quantity;
    float price;
};

int main() {
    int n, more, i, choice;
    struct Medicine *arr;

    printf("Enter number of medicines: ");
    scanf("%d", &n);

    arr = (struct Medicine *)malloc(n * sizeof(struct Medicine));
    if (arr == NULL) return 0;

    for (i = 0; i < n; i++) {
        printf("\nMedicine name: ");
        scanf("%s", arr[i].name);

        printf("Quantity available: ");
        scanf("%d", &arr[i].quantity);

        printf("Unit price: ");
        scanf("%f", &arr[i].price);
    }

    while (1) {
        printf("\n1. Add Medicines\n2. Remove Medicines\n3. Exit\nChoose: ");
        scanf("%d", &choice);

        if (choice == 1) {
            printf("How many medicines to add? ");
            scanf("%d", &more);
            arr = (struct Medicine *)realloc(arr, (n + more) * sizeof(struct Medicine));
            if (arr == NULL) return 0;

            for (i = n; i < n + more; i++) {
                printf("\nMedicine name: ");
                scanf("%s", arr[i].name);

                printf("Quantity available: ");
                scanf("%d", &arr[i].quantity);

                printf("Unit price: ");
                scanf("%f", &arr[i].price);
            }

            n += more;
        } else if (choice == 2) {
            int rem;
            printf("How many medicines to remove? ");
            scanf("%d", &rem);
            if (rem >= n) {
                printf("Cannot remove more than existing medicines.\n");
                continue;
            }
            n -= rem;
            arr = (struct Medicine *)realloc(arr, n * sizeof(struct Medicine));
        } else if (choice == 3) {
            break;
        } else {
            printf("Invalid choice.\n");
        }
    }

    float totalValue = 0;
    FILE *fp = fopen("medicine_inventory.txt", "w");
    if (fp == NULL) return 0;

    fprintf(fp, "Medicine Inventory Report\n\n");
    for (i = 0; i < n; i++) {
        fprintf(fp, "Name: %s\nQuantity: %d\nUnit Price: %.2f\n",
                arr[i].name, arr[i].quantity, arr[i].price);
        totalValue += arr[i].quantity * arr[i].price;
        if (arr[i].quantity < 5)
            fprintf(fp, "ALERT: Low stock!\n");
        fprintf(fp, "\n");
    }
    fprintf(fp, "Total Inventory Value: %.2f\n", totalValue);

    fclose(fp);
    free(arr);

    printf("\nInventory saved to medicine_inventory.txt\n");
    return 0;
}
