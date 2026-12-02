#include <iostream>
#include <cstdlib>
#include <ctime>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    int codigos_salida[3] = {11, 22, 33};

    for (int i = 0; i < 3; ++i) {
        pid_t pid = fork();

        if (pid < 0) {
            std::cerr << "Error al crear proceso hijo " << i + 1 << std::endl;
            return 1;
        } else if (pid == 0) {
            srand(static_cast<unsigned int>(time(nullptr)) ^ static_cast<unsigned int>(getpid()));
            int tiempo = (rand() % 3) + 1;
            std::cout << "[Hijo " << i + 1 << "] PID=" << getpid()
                      << ", PPID=" << getppid()
                      << ", durmiendo " << tiempo << " s, saldrá con código "
                      << codigos_salida[i] << std::endl;
            sleep(tiempo);
            return codigos_salida[i];
        }
    }

    std::cout << "[Padre PID=" << getpid() << "] Esperando que terminen los 3 hijos..." << std::endl;

    int status;
    pid_t terminado;
    int orden = 1;
    while ((terminado = wait(&status)) > 0) {
        if (WIFEXITED(status)) {
            std::cout << "Orden " << orden++ << " -> PID " << terminado
                      << " terminó con código de salida: " << WEXITSTATUS(status) << std::endl;
        }
    }

    return 0;
}
