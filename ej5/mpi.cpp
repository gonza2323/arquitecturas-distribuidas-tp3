// mpi.cpp
#include <mpi.h>
#include <iostream>
#include <vector>
#include <cmath>
#include <sys/time.h>
#include "common.h"

int main(int argc, char** argv) {
    if (argc != 2) {
        std::cerr << "Uso: ./mpi N\n";
        return 1;
    }
    long long N = std::stoll(argv[1]);

    MPI_Init(&argc, &argv);
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    timeval t1, t2;
    if (rank == 0) gettimeofday(&t1, nullptr);

    auto primosBase = calcularPrimosRaiz(N);

    long long raiz = (long long)std::ceil(std::sqrt(N));
    long long tamanoIntervalo = (N - raiz) / size;
    long long inicio = raiz + rank * tamanoIntervalo;
    long long fin = (rank == size - 1) ? N : inicio + tamanoIntervalo;

    auto primosLocales = buscarPrimosEnRango(inicio, fin, primosBase);

    // gather sizes first
    std::vector<int> sizes(size);
    int localSize = primosLocales.size();
    MPI_Gather(&localSize, 1, MPI_INT, sizes.data(), 1, MPI_INT, 0, MPI_COMM_WORLD);

    std::vector<long long> primosFinal;
    if (rank == 0) primosFinal = primosBase;

    if (rank == 0) {
        std::vector<int> displs(size, 0);
        int total = primosBase.size();
        for (int i = 1; i < size; i++) {
            displs[i] = total;
            total += sizes[i];
        }
        primosFinal.resize(total);
        std::copy(primosBase.begin(), primosBase.end(), primosFinal.begin());
        for (int i = 1; i < size; i++) {
            MPI_Recv(primosFinal.data() + displs[i], sizes[i], MPI_LONG_LONG_INT, i, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        }
    } else {
        MPI_Send(primosLocales.data(), localSize, MPI_LONG_LONG_INT, 0, 0, MPI_COMM_WORLD);
    }

    if (rank == 0) {
        gettimeofday(&t2, nullptr);
        std::cout << "Cantidad de primos: " << primosFinal.size() << "\nÚltimos 10 primos: ";
        for (size_t i = primosFinal.size() - 10; i < primosFinal.size(); i++)
            std::cout << primosFinal[i] << " ";
        std::cout << "\nTiempo ejecución: "
                  << double(t2.tv_sec - t1.tv_sec) + double(t2.tv_usec - t1.tv_usec)/1e6
                  << " s\n";
    }

    MPI_Finalize();
}
