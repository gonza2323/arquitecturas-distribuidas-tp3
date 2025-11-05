// primes.h
#pragma once
#include <vector>
#include <cmath>

using ll = long long;

bool esPrimo(ll n, const std::vector<ll>& primos) {
    if (n < 2) return false;
    if (n == 2) return true;
    if (n % 2 == 0) return false;

    for (ll p : primos) {
        if (p > std::ceil(std::sqrt(n))) break;
        if (n % p == 0) return false;
    }
    return true;
}

// Generate primes up to sqrt(N)
std::vector<ll> calcularPrimosRaiz(ll N) {
    std::vector<ll> primos = {2};
    for (ll i = 3; i <= std::ceil(std::sqrt(N)); i += 2) {
        if (esPrimo(i, primos))
            primos.push_back(i);
    }
    return primos;
}

// Find primes in [start, end) using known primes for trial division
std::vector<ll> buscarPrimosEnRango(ll start, ll end, const std::vector<ll>& primosBase) {
    std::vector<ll> resultado;
    if (start < 3) start = 3;
    if (start % 2 == 0) ++start;

    for (ll i = start; i < end; i += 2) {
        if (esPrimo(i, primosBase))
            resultado.push_back(i);
    }
    return resultado;
}
