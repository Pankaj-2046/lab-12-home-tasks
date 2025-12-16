#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Log {
    char bookTitle[100];
    char memberID[30];
    char checkoutTime[20];
    int returnDays;
    int dueDate;
};

int main() {
    int n, more, i;
    struct Log *arr;

    printf("Enter number of checkout records: ");
    scanf("%d", &n);

    arr = (struct Log *)malloc(n * sizeof(struct Log));
    if (arr == NULL) return 0;

    for (i = 0; i < n; i++) {
        printf("\nBook title: ");
        scanf("%s", arr[i].bookTitle);

        printf("Member ID: ");
        scanf("%s", arr[i].memberID);

        printf("Checkout time (day number): ");
        scanf("%s", arr[i].checkoutTime);

        printf("Return due days: ");
        scanf("%d", &arr[i].returnDays);

        arr[i].dueDate = atoi(arr[i].checkoutTime) + arr[i].returnDays;
    }

    printf("\nAdd more records? Number (0 if none): ");
    scanf("%d", &more);

    if (more > 0) {
        arr = (struct Log *)realloc(arr, (n + more) * sizeof(struct Log));
        if (arr == NULL) return 0;

        for (i = n; i < n + more; i++) {
            printf("\nBook title: ");
            scanf("%s", arr[i].bookTitle);

            printf("Member ID: ");
            scanf("%s", arr[i].memberID);

            printf("Checkout time (day number): ");
            scanf("%s", arr[i].checkoutTime);

            printf("Return due days: ");
            scanf("%d", &arr[i].returnDays);

            arr[i].dueDate = atoi(arr[i].checkoutTime) + arr[i].returnDays;
        }

        n += more;
    }

    FILE *fp = fopen("checkout_log.csv", "a");
    if (fp == NULL) return 0;

    for (i = 0; i < n; i++) {
        fprintf(fp, "%s,%s,%s,%d,%d\n",
                arr[i].bookTitle,
                arr[i].memberID,
                arr[i].checkoutTime,
                arr[i].returnDays,
                arr[i].dueDate);
    }

    fclose(fp);
    free(arr);

    printf("\nData appended to checkout_log.csv\n");
    return 0;
}
