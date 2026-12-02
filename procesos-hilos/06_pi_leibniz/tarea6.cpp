#include <iostream>
#include <iomanip>
#include <thread>
#include <vector>
#include <mutex>

constexpr long long TERMS = 200000000LL; /* 200 millones de términos */
constexpr int NUM_THREADS = 4;

static double partial_sum = 0.0;
static std::mutex sum_mutex;

static void leibniz_worker(long long start_k, long long end_k) {
    double local_sum = 0.0;
    for (long long k = start_k; k < end_k; ++k) {
        double sign = (k % 2 == 0) ? 1.0 : -1.0;
        local_sum += sign / static_cast<double>(2 * k + 1);
    }
    std::lock_guard<std::mutex> lock(sum_mutex);
    partial_sum += local_sum;
}

int main() {
    std::vector<std::thread> threads;
    long long chunk = TERMS / NUM_THREADS;

    for (int t = 0; t < NUM_THREADS; ++t) {
        long long s = t * chunk;
        long long e = (t == NUM_THREADS - 1) ? TERMS : (t + 1) * chunk;
        threads.emplace_back(leibniz_worker, s, e);
    }

    for (auto& th : threads) {
        th.join();
    }

    double pi_approx = partial_sum * 4.0;
    std::cout << std::setprecision(12)
              << "Aproximación de pi (" << TERMS << " términos, "
              << NUM_THREADS << " hilos): " << pi_approx << "\n";
    return 0;
}
//Compilación y ejecución: g++ -O2 -pthread -Wall -Wextra -o ej6 ej6.cpp && ./ej6