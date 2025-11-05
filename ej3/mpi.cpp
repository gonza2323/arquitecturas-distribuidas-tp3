#include "common.h"
#include <mpi.h>

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    // Rank 0 loads patterns to assign them
    std::vector<std::string> patrones;
    if (rank == 0)
        patrones = cargarPatrones("patrones.txt");

    int total_patrones = 0;
    if (rank == 0)
        total_patrones = patrones.size();

    MPI_Bcast(&total_patrones, 1, MPI_INT, 0, MPI_COMM_WORLD);

    // Assign pattern indices — handle uneven splits if size != total_patrones
    int patterns_per_rank = total_patrones / size;
    int remainder = total_patrones % size;

    int start = rank * patterns_per_rank + std::min(rank, remainder);
    int end = start + patterns_per_rank + (rank < remainder ? 1 : 0);

    // Each process loads its local copy of texto.txt
    std::string texto = cargarTexto("texto.txt");

    std::vector<size_t> local_counts(total_patrones, 0);
    std::vector<std::string> local_patterns;

    // Rank 0 sends pattern strings only to ranks that need them
    if (rank == 0) {
        for (int r = 1; r < size; ++r) {
            int s = r * patterns_per_rank + std::min(r, remainder);
            int e = s + patterns_per_rank + (r < remainder ? 1 : 0);
            int count = e - s;
            MPI_Send(&count, 1, MPI_INT, r, 0, MPI_COMM_WORLD);
            for (int i = s; i < e; ++i) {
                int len = patrones[i].size();
                MPI_Send(&len, 1, MPI_INT, r, 0, MPI_COMM_WORLD);
                MPI_Send(patrones[i].data(), len, MPI_CHAR, r, 0, MPI_COMM_WORLD);
            }
        }
        local_patterns.assign(patrones.begin() + start, patrones.begin() + end);
    } else {
        int count;
        MPI_Recv(&count, 1, MPI_INT, 0, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        for (int i = 0; i < count; ++i) {
            int len;
            MPI_Recv(&len, 1, MPI_INT, 0, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
            std::string pat(len, '\0');
            MPI_Recv(pat.data(), len, MPI_CHAR, 0, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
            local_patterns.push_back(pat);
        }
    }

    double start_time = MPI_Wtime();

    // Each process counts its assigned patterns locally
    for (size_t i = 0; i < local_patterns.size(); ++i) {
        int global_index = start + i;
        local_counts[global_index] = contarOcurrencias(texto, local_patterns[i]);
    }

    double end_time = MPI_Wtime();
    double local_elapsed = end_time - start_time;

    std::vector<size_t> global_counts;
    if (rank == 0)
        global_counts.resize(total_patrones);

    MPI_Reduce(local_counts.data(),
               rank == 0 ? global_counts.data() : nullptr,
               total_patrones, MPI_UNSIGNED_LONG_LONG, MPI_SUM, 0, MPI_COMM_WORLD);

    double max_time;
    MPI_Reduce(&local_elapsed, &max_time, 1, MPI_DOUBLE, MPI_MAX, 0, MPI_COMM_WORLD);

    if (rank == 0) {
        for (int i = 0; i < total_patrones; ++i)
            std::cout << "el patron " << i << " aparece " << global_counts[i] << " veces." << std::endl;

        std::cout << "Tiempo total: " << max_time << " segundos." << std::endl;
    }

    MPI_Finalize();
    return 0;
}
