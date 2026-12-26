#include <stdio.h>

#define MAX_ROWS 20
#define MAX_COLUMNS 20
#define MAX_TERMS 400

typedef struct {
    int row;
    int column;
    int value;
} Term;

void read_sparse_matrix(int matrix[MAX_ROWS][MAX_COLUMNS],
                        int rows,
                        int columns) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            scanf("%d", &matrix[i][j]);
        }
    }
}

int to_triplets(int matrix[MAX_ROWS][MAX_COLUMNS],
                int rows,
                int columns,
                Term terms[MAX_TERMS]) {
    int count = 0;

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            if (matrix[i][j] != 0) {
                if (count >= MAX_TERMS) {
                    return -1;
                }
                terms[count].row = i;
                terms[count].column = j;
                terms[count].value = matrix[i][j];
                count++;
            }
        }
    }

    return count;
}

int main(void) {
    int matrix_a[MAX_ROWS][MAX_COLUMNS] = {{0}};
    int matrix_b[MAX_ROWS][MAX_COLUMNS] = {{0}};
    int result[MAX_ROWS][MAX_COLUMNS] = {{0}};
    Term terms_a[MAX_TERMS], terms_b[MAX_TERMS];
    int rows_a, columns_a, rows_b, columns_b;

    printf("Enter rows and columns of A: ");
    scanf("%d %d", &rows_a, &columns_a);
    printf("Enter rows and columns of B: ");
    scanf("%d %d", &rows_b, &columns_b);

    if (rows_a < 1 || columns_a < 1 || rows_b < 1 || columns_b < 1 ||
        rows_a > MAX_ROWS || columns_a > MAX_COLUMNS ||
        rows_b > MAX_ROWS || columns_b > MAX_COLUMNS ||
        columns_a != rows_b) {
        printf("Invalid dimensions or incompatible matrices.\n");
        return 0;
    }

    printf("Enter matrix A:\n");
    read_sparse_matrix(matrix_a, rows_a, columns_a);
    printf("Enter matrix B:\n");
    read_sparse_matrix(matrix_b, rows_b, columns_b);

    int count_a = to_triplets(matrix_a, rows_a, columns_a, terms_a);
    int count_b = to_triplets(matrix_b, rows_b, columns_b, terms_b);
    if (count_a < 0 || count_b < 0) {
        printf("Too many non-zero elements.\n");
        return 0;
    }

    for (int i = 0; i < count_a; i++) {
        for (int j = 0; j < count_b; j++) {
            if (terms_a[i].column == terms_b[j].row) {
                result[terms_a[i].row][terms_b[j].column] +=
                    terms_a[i].value * terms_b[j].value;
            }
        }
    }

    printf("Result matrix:\n");
    for (int i = 0; i < rows_a; i++) {
        for (int j = 0; j < columns_b; j++) {
            printf("%d", result[i][j]);
            if (j < columns_b - 1) {
                printf("\t");
            }
        }
        printf("\n");
    }

    return 0;
}
