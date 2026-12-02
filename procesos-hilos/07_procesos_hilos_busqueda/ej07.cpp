#include <iostream>
#include <fstream>
#include <vector>
#include <thread>
#include <chrono>
#include <ctime>
#include <cstdlib>
#include <sys/wait.h>
#include <unistd.h>

using namespace std;

string horaActual() {
    time_t ahora = time(nullptr);
    tm* lt = localtime(&ahora);
    char buf[64];
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", lt);
    return string(buf);
}

void hiloConsolaFecha() {
    for (int i = 0; i < 11; ++i) {
        cout << "[Hijo1 - HiloConsola] Fecha: " << horaActual() << endl;
        this_thread::sleep_for(chrono::seconds(2));
    }
}

void hiloArchivoFecha() {
    ofstream archivo("fecha_ej07.txt", ios::app);
    for (int i = 0; i < 8; ++i) {
        if (archivo.is_open()) {
            archivo << horaActual() << "\n";
            archivo.flush();
        }
        this_thread::sleep_for(chrono::seconds(3));
    }
}

void hiloBuscar(const vector<int>& datos, int inicio, int fin, int x, int id) {
    int encontrados = 0;
    for (int i = inicio; i < fin; ++i) {
        if (datos[i] == x) {
            encontrados++;
        }
    }
    this_thread::sleep_for(chrono::seconds(21));
    cout << "[Hijo2 - Hilo" << id << "] Coincidencias de " << x << ": " << encontrados << endl;
}

int main() {
    int x;
    cout << "Ingrese el numero entero x a buscar: ";
    cin >> x;

    pid_t pid1 = fork();
    if (pid1 == 0) {
        thread t1(hiloConsolaFecha);
        thread t2(hiloArchivoFecha);
        t1.join();
        t2.join();
        return 0;
    }

    pid_t pid2 = fork();
    if (pid2 == 0) {
        const int N = 10000000;
        vector<int> datos(N);
        srand(time(nullptr) ^ getpid());
        for (int i = 0; i < N; ++i) {
            datos[i] = rand() % 100000;
        }
        thread b1(hiloBuscar, cref(datos), 0, N / 2, x, 1);
        thread b2(hiloBuscar, cref(datos), N / 2, N, x, 2);
        b1.join();
        b2.join();
        return 0;
    }

    waitpid(pid1, nullptr, 0);
    waitpid(pid2, nullptr, 0);
    cout << "Ambos procesos hijos finalizaron." << endl;
    return 0;
}
