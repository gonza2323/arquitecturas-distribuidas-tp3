#include "common.h"
#include <mpi.h>
using namespace std;

int main(int argc, char* argv[]) {
    MPI_Init(&argc, &argv);

    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if (argc < 2) {
        if (rank == 0)
            cerr << "Usage: ./mpi N" << endl;
        MPI_Finalize();
        return 1;
    }

    int N = stoi(argv[1]);
    int rowsPerProc = N / size;
    int remainder = N % size;

    int start = rank * rowsPerProc + min(rank, remainder);
    int end = start + rowsPerProc + (rank < remainder ? 1 : 0);
    int localRows = end - start;

    float* A = new float[N * N];
    float* B = new float[N * N];
    float* Cpart = new float[localRows * N]();

    initMatrix(A, N, 0.1f);
    initMatrix(B, N, 0.2f);

    MPI_Barrier(MPI_COMM_WORLD);
    double t0 = MPI_Wtime();

    float localSum = 0.0f;
    for (int i = 0; i < localRows; ++i) {
        for (int k = 0; k < N; ++k) {
            float a_ik = A[(start + i) * N + k];
            for (int j = 0; j < N; ++j)
                Cpart[i * N + j] += a_ik * B[k * N + j];
        }
    }

    for (int i = 0; i < localRows * N; ++i)
        localSum += Cpart[i];

    float globalSum = 0.0f;
    MPI_Reduce(&localSum, &globalSum, 1, MPI_FLOAT, MPI_SUM, 0, MPI_COMM_WORLD);

    double elapsed = MPI_Wtime() - t0;

    if (rank == 0) {
        // Corners from rank 0’s block (first rows)
        cout << fixed << setprecision(4);
        cout << "Matriz resultado (esquinas):" << endl;
        cout << Cpart[0] << " ... " << Cpart[N - 1] << endl;
        cout << Cpart[(localRows - 1) * N] << " ... " << Cpart[localRows * N - 1] << endl;
        cout << "Sumatoria total: " << globalSum << endl;
        cout << "Tiempo de ejecución: " << elapsed << " segundos" << endl;
    }

    delete[] A;
    delete[] B;
    delete[] Cpart;

    MPI_Finalize();
    return 0;
}
