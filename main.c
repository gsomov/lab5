#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "load_lib.h"

#define ROWS 8
#define COLS 8
#define SIZE 64

int main() {
    int choice;
    int matrix[ROWS][COLS];
    int array[SIZE];
    srand(time(NULL));

    printf("Choose library:\n1 - Matrix\n2 - Array\n3 - Quit\n");

    while (1) {
        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            // Заполняем матрицу случайными числами
            for (int i = 0; i < ROWS; i++) {
                for (int j = 0; j < COLS; j++) {
                    matrix[i][j] = rand() % 101 - 50;
                }
            }

            printf("Original matrix:\n");
            for (int i = 0; i < ROWS; i++) {
                for (int j = 0; j < COLS; j++) {
                    printf("%3d ", matrix[i][j]);
                }
                printf("\n");
            }

#ifdef _WIN32
            LoadRunMatrix("libmatrix.dll", matrix);
#else
            LoadRunMatrix("./libmatrix.so", matrix);
#endif

            printf("Modified matrix:\n");
            for (int i = 0; i < ROWS; i++) {
                for (int j = 0; j < COLS; j++) {
                    printf("%3d ", matrix[i][j]);
                }
                printf("\n");
            }

        } else if (choice == 2) {
            // Заполняем массив случайными числами
            for (int i = 0; i < SIZE; i++) {
                array[i] = rand() % 101 - 50;
            }

            printf("Original array:\n");
            for (int i = 0; i < SIZE; i++) {
                if (i % 8 == 0 && i != 0) printf("\n");
                printf("%3d ", array[i]);
            }
            printf("\n");

#ifdef _WIN32
            LoadRunArray("libarray.dll", array, SIZE);
#else
            LoadRunArray("./libarray.so", array, SIZE);
#endif

            printf("Modified array:\n");
            for (int i = 0; i < SIZE; i++) {
                if (i % 8 == 0 && i != 0) printf("\n");
                printf("%3d ", array[i]);
            }
            printf("\n");

        } else if (choice == 3) {
            break;
        } else {
            printf("Invalid choice!\n");
        }
    }

    return 0;
}