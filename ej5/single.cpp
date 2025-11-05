// main.cpp
#include <iostream>
#include <vector>
#include <sys/time.h>
#include "common.h"

int main() {
    long long N = 100000000;
    timeval t1, t2;
    gettimeofday(&t1, nullptr);

    auto primos = calcularPrimosRaiz(N);
    auto primosRestantes = buscarPrimosEnRango((long long)std::ceil(std::sqrt(N)), N, primos);
    primos.insert(primos.end(), primosRestantes.begin(), primosRestantes.end());

    gettimeofday(&t2, nullptr);
    std::cout << "Cantidad de primos: " << primos.size() << '\n';
    std::cout << "Últimos 10 primos: ";
    for (size_t i = primos.size() - 10; i < primos.size(); i++)
        std::cout << primos[i] << " ";
    std::cout << "\nTiempo ejecución: "
              << double(t2.tv_sec - t1.tv_sec) + double(t2.tv_usec - t1.tv_usec)/1e6
              << " s\n";
}
