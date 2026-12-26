#include <stdio.h>

#define MAX 10

int main(void) {
    int rows_a, columns_a, rows_b, columns_b;
    int a[MAX][MAX], b[MAX][MAX], c[MAX][MAX] = {{0}};

    printf("Enter rows and columns of matrix A: ");
    scanf("%d %d", &rows_a, &columns_a);
    printf("Enter rows and columns of matrix B: ");
    scanf("%d %d", &rows_b, &columns_b);

    if (rows_a < 1 || columns_a < 1 || rows_b < 1 || columns_b < 1 ||
        rows_a > MAX || columns_a > MAX || rows_b > MAX || columns_b > MAX) {
        printf("Dimensions must be between 1 and %d.\n", MAX);
        return 0;
    }

    if (columns_a != rows_b) {
        printf("Matrix multiplication is not possible: columns of A != rows of B.\n");
        return 0;
    }

    printf("Enter matrix A:\n");
    for (int row = 0; row < rows_a; row++) {
        for (int column = 0; column < columns_a; column++) {
            scanf("%d", &a[row][column]);
        }
    }

    printf("Enter matrix B:\n");
    for (int row = 0; row < rows_b; row++) {
        for (int column = 0; column < columns_b; column++) {
            scanf("%d", &b[row][column]);
        }
    }

    for (int row = 0; row < rows_a; row++) {
        for (int column = 0; column < columns_b; column++) {
            for (int k = 0; k < columns_a; k++) {
                c[row][column] += a[row][k] * b[k][column];
            }
        }
    }

    printf("Matrix C (A x B):\n");
    for (int row = 0; row < rows_a; row++) {
        for (int column = 0; column < columns_b; column++) {
            printf("%d", c[row][column]);
            if (column < columns_b - 1) {
                printf("\t");
            }
        }
        printf("\n");
    }

    return 0;
}
