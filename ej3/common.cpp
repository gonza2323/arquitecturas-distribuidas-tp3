#include "common.h"

std::string cargarTexto(const std::string& path) {
    std::ifstream archivo(path, std::ios::binary);
    if (!archivo) {
        std::cerr << "No se pudo abrir el archivo de texto: " << path << std::endl;
        exit(1);
    }
    archivo.seekg(0, std::ios::end);
    std::string texto;
    texto.resize(archivo.tellg());
    archivo.seekg(0, std::ios::beg);
    archivo.read(&texto[0], texto.size());
    return texto;
}

std::vector<std::string> cargarPatrones(const std::string& path) {
    std::ifstream archivo(path);
    if (!archivo) {
        std::cerr << "No se pudo abrir el archivo de patrones: " << path << std::endl;
        exit(1);
    }
    std::vector<std::string> patrones;
    std::string linea;
    while (std::getline(archivo, linea)) {
        if (!linea.empty())
            patrones.push_back(linea);
    }
    return patrones;
}

size_t contarOcurrencias(const std::string& text, const std::string& pattern) {
    size_t count = 0;
    size_t pos = 0;
    while ((pos = text.find(pattern, pos)) != std::string::npos) {
        ++count;
        ++pos;  // allow overlapping matches
    }
    return count;
}
