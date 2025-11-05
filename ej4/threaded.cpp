#include "common.h"
#include <thread>
#include <vector>
#include <mutex>
using namespace std;

int main(int argc, char* argv[]) {
    int N = (argc > 1) ? stoi(argv[1]) : 300;
    int numThreads = thread::hardware_concurrency();
    if (numThreads == 0) numThreads = 4;

    float* A = new float[N * N];
    float* B = new float[N * N];
    float* C = new float[N * N]();

    initMatrix(A, N, 0.1f);
    initMatrix(B, N, 0.2f);

    double t0 = getTime();
    vector<thread> threads;
    mutex sumMutex;
    float totalSum = 0.0f;

    auto worker = [&](int start, int end) {
        float localSum = 0.0f;
        for (int i = start; i < end; ++i) {
            for (int k = 0; k < N; ++k) {
                float a_ik = A[i * N + k];
                for (int j = 0; j < N; ++j)
                    C[i * N + j] += a_ik * B[k * N + j];
            }
        }
        for (int i = start; i < end; ++i)
            for (int j = 0; j < N; ++j)
                localSum += C[i * N + j];

        lock_guard<mutex> lock(sumMutex);
        totalSum += localSum;
    };

    int chunk = N / numThreads;
    int remainder = N % numThreads;
    int row = 0;
    for (int t = 0; t < numThreads; ++t) {
        int start = row;
        int end = start + chunk + (t < remainder ? 1 : 0);
        threads.emplace_back(worker, start, end);
        row = end;
    }

    for (auto &th : threads) th.join();
    double elapsed = getTime();

    printCorners(C, N);
    cout << "Sumatoria total: " << totalSum << endl;
    cout << "Tiempo de ejecución: " << elapsed << " segundos" << endl;

    delete[] A;
    delete[] B;
    delete[] C;
    return 0;
}
