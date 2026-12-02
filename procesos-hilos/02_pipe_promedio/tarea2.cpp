#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void) {
    int p2c[2]; /* Padre -> Hijo */
    int c2p[2]; /* Hijo -> Padre */

    if (pipe(p2c) < 0 || pipe(c2p) < 0) {
        perror("pipe");
        return 1;
    }

    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        return 1;
    }

    if (pid == 0) {
        close(p2c[1]);
        close(c2p[0]);

        int nums[10];
        ssize_t nbytes = read(p2c[0], nums, sizeof(nums));
        close(p2c[0]);

        if (nbytes != (ssize_t)sizeof(nums)) {
            perror("read hijo");
            _exit(1);
        }

        long long sum = 0;
        for (int i = 0; i < 10; i++) {
            sum += nums[i];
        }
        double avg = (double)sum / 10.0;

        if (write(c2p[1], &avg, sizeof(avg)) != (ssize_t)sizeof(avg)) {
            perror("write hijo");
            _exit(1);
        }
        close(c2p[1]);
        _exit(0);
    }

    /* Proceso padre */
    close(p2c[0]);
    close(c2p[1]);

    int data[10] = {10, 20, 30, 40, 50, 60, 70, 80, 90, 100};
    if (write(p2c[1], data, sizeof(data)) != (ssize_t)sizeof(data)) {
        perror("write padre");
        return 1;
    }
    close(p2c[1]);

    double result = 0.0;
    if (read(c2p[0], &result, sizeof(result)) != (ssize_t)sizeof(result)) {
        perror("read padre");
        return 1;
    }
    close(c2p[0]);
    wait(NULL);

    printf("Promedio recibido del hijo: %.2f\n", result);
    return 0;
}
//Compilación y ejecución: gcc -Wall -Wextra -o ej2 ej2.c && ./ej2