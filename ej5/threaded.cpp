// mult.cpp
#include <iostream>
#include <vector>
#include <thread>
#include <sys/time.h>
#include "common.h"

const int cantDeHilos = 10;

int main() {
    long long N = 100000000;
    timeval t1, t2;
    gettimeofday(&t1, nullptr);

    auto primos = calcularPrimosRaiz(N);
    std::vector<std::vector<long long>> vectoresDePrimos(cantDeHilos);
    std::thread hilos[cantDeHilos];

    long long raiz = (long long)std::ceil(std::sqrt(N));
    long long tamanoIntervalo = (N - raiz) / cantDeHilos;
    long long ultimoIntervalo = (N - raiz) % cantDeHilos;

    for (int i = 0; i < cantDeHilos - 1; i++) {
        long long inicio = raiz + i * tamanoIntervalo;
        long long fin = raiz + (i + 1) * tamanoIntervalo;
        hilos[i] = std::thread([&vectoresDePrimos, &primos, inicio, fin, i](){
            vectoresDePrimos[i] = buscarPrimosEnRango(inicio, fin, primos);
        });
    }
    hilos[cantDeHilos-1] = std::thread([&vectoresDePrimos, &primos, N, tamanoIntervalo, ultimoIntervalo](){
        long long inicio = N - ultimoIntervalo - tamanoIntervalo;
        vectoresDePrimos[cantDeHilos-1] = buscarPrimosEnRango(inicio, N, primos);
    });

    for (int i = 0; i < cantDeHilos; i++) hilos[i].join();
    for (const auto& v : vectoresDePrimos) primos.insert(primos.end(), v.begin(), v.end());

    gettimeofday(&t2, nullptr);
    std::cout << "Cantidad de primos: " << primos.size() << '\n';
    std::cout << "Últimos 10 primos: ";
    for (size_t i = primos.size() - 10; i < primos.size(); i++)
        std::cout << primos[i] << " ";
    std::cout << "\nTiempo ejecución: "
              << double(t2.tv_sec - t1.tv_sec) + double(t2.tv_usec - t1.tv_usec)/1e6
              << " s\n";
}
