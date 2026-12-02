#include <iostream>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

sem_t plazas; // Semáforo que representa las 3 plazas disponibles

void* auto_hilo(void* arg) {
    int id = *static_cast<int*>(arg);

    // Espera si las 3 plazas están ocupadas; si hay espacio, toma uno
    sem_wait(&plazas);
    std::cout << "Auto " << id << " estacionado" << std::endl;

    // Simula el tiempo estacionado
    sleep(2);

    // Libera la plaza para que otro auto pueda entrar
    std::cout << "Auto " << id << " saliendo" << std::endl;
    sem_post(&plazas);

    pthread_exit(nullptr);
}

int main() {
    const int NUM_AUTOS = 8;
    const int NUM_PLAZAS = 3;

    // Inicializa el semáforo con 3 espacios libres (0 = compartido entre hilos)
    sem_init(&plazas, 0, NUM_PLAZAS);

    pthread_t hilos[NUM_AUTOS];
    int ids[NUM_AUTOS];

    // Crea los 8 hilos (uno por auto)
    for (int i = 0; i < NUM_AUTOS; ++i) {
        ids[i] = i + 1;
        pthread_create(&hilos[i], nullptr, auto_hilo, &ids[i]);
    }

    // Espera a que terminen los 8 autos antes de cerrar el programa
    for (int i = 0; i < NUM_AUTOS; ++i) {
        pthread_join(hilos[i], nullptr);
    }

    // Limpia el semáforo
    sem_destroy(&plazas);
    return 0;
}
