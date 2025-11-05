#include "common.h"
using namespace std;

int main(int argc, char* argv[]) {
    int N = (argc > 1) ? stoi(argv[1]) : 300;

    float* A = new float[N * N];
    float* B = new float[N * N];
    float* C = new float[N * N]();

    initMatrix(A, N, 0.1f);
    initMatrix(B, N, 0.2f);

    double t0 = getTime();

    for (int i = 0; i < N; ++i)
        for (int k = 0; k < N; ++k) {
            float a_ik = A[i * N + k];
            for (int j = 0; j < N; ++j)
                C[i * N + j] += a_ik * B[k * N + j];
        }

    double elapsed = getTime();

    printCorners(C, N);
    cout << "Sumatoria total: " << computeSum(C, N) << endl;
    cout << "Tiempo de ejecución: " << elapsed << " segundos" << endl;

    delete[] A;
    delete[] B;
    delete[] C;
    return 0;
}
