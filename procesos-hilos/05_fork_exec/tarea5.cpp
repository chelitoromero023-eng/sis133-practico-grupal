#include <iostream>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    for (int i = 1; i <= 4; ++i) {
        pid_t pid = fork();

        if (pid < 0) {
            std::cerr << "Error en fork()" << std::endl;
            return 1;
        } else if (pid == 0) {
            if (i == 1) {
                std::cout << "proceso 1" << std::endl;
                return 0;
            } else if (i == 2) {
                execlp("ls", "ls", "-l", nullptr);
                perror("execlp ls");
                return 1;
            } else if (i == 3) {
                execlp("touch", "touch", "texto.txt", nullptr);
                perror("execlp touch");
                return 1;
            } else if (i == 4) {
                char cmd[] = "sh";
                char flag[] = "-c";
                char script[] = "cat *.c 2>/dev/null || cat *.cpp";
                char* args[] = {cmd, flag, script, nullptr};
                execvp("sh", args);
                perror("execvp cat");
                return 1;
            }
        }
    }

    for (int i = 0; i < 4; ++i) {
        wait(nullptr);
    }

    return 0;
}
