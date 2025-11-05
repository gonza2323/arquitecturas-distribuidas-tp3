#include <iostream>
#include <iomanip>
#include <vector>
#include <thread>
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

    int num_threads;
    std::cout << "Enter number of threads (suggest divisors of 10000000): ";
    if (!(std::cin >> num_threads) || num_threads <= 0) {
        std::cerr << "Invalid thread count\n";
        return 1;
    }

    // compute ranges: we distribute TERMS evenly (some threads may get +1 if remainder)
    std::int64_t base = TERMS / num_threads;
    int rem = static_cast<int>(TERMS % num_threads);

    std::vector<long double> partials(num_threads, 0.0L);
    std::vector<std::thread> threads;
    threads.reserve(num_threads);

    auto t0 = std::chrono::high_resolution_clock::now();

    std::int64_t start = 0;
    for (int t = 0; t < num_threads; ++t) {
        std::int64_t extra = (t < rem) ? 1 : 0;
        std::int64_t count = base + extra;
        std::int64_t end = start + count;

        threads.emplace_back([start, end, x, &partials, t]() {
            partials[t] = partial_sum(start, end, x);
        });

        start = end;
    }

    for (auto &th : threads) if (th.joinable()) th.join();

    long double total = 0.0L;
    for (auto v : partials) total += v;

    auto t1 = std::chrono::high_resolution_clock::now();
    std::chrono::duration<long double> dt = t1 - t0;

    std::cout << std::setprecision(15);
    std::cout << "Resultado: " << total << std::endl;
    std::cout << "Tiempo ejecución (s): " << dt.count() << std::endl;
    return 0;
}
