# SIS-133: Arquitectura Computacional y Sistemas Operativos
**Trabajo Practico Grupal - Universidad Catolica Boliviana (UCB)**

## Estructura del Repositorio

### 1. Procesos e Hilos (`procesos-hilos/`)
1. `01_fork_pids/tarea1.cpp` — Creacion de 3 procesos hijos con `fork()`, PIDs y orden de finalizacion.
2. `02_pipe_promedio/tarea2.cpp` — Comunicacion bidireccional entre padre e hijo mediante dos tuberias (`pipe`).
3. `03_primos_hilos/tarea3.cpp` — Conteo de numeros primos en 10 millones de enteros usando 4 hilos y `mutex`.
4. `04_estacionamiento/tarea4.cpp` — Simulacion de estacionamiento (3 plazas, 8 autos) con semaforos.
5. `05_fork_exec/tarea5.cpp` — 4 procesos con `fork()` ejecutando `ls -l`, `touch texto.txt` y `cat` mediante `exec`.
6. `06_pi_leibniz/tarea6.cpp` — Calculo paralelo de Pi (Serie de Leibniz) con 4 hilos.
7. `07_procesos_hilos_busqueda/ej07.cpp` — 2 procesos hijos con 2 hilos cada uno (fechas en consola/archivo y busqueda en 10M enteros, >20s).
8. `08_buffer_circular/ej08.cpp` — Buffer circular de tamano 5 con 2 productores, 2 consumidores, 2 semaforos y `mutex`.
9. `09_slotmap/tarea9.cpp` — Optimizador de memoria SlotMap generico (`insert`, `erase`, `get`, `destroy`) con visualizador ANSI.

### 2. Bash Linux (`bash-linux/`)
10. `10_zsh_neovim/setup_zsh_nvim.sh` — Instalacion y configuracion de Zsh, Powerlevel10k, Neovim, `bat`, `lsd` y plugins.
11. `11_usuarios_grupos/crear_usuarios_grupos.sh` — Creacion de grupos (`dev`, `design`, `IA`) y usuarios del diagrama.
12. `12_permisos_arbol/crear_estructura_permisos.sh` — Generacion de arbol de directorios, propietarios, grupos y permisos.
13. `13_ttl_os/tarea13.sh` — Deteccion de sistema operativo remoto mediante analisis de TTL con `ping`.
14. `14_crypto_precio/tarea14.sh` — Monitor de precio de criptomonedas cada 10s con indicador de tendencia en verde/rojo.
15. `15_monitor_ram/tarea15.sh` — Monitor de RAM (>85%), registro en `alerta_ram.log` y opcion `kill -9` con `read -t 5`.

### 3. Virtualizacion (`virtualizacion/`)
16. `16_windows/` — Virtualizacion de Windows (QEMU/KVM, VirtualBox o VMware).
17. `17_android/` — Virtualizacion de sistema operativo movil Android/iOS.
18. `18_macos_opcional/` — Virtualizacion opcional de macOS.
