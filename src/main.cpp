#include <cstdio>
#include <cmath>
#include <hip/hip_runtime.h>

void fill_matrix(int **matrix, size_t rows, size_t columns)
{
  for (size_t i = 0; i < rows; ++i)
  {
    for (size_t j = 0; j < columns; ++j)
        matrix[i][j] = rand() % 10;
  }
}

void print_matrix(int **matrix, size_t const rows, size_t const columns)
{
    for (size_t i = 0; i < rows; ++i)
    {
        for (size_t j = 0; j < columns; ++j)
            printf("[%3d]", matrix[i][j]);

        printf("\n");
    }
}

__global__ void multiply_matrixes(int **A, int **B, int **C)
{
    unsigned int i = threadIdx.x;
    unsigned int j = threadIdx.y;

    C[i][j] = 0;

    for (size_t k = 0; k < 3; ++k)
        C[i][j] += A[i][k] * B[k][j];
}

int main()
{
    srand(time(0));

    int **A, **B, **C;

    hipMallocManaged(&A, sizeof(int*) * 3);
    hipMallocManaged(&B, sizeof(int*) * 3);
    hipMallocManaged(&C, sizeof(int*) * 3);

    for (size_t i = 0; i < 3; ++i)
    {
        hipMallocManaged(&A[i], sizeof(int) * 3);
        hipMallocManaged(&B[i], sizeof(int) * 3);
        hipMallocManaged(&C[i], sizeof(int) * 3);
    }

    fill_matrix(A, 3, 3);
    fill_matrix(B, 3, 3);

    printf("A\n");
    print_matrix(A, 3, 3);
    printf("\nB\n");
    print_matrix(B, 3, 3);

    dim3 gridDim(1);
    dim3 blockDim(3, 3);

    multiply_matrixes<<<gridDim, blockDim>>>(A, B, C);

    hipDeviceSynchronize();

    printf("\nA * B\n");
    print_matrix(C, 3, 3);

    for (size_t i = 0; i < 3; ++i)
    {
        hipFree(A[i]);
        hipFree(B[i]);
        hipFree(C[i]);
    }

    hipFree(A);
    hipFree(B);
    hipFree(C);

    return 0;
}

