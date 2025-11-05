#include "common.h"
using namespace std;

double getTime() {
    using namespace chrono;
    static auto start = high_resolution_clock::now();
    auto now = high_resolution_clock::now();
    duration<double> diff = now - start;
    start = now;
    return diff.count();
}

void initMatrix(float* M, int N, float value) {
    for (int i = 0; i < N * N; ++i)
        M[i] = value;
}

void printCorners(const float* C, int N) {
    cout << fixed << setprecision(4);
    cout << "Matriz resultado (esquinas):" << endl;
    cout << C[0] << " ... " << C[N - 1] << endl;
    cout << C[(N - 1) * N] << " ... " << C[N * N - 1] << endl;
}

float computeSum(const float* C, int N) {
    float total = 0.0f;
    for (int i = 0; i < N * N; ++i)
        total += C[i];
    return total;
}
