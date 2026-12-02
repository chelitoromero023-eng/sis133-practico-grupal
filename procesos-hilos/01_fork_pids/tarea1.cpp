#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <time.h>

int main(void) {
    pid_t pids[3];
    int sleep_times[3] = {1, 2, 3};
    int exit_codes[3]  = {11, 22, 33};

    for (int i = 0; i < 3; i++) {
        pid_t pid = fork();
        if (pid < 0) {
            perror("fork");
            return 1;
        }
        if (pid == 0) {
            srand((unsigned int)(time(NULL) ^ (getpid() * 7919)));
            int delay = (rand() % 3) + 1; /* 1 a 3 segundos */
            printf("[Hijo %d] PID=%d, PPID=%d, durmiendo %d s, saldrá con código %d\n",
                   i + 1, getpid(), getppid(), delay, exit_codes[i]);
            fflush(stdout);
            sleep(delay);
            _exit(exit_codes[i]);
        }
        pids[i] = pid;
    }

    printf("[Padre PID=%d] Esperando que terminen los 3 hijos...\n", getpid());
    int status;
    pid_t finished_pid;
    int order = 1;
    while ((finished_pid = waitpid(-1, &status, 0)) > 0) {
        if (WIFEXITED(status)) {
            printf("Orden %d -> PID %d terminó con código de salida: %d\n",
                   order++, finished_pid, WEXITSTATUS(status));
        }
    }
    (void)sleep_times;
    return 0;
}
//Compilación y ejecución: gcc -Wall -Wextra -o ej1 ej1.c && ./ej1