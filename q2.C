#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int isAlnum(char c) {
    if (c >= '0' && c <= '9') return 1;
    if (c >= 'A' && c <= 'Z') return 1;
    if (c >= 'a' && c <= 'z') return 1;
    return 0;
}

int validate(char *s, int i) {
    if (i < 0) return 1;
    if (!isAlnum(s[i])) return 0;
    return validate(s, i - 1);
}

struct Student {
    char name[50];
    char roll[20];
    int seatNo;
};

int main() {
    int n, more, i;
    struct Student *arr;

    printf("Enter number of students: ");
    scanf("%d", &n);

    arr = (struct Student *)malloc(n * sizeof(struct Student));
    if (arr == NULL) return 0;

    for (i = 0; i < n; i++) {
        printf("\nEnter student %d name: ", i + 1);
        scanf("%s", arr[i].name);

        printf("Enter roll number: ");
        scanf("%s", arr[i].roll);

        while (!validate(arr[i].roll, strlen(arr[i].roll) - 1)) {
            printf("Invalid roll! Enter again: ");
            scanf("%s", arr[i].roll);
        }

        printf("Enter seat number: ");
        scanf("%d", &arr[i].seatNo);
    }

    printf("\nAdd more students? Enter number (0 if none): ");
    scanf("%d", &more);

    if (more > 0) {
        arr = (struct Student *)realloc(arr, (n + more) * sizeof(struct Student));
        if (arr == NULL) return 0;

        for (i = n; i < n + more; i++) {
            printf("\nEnter student %d name: ", i + 1);
            scanf("%s", arr[i].name);

            printf("Enter roll number: ");
            scanf("%s", arr[i].roll);

            while (!validate(arr[i].roll, strlen(arr[i].roll) - 1)) {
                printf("Invalid roll! Enter again: ");
                scanf("%s", arr[i].roll);
            }

            printf("Enter seat number: ");
            scanf("%d", &arr[i].seatNo);
        }

        n += more;
    }

    FILE *fp = fopen("seating.txt", "w");
    if (fp == NULL) return 0;

    for (i = 0; i < n; i++) {
        fprintf(fp, "Name: %s\n", arr[i].name);
        fprintf(fp, "Roll: %s\n", arr[i].roll);
        fprintf(fp, "Seat: %d\n\n", arr[i].seatNo);
    }

    fclose(fp);
    free(arr);

    printf("\nSeating plan saved to seating.txt\n");
    return 0;
}
