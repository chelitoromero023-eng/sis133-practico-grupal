#!/usr/bin/env bash

UMBRAL=85
LOG_FILE="alerta_ram.log"

while true; do
    uso_pct=$(free | awk '/Mem:/ {printf "%.0f", ($3/$2)*100}')

    if [ "$uso_pct" -gt "$UMBRAL" ]; then
        # Excluye procesos críticos del sistema (systemd, kthreadd, sshd, gnome-shell, etc.)
        proc_info=$(ps -eo pid,comm,%mem --sort=-%mem | awk '
            NR>1 && $2 !~ /^(systemd|kthreadd|sshd|dbus-daemon|NetworkManager|polkitd|gnome-shell|Xorg|Wayland)$/ {
                print $1, $2, $3; exit
            }')

        pid=$(echo "$proc_info" | awk '{print $1}')
        nombre=$(echo "$proc_info" | awk '{print $2}')
        mem_p=$(echo "$proc_info" | awk '{print $3}')

        fecha=$(date '+%Y-%m-%d')
        hora=$(date '+%H:%M:%S')

        if [ -n "$pid" ]; then
            echo "$fecha $hora | Proceso: $nombre | PID: $pid | RAM%: $mem_p | Total RAM usada: ${uso_pct}%" >> "$LOG_FILE"
            echo "ALERTA: RAM al ${uso_pct}%. Proceso mayor consumidor: $nombre (PID $pid, ${mem_p}% RAM)."
            read -t 5 -p "¿Desea finalizar $nombre (PID $pid) con kill -9? [s/N] (5s): " resp || true
            if [[ "$resp" =~ ^[sS]$ ]]; then
                kill -9 "$pid" 2>/dev/null && echo "Proceso $pid finalizado." || echo "No se pudo finalizar $pid."
            else
                echo "No se finalizo el proceso."
            fi
        fi
    fi

    sleep 3
done
