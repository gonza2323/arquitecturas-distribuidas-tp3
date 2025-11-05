#include "common.h"

int main() {
    std::string texto = cargarTexto("texto.txt");
    std::vector<std::string> patrones = cargarPatrones("patrones.txt");

    double start = tiempoActual();

    for (size_t i = 0; i < patrones.size(); ++i) {
        size_t count = contarOcurrencias(texto, patrones[i]);
        std::cout << "el patron " << i << " aparece " << count << " veces." << std::endl;
    }

    double end = tiempoActual();
    std::cout << "Tiempo total: " << (end - start) << " segundos." << std::endl;
    return 0;
}
