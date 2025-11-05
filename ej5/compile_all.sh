# Build single (no threads)
g++ -O3 -std=c++17 single.cpp -o single.out

# Build threaded (link as normal, uses std::thread)
g++ -O3 -lpthread -std=c++17 threaded.cpp -o threaded.out

# Build MPI (use mpicxx)
mpicxx -O3 -std=c++17 mpi.cpp -o mpi.out