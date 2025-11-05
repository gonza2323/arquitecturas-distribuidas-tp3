#include "common.h"
#include <thread>

int main() {
    std::string texto = cargarTexto("texto.txt");
    std::vector<std::string> patrones = cargarPatrones("patrones.txt");

    size_t n = patrones.size();
    std::vector<size_t> resultados(n, 0);
    std::vector<std::thread> hilos;

    double start = tiempoActual();

    for (size_t i = 0; i < n; ++i) {
        hilos.emplace_back([&, i]() {
            resultados[i] = contarOcurrencias(texto, patrones[i]);
        });
    }

    for (auto& t : hilos) t.join();

    double end = tiempoActual();

    for (size_t i = 0; i < n; ++i)
        std::cout << "el patron " << i << " aparece " << resultados[i] << " veces." << std::endl;

    std::cout << "Tiempo total: " << (end - start) << " segundos." << std::endl;
    return 0;
}
