#include <mpi.h>
#include <iostream>
#include <unistd.h>   // gethostname
#include "direccion_IP.cpp"

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);

    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    char mi_IP[100];
    obtener_IP(mi_IP);

    char hostname[256];
    gethostname(hostname, sizeof(hostname));

    std::cout << "Hola Mundo! soy el proceso " << rank 
              << " de " << size 
              << " corriendo en la máquina " << hostname
              << " IP= " << mi_IP << std::endl;

    MPI_Finalize();
    return 0;
}
