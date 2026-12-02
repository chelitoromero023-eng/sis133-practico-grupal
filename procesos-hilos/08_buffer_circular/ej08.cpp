#include <iostream>
#include <thread>
#include <mutex>
#include <semaphore.h>
#include <cstdlib>
#include <ctime>
#include <chrono>

using namespace std;

const int TAM = 5;
int buffer[TAM];
int in_idx = 0;
int out_idx = 0;

sem_t sem_vacios;
sem_t sem_llenos;
mutex mtx;

void productor(int id) {
    for (int i = 0; i < 6; ++i) {
        int num = rand() % 100;
        sem_wait(&sem_vacios);
        mtx.lock();

        buffer[in_idx] = num;
        cout << "[Productor " << id << "] Inserto " << num << " en pos " << in_idx << endl;
        in_idx = (in_idx + 1) % TAM;

        mtx.unlock();
        sem_post(&sem_llenos);
        this_thread::sleep_for(chrono::milliseconds(300));
    }
}

void consumidor(int id) {
    for (int i = 0; i < 6; ++i) {
        sem_wait(&sem_llenos);
        mtx.lock();

        int num = buffer[out_idx];
        cout << "  [Consumidor " << id << "] Extrajo " << num << " de pos " << out_idx << endl;
        out_idx = (out_idx + 1) % TAM;

        mtx.unlock();
        sem_post(&sem_vacios);
        this_thread::sleep_for(chrono::milliseconds(450));
    }
}

int main() {
    srand(time(nullptr));
    sem_init(&sem_vacios, 0, TAM);
    sem_init(&sem_llenos, 0, 0);

    thread p1(productor, 1);
    thread p2(productor, 2);
    thread c1(consumidor, 1);
    thread c2(consumidor, 2);

    p1.join();
    p2.join();
    c1.join();
    c2.join();

    sem_destroy(&sem_vacios);
    sem_destroy(&sem_llenos);
    return 0;
}
