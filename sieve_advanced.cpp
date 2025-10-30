// sieve_advanced.cpp
// Детализированная версия для FlameGraph: выносим горячие части в функции
// и запрещаем инлайнинг, чтобы стек разворачивался красиво.

#include <iostream>
#include <vector>
#include <cmath>
#include <cstdint>
#include <string>

using std::cout;
using std::endl;
using std::string;
using std::vector;

#if defined(__GNUC__) || defined(__clang__)
  #define NOINLINE __attribute__((noinline))
#else
  #define NOINLINE
#endif

// Ядро решета: помечаем составные числа
static NOINLINE
void mark_composites(vector<uint8_t>& isComp, int N) {
    int limit = static_cast<int>(std::sqrt(static_cast<double>(N)));
    for (int p = 2; p <= limit; ++p) {
        if (!isComp[(size_t)p]) {
            long long start = 1LL * p * p;
            for (long long j = start; j <= N; j += p) {
                isComp[(size_t)j] = 1;
            }
        }
    }
}

// Подсчёт простых чисел
static NOINLINE
int count_primes(const vector<uint8_t>& isComp, int N) {
    int cnt = 0;
    for (int i = 2; i <= N; ++i)
        if (!isComp[(size_t)i]) ++cnt;
    return cnt;
}

// Лёгкая "страховка" от агрессивной оптимизации
static NOINLINE
unsigned long long checksum(const vector<uint8_t>& isComp, int N) {
    unsigned long long h = 1469598103934665603ull; // FNV-1a seed
    int step = (N > 100) ? (N/97 + 1) : 1;
    for (int i = 2; i <= N; i += step) {
        h ^= (unsigned long long)i;                  h *= 1099511628211ull;
        h ^= (unsigned long long)isComp[(size_t)i];  h *= 1099511628211ull;
    }
    return h;
}

int main(int argc, char** argv) {
    int N = 25'000'000;               // по умолчанию 25 млн
    if (argc >= 2) {
        try { N = std::stoi(string(argv[1])); }
        catch (...) { /* оставим N */ }
    }

    vector<uint8_t> isComp((size_t)N + 1, 0);

    mark_composites(isComp, N);
    int cnt = count_primes(isComp, N);
    auto h  = checksum(isComp, N);

    cout << "Primes up to " << N << " = " << cnt
         << "  (checksum=" << h << ")\n";
    return 0;
}
