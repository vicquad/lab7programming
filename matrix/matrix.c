/*
 * Multithreaded Matrix Operations
 * This program performs matrix addition, subtraction, and multiplication
 * using exactly 10 threads to divide the work efficiently.
 */

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define MAX 20          // Matrix size (20x20)
#define NUM_THREADS 10  // Number of threads for parallel computation

// Global matrices for input and results
int matA[MAX][MAX];
int matB[MAX][MAX];
int matSumResult[MAX][MAX];
int matDiffResult[MAX][MAX];
int matProductResult[MAX][MAX];

// Structure to pass row range information to each thread
typedef struct {
    int startRow;  // First row this thread will process
    int endRow;    // Last row (exclusive) this thread will process
} ThreadData;

/*
 * fillMatrix: Populates a matrix with random values between 1 and 10
 * Parameters: matrix - the 2D array to fill
 */
void fillMatrix(int matrix[MAX][MAX]) {
    for(int i = 0; i < MAX; i++) {
        for(int j = 0; j < MAX; j++) {
            matrix[i][j] = rand() % 10 + 1;
        }
    }
}

/*
 * printMatrix: Displays a matrix in formatted output
 * Parameters: matrix - the 2D array to print
 */
void printMatrix(int matrix[MAX][MAX]) {
    for(int i = 0; i < MAX; i++) {
        for(int j = 0; j < MAX; j++) {
            printf("%5d", matrix[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

/*
 * computeAll: Thread function that performs all three matrix operations
 * Each thread computes sum, difference, and product for its assigned rows
 * Parameters: args - pointer to ThreadData structure containing row range
 * Returns: NULL (required by pthread)
 */
void* computeAll(void* args) {
    ThreadData* data = (ThreadData*)args;
    
    // Process all rows assigned to this thread
    for(int i = data->startRow; i < data->endRow; i++) {
        for(int j = 0; j < MAX; j++) {
            // Compute element-wise sum: C[i][j] = A[i][j] + B[i][j]
            matSumResult[i][j] = matA[i][j] + matB[i][j];
            
            // Compute element-wise difference: C[i][j] = A[i][j] - B[i][j]
            matDiffResult[i][j] = matA[i][j] - matB[i][j];
            
            // Compute matrix multiplication: C[i][j] = sum of A[i][k] * B[k][j]
            matProductResult[i][j] = 0;
            for(int k = 0; k < MAX; k++) {
                matProductResult[i][j] += matA[i][k] * matB[k][j];
            }
        }
    }
    
    // Free allocated memory for thread data
    free(data);
    pthread_exit(0);
}

int main() {
    // Seed random number generator for matrix initialization
    srand(time(0));
    
    // Initialize matrices A and B with random values
    fillMatrix(matA);
    fillMatrix(matB);
    
    // Display the initial matrices
    printf("Matrix A:\n");
    printMatrix(matA);
    printf("Matrix B:\n");
    printMatrix(matB);

    pthread_t threads[NUM_THREADS];
    int rowsPerThread = MAX / NUM_THREADS;  // Base rows per thread
    int remainderRows = MAX % NUM_THREADS;   // Handle uneven distribution
    
    // Create 10 threads, each handling a distinct subset of rows
    int currentRow = 0;
    for(int i = 0; i < NUM_THREADS; i++) {
        // Allocate memory for thread-specific data
        ThreadData* data = (ThreadData*)malloc(sizeof(ThreadData));
        if (data == NULL) {
            fprintf(stderr, "Error: Memory allocation failed for thread %d\n", i);
            exit(1);
        }
        
        // Assign row range to this thread
        // Distribute remainder rows to first few threads if MAX not divisible by NUM_THREADS
        data->startRow = currentRow;
        data->endRow = currentRow + rowsPerThread + (i < remainderRows ? 1 : 0);
        currentRow = data->endRow;
        
        // Create thread and pass the row range data
        if (pthread_create(&threads[i], NULL, computeAll, data) != 0) {
            fprintf(stderr, "Error: Failed to create thread %d\n", i);
            free(data);
            exit(1);
        }
    }

    // Wait for all threads to complete their computations
    for(int i = 0; i < NUM_THREADS; i++) {
        if (pthread_join(threads[i], NULL) != 0) {
            fprintf(stderr, "Error: Failed to join thread %d\n", i);
            exit(1);
        }
    }

    // Display all results after all threads have finished
    printf("Results:\n");
    printf("Sum:\n");
    printMatrix(matSumResult);
    printf("Difference:\n");
    printMatrix(matDiffResult);
    printf("Product:\n");
    printMatrix(matProductResult);

    return 0;
}