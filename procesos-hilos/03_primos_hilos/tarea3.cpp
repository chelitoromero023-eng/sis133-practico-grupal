#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define TOTAL_NUMS 10000000
#define NUM_THREADS 4

static int numbers[TOTAL_NUMS];
static long long prime_count = 0;
static pthread_mutex_t count_mutex = PTHREAD_MUTEX_INITIALIZER;

typedef struct {
    int start;
    int end;
} Range;

static int is_prime(int n) {
    if (n < 2) return 0;
    if (n == 2) return 1;
    if (n % 2 == 0) return 0;
    for (int d = 3; (long long)d * d <= n; d += 2) {
        if (n % d == 0) return 0;
    }
    return 1;
}

static void *worker(void *arg) {
    Range *r = (Range *)arg;
    long long local_primes = 0;

    for (int i = r->start; i < r->end; i++) {
        if (is_prime(numbers[i])) {
            local_primes++;
        }
    }

    /* Sección crítica protegida con mutex */
    pthread_mutex_lock(&count_mutex);
    prime_count += local_primes;
    pthread_mutex_unlock(&count_mutex);

    return NULL;
}

int main(void) {
    srand((unsigned int)time(NULL));
    for (int i = 0; i < TOTAL_NUMS; i++) {
        numbers[i] = rand() % 1000000;
    }

    pthread_t threads[NUM_THREADS];
    Range ranges[NUM_THREADS];
    int chunk = TOTAL_NUMS / NUM_THREADS;

    for (int t = 0; t < NUM_THREADS; t++) {
        ranges[t].start = t * chunk;
        ranges[t].end = (t == NUM_THREADS - 1) ? TOTAL_NUMS : (t + 1) * chunk;
        pthread_create(&threads[t], NULL, worker, &ranges[t]);
    }

    for (int t = 0; t < NUM_THREADS; t++) {
        pthread_join(threads[t], NULL);
    }

    pthread_mutex_destroy(&count_mutex);
    printf("Total de números primos encontrados en %d elementos: %lld\n",
           TOTAL_NUMS, prime_count);
    return 0;
}
//Compilación y ejecución: gcc -O2 -pthread -Wall -Wextra -o ej3 ej3.c && ./ej3