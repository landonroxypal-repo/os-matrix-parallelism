#include <stdio.h>
#include <time.h>
#include <stdlib.h>

#define MATRIX_SIZE 3000

static int matrixA[MATRIX_SIZE][MATRIX_SIZE] = {0};
static int matrixB[MATRIX_SIZE][MATRIX_SIZE] = {0};
static int matrixC[MATRIX_SIZE][MATRIX_SIZE] = {0};

void initializeMatrix(int matrix[MATRIX_SIZE][MATRIX_SIZE]) {
    int min = 0;
    int max = 100;

    for (int r = 0; r < MATRIX_SIZE; r++) {
        for (int c = 0; c < MATRIX_SIZE; c++) {
            matrix[r][c] = (rand() % (max - min + 1)) + min;
        }
    }
}

void printMatrix(int matrix[MATRIX_SIZE][MATRIX_SIZE]) {
    for (int r = 0; r < MATRIX_SIZE; r++) {
        for (int c = 0; c < MATRIX_SIZE; c++) {
            printf("%4d ", matrix[r][c]);
        }

        printf("\n");
    }

    printf("\n");
}

void multiplyMatrix(int matrixA[MATRIX_SIZE][MATRIX_SIZE], int matrixB[MATRIX_SIZE][MATRIX_SIZE], int matrixC[MATRIX_SIZE][MATRIX_SIZE]) {
    for (int r = 0; r < MATRIX_SIZE; r++) {
        for (int c = 0; c < MATRIX_SIZE; c++) {
            int result = 0;

            for (int i = 0; i < MATRIX_SIZE; i++) {
                result = result + matrixA[r][i] * matrixB[i][c];
            }
            

            matrixC[r][c] = result;
        }
    }
}

int main(void) {
    // Seed random number generator
    srand(time(NULL));

    initializeMatrix(matrixA);
    initializeMatrix(matrixB);

    struct timespec start, end;

    printf("Multiplying two %dx%d matricies...\n", MATRIX_SIZE, MATRIX_SIZE);

    clock_gettime(CLOCK_MONOTONIC, &start);

    multiplyMatrix(matrixA, matrixB, matrixC);

    clock_gettime(CLOCK_MONOTONIC, &end);
    long long elapsed_ns;

    elapsed_ns = (end.tv_sec - start.tv_sec) * 1000000000LL + (end.tv_nsec - start.tv_nsec);

    printf("Here is how much time I tortured my CPU: %.3fs\n", elapsed_ns / 1000000000.0);

    return 0;
}
