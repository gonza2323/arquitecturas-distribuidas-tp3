#include "common.h"
#include <cmath>

// Compute one partial sum over indices [start, end)
long double partial_sum(std::int64_t start, std::int64_t end, long double x) {
    long double b = (x - 1.0L) / (x + 1.0L);
    long double sum = 0.0L;

    // To reduce repeated evaluation of pow for large exponents we compute
    // using powl for each term. This is expensive but matches the original intent.
    // We keep everything in long double to avoid precision downgrades.
    for (std::int64_t i = start; i < end; ++i) {
        long double denom = 2.0L * i + 1.0L;
        // powl with big exponents is heavy but acceptable for benchmarking
        long double p = powl(b, denom); // powl(b, 2*i+1)
        long double term = 2.0L / denom * p;
        sum += term;
    }
    return sum;
}
