#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void) {
    /* Proceso 1 (proceso actual) */
    printf("proceso 1\n");
    fflush(stdout);

    /* Proceso 2: ls -l */
    pid_t p2 = fork();
    if (p2 < 0) { perror("fork p2"); return 1; }
    if (p2 == 0) {
        execlp("ls", "ls", "-l", (char *)NULL);
        perror("execlp ls");
        _exit(1);
    }
    waitpid(p2, NULL, 0);

    /* Proceso 3: touch texto.txt */
    pid_t p3 = fork();
    if (p3 < 0) { perror("fork p3"); return 1; }
    if (p3 == 0) {
        execlp("touch", "touch", "texto.txt", (char *)NULL);
        perror("execlp touch");
        _exit(1);
    }
    waitpid(p3, NULL, 0);

    /* Proceso 4: cat sobre *.c mediante shell para expandir el comodín */
    pid_t p4 = fork();
    if (p4 < 0) { perror("fork p4"); return 1; }
    if (p4 == 0) {
        char *args[] = {"sh", "-c", "cat *.c", NULL};
        execvp("sh", args);
        perror("execvp sh");
        _exit(1);
    }
    waitpid(p4, NULL, 0);

    return 0;
}
//Compilación y ejecución: gcc -Wall -Wextra -o ej5 ej5.c && ./ej5