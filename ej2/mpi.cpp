#include <iostream>
#include <iomanip>
#include <mpi.h>
#include "common.h"

// Note: compile with mpicxx

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    long double x = 0.0L;
    if (rank == 0) {
        if (argc < 2) {
            std::cerr << "Usage: " << argv[0] << " <x>" << std::endl;
            MPI_Abort(MPI_COMM_WORLD, 1);
        }
        x = strtold(argv[1], nullptr);
        if (x < 1500000.0L) {
            std::cerr << "x must be > 1500000\n";
            MPI_Abort(MPI_COMM_WORLD, 1);
        }
    }

    // broadcast x from rank 0 to all ranks
    MPI_Bcast(&x, 1, MPI_LONG_DOUBLE, 0, MPI_COMM_WORLD);

    // divide work across ranks fairly: some ranks get +1 if remainder
    std::int64_t base = TERMS / size;
    int rem = static_cast<int>(TERMS % size);

    std::int64_t start = rank * base + std::min(rank, rem);
    std::int64_t count = base + (rank < rem ? 1 : 0);
    std::int64_t end = start + count;

    // synchronize and time with MPI_Wtime
    MPI_Barrier(MPI_COMM_WORLD);
    double t0 = MPI_Wtime();

    long double local_sum = partial_sum(start, end, x);

    // reduce to rank 0
    long double total_sum = 0.0L;
    MPI_Reduce(&local_sum, &total_sum, 1, MPI_LONG_DOUBLE, MPI_SUM, 0, MPI_COMM_WORLD);

    double t1 = MPI_Wtime();

    if (rank == 0) {
        double elapsed = t1 - t0;
        std::cout << std::setprecision(15);
        std::cout << "Resultado: " << total_sum << std::endl;
        std::cout << "Tiempo ejecución (s): " << elapsed << std::endl;
    }

    MPI_Finalize();
    return 0;
}
