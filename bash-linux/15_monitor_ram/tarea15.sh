#!/usr/bin/env bash

while true; do
    clear
    echo "=== MONITOR DE MEMORIA RAM ($(date '+%H:%M:%S')) ==="
    echo ""
    free -h
    echo ""
    echo "=== Top 5 procesos por consumo de RAM ==="
    ps -eo pid,comm,%mem --sort=-%mem | head -n 6
    echo ""
    echo "(Presiona Ctrl + C para salir)"
    sleep 3
done
