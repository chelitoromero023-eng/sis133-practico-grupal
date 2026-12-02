#include <iostream>
#include <pthread.h>
#include <unistd.h>
#include <sys/wait.h>

using namespace std;

struct ArgsHilo {
    int id_proceso;
    int id_hilo;
    int segundos_objetivo;
};

void* trabajador_hilo(void* arg) {
    ArgsHilo* datos = static_cast<ArgsHilo*>(arg);
    int transcurrido = 0;
    int iteraciones = 0;

    while (transcurrido < datos->segundos_objetivo) {
        sleep(2);
        transcurrido += 2;
        iteraciones++;
        cout << "[Proceso #" << datos->id_proceso
             << " PID=" << getpid()
             << " | Hilo " << datos->id_hilo
             << "] Iteración " << iteraciones
             << " (" << transcurrido << "s / " << datos->segundos_objetivo << "s)"
             << endl;
    }

    pthread_exit(nullptr);
}

void ejecutar_proceso_con_hilos(int num_proc, int segundos_objetivo) {
    const int NUM_HILOS = 2;
    pthread_t hilos[NUM_HILOS];
    ArgsHilo args[NUM_HILOS];

    cout << ">>> Iniciando Proceso #" << num_proc
         << " (PID=" << getpid() << ") con " << NUM_HILOS << " hilos..." << endl;

    for (int i = 0; i < NUM_HILOS; ++i) {
        args[i] = {num_proc, i + 1, segundos_objetivo};
        pthread_create(&hilos[i], nullptr, trabajador_hilo, &args[i]);
    }

    for (int i = 0; i < NUM_HILOS; ++i) {
        pthread_join(hilos[i], nullptr);
    }

    cout << "<<< Proceso #" << num_proc
         << " (PID=" << getpid() << ") finalizado." << endl;
}

int main() {
    const int DURACION = 22; // Supera los 20 segundos requeridos
    const int NUM_PROCESOS = 2;

    for (int p = 1; p <= NUM_PROCESOS; ++p) {
        pid_t pid = fork();
        if (pid < 0) {
            cerr << "Error en fork()" << endl;
            return 1;
        } else if (pid == 0) {
            ejecutar_proceso_con_hilos(p, DURACION);
            return 0;
        }
    }

    for (int p = 0; p < NUM_PROCESOS; ++p) {
        wait(nullptr);
    }

    cout << "Todos los procesos e hilos terminaron correctamente (>20s)." << endl;
    return 0;
}
