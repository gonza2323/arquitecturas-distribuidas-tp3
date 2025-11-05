#include <iostream>
#include <iomanip>
#include <chrono>
#include "common.h"

int main() {
    long double x;
    std::cout << "Enter operand x (must be > 1500000): ";
    if (!(std::cin >> x)) {
        std::cerr << "Failed reading x\n";
        return 1;
    }
    if (x < 1500000.0L) {
        std::cerr << "x must be > 1500000\n";
        return 1;
    }

    auto t0 = std::chrono::high_resolution_clock::now();
    long double sum = partial_sum(0, TERMS, x);
    auto t1 = std::chrono::high_resolution_clock::now();
    std::chrono::duration<long double> dt = t1 - t0;

    // final ln(x) is the series result
    std::cout << std::setprecision(15);
    std::cout << "Resultado: " << sum << std::endl;
    std::cout << "Tiempo ejecución (s): " << dt.count() << std::endl;
    return 0;
}
