#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <pthread.h>

#define MATRIX_SIZE 3000
#define THREAD_COUNT 16

typedef struct matrixarg_t {
    int (*matrixA)[MATRIX_SIZE];
    int (*matrixB)[MATRIX_SIZE];
    int (*matrixC)[MATRIX_SIZE];
    int startRow;
    int endRow;
} matrixarg_t;

static int matrixA[MATRIX_SIZE][MATRIX_SIZE] = {0};
static int matrixB[MATRIX_SIZE][MATRIX_SIZE] = {0};
static int matrixC[MATRIX_SIZE][MATRIX_SIZE] = {0};

void initializeMatrix(int matrix[MATRIX_SIZE][MATRIX_SIZE]) {
    const int min = 0;
    const int max = 100;

    for (int r = 0; r < MATRIX_SIZE; r++) {
        for (int c = 0; c < MATRIX_SIZE; c++) {
            matrix[r][c] = (rand() % (max - min + 1)) + min;
        }
    }
}

void *multiplyMatrixRows(void *args) {
    matrixarg_t typecasted_args = *(matrixarg_t*)args;

    for (int r = typecasted_args.startRow; r <= typecasted_args.endRow; r++) {
        for (int c = 0; c < MATRIX_SIZE; c++) {
            int result = 0;

            for (int i = 0; i < MATRIX_SIZE; i++) {
                result = result + typecasted_args.matrixA[r][i] * typecasted_args.matrixB[i][c];
            }
            

            typecasted_args.matrixC[r][c] = result;
        }
    }
}

int main(void) {
    if (MATRIX_SIZE <= 0) {
        printf("Matrix size must be a positive number. Got: %dx%d Matrix.\n", MATRIX_SIZE, MATRIX_SIZE);
        return -1;
    }
    if (THREAD_COUNT < 2) {
        printf("You must run at least 2 threads. Got: %d threads.\n", THREAD_COUNT);
        return -1;
    }
    if (MATRIX_SIZE / THREAD_COUNT <= 0) {
        printf("Cannot create more threads than matrix dimension. Matrix is %dx%d, requested %d threads.\n", MATRIX_SIZE, MATRIX_SIZE, THREAD_COUNT);
        return -1;
    }

    struct timespec start, end;

    printf("Multiplying two %dx%d matricies with %d threads...\n", MATRIX_SIZE, MATRIX_SIZE, THREAD_COUNT);
    // Seed random number generator
    srand(time(NULL));

    initializeMatrix(matrixA);
    initializeMatrix(matrixB);

    clock_gettime(CLOCK_MONOTONIC, &start);

    pthread_t threads[THREAD_COUNT];
    matrixarg_t arguments[THREAD_COUNT];


    int rowsPerThread = MATRIX_SIZE/THREAD_COUNT;

    for (int i = 0; i < THREAD_COUNT; i++) {
        int startRow = i * rowsPerThread;
        int endRow = startRow + rowsPerThread - 1;
        
        if (i == THREAD_COUNT - 1) {
            endRow = MATRIX_SIZE - 1;
        }

        arguments[i].matrixA = matrixA,
        arguments[i].matrixB = matrixB,
        arguments[i].matrixC = matrixC,
        arguments[i].startRow = startRow,
        arguments[i].endRow = endRow,

        pthread_create(&threads[i], NULL, multiplyMatrixRows, &arguments[i]);
    }

    // Wait for all threads to finish
    for (int i = 0; i < THREAD_COUNT; i++) {
        pthread_join(threads[i], NULL);
    }

    clock_gettime(CLOCK_MONOTONIC, &end);
    long long elapsed_ns;

    elapsed_ns = (end.tv_sec - start.tv_sec) * 1000000000LL + (end.tv_nsec - start.tv_nsec);


    printf("Here is how much time I tortured my CPU: %.3fs\n", elapsed_ns / 1000000000.0);

    return 0;
}