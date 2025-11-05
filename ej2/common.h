#ifndef COMMON_H
#define COMMON_H

#include <cstdint>

// number of Taylor terms
constexpr std::int64_t TERMS = 10000000LL; // 10 million

// Compute partial sum of the ln(x) series for i in [start, end) (end exclusive).
// x must be > 1.5e6 per your problem statement.
// Uses long double arithmetic.
long double partial_sum(std::int64_t start, std::int64_t end, long double x);

#endif // COMMON_H
