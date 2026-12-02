#include <iostream>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

using namespace std;

const int TAM_BUFFER = 5;
const int TOTAL_ITEMS = 12;

int buffer[TAM_BUFFER];
int in_idx = 0;
int out_idx = 0;

sem_t vacios;
sem_t llenos;
pthread_mutex_t mutex_buf = PTHREAD_MUTEX_INITIALIZER;

void* productor(void* arg) {
    (void)arg;
    for (int item = 1; item <= TOTAL_ITEMS; ++item) {
        sem_wait(&vacios);
        pthread_mutex_lock(&mutex_buf);

        buffer[in_idx] = item;
        cout << "[Productor] Produjo " << item
             << " en posición " << in_idx << endl;
        in_idx = (in_idx + 1) % TAM_BUFFER;

        pthread_mutex_unlock(&mutex_buf);
        sem_post(&llenos);

        usleep(120000); // 0.12 s para observar el flujo
    }
    pthread_exit(nullptr);
}

void* consumidor(void* arg) {
    (void)arg;
    for (int i = 0; i < TOTAL_ITEMS; ++i) {
        sem_wait(&llenos);
        pthread_mutex_lock(&mutex_buf);

        int dato = buffer[out_idx];
        cout << "  [Consumidor] Consumió " << dato
             << " desde posición " << out_idx << endl;
        out_idx = (out_idx + 1) % TAM_BUFFER;

        pthread_mutex_unlock(&mutex_buf);
        sem_post(&vacios);

        usleep(200000); // 0.20 s para observar esperas cuando se llena
    }
    pthread_exit(nullptr);
}

int main() {
    sem_init(&vacios, 0, TAM_BUFFER);
    sem_init(&llenos, 0, 0);

    pthread_t h_prod, h_cons;
    pthread_create(&h_prod, nullptr, productor, nullptr);
    pthread_create(&h_cons, nullptr, consumidor, nullptr);

    pthread_join(h_prod, nullptr);
    pthread_join(h_cons, nullptr);

    sem_destroy(&vacios);
    sem_destroy(&llenos);
    pthread_mutex_destroy(&mutex_buf);

    cout << "Buffer circular completado (" << TOTAL_ITEMS << " elementos)." << endl;
    return 0;
}
