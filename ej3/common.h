#ifndef COMMON_H
#define COMMON_H

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <chrono>
#include <algorithm>

// Load entire text file into a string
std::string cargarTexto(const std::string& path);

// Load patterns (one per line)
std::vector<std::string> cargarPatrones(const std::string& path);

// Count how many times `pattern` appears in `text`
size_t contarOcurrencias(const std::string& text, const std::string& pattern);

// Time utility
inline double tiempoActual() {
    using namespace std::chrono;
    return duration_cast<duration<double>>(high_resolution_clock::now().time_since_epoch()).count();
}

#endif
