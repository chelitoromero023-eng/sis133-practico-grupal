#!/usr/bin/env bash
set -u

LOG_FILE="alerta_ram.log"
THRESHOLD=85

while true; do
    MEM_PCT=$(free | awk '/^Mem:/ { printf "%.0f", ($3 / $2) * 100 }')

    if [ "$MEM_PCT" -gt "$THRESHOLD" ]; then
        /* Excluye procesos del kernel/sistema habituales para identificar proceso de usuario/aplicación */
        TOP_PROC=$(ps -eo pid,comm,%mem --sort=-%mem | awk '
            NR==1 { next }
            $2 ~ /^(systemd|kthreadd|kworker|migration|rcu_|watchdog|sshd|dbus-daemon|polkitd|NetworkManager|Xorg|gnome-shell|plasmashell)$/ { next }
            { print $1, $2, $3; exit }
        ')

        PID=$(echo "$TOP_PROC" | awk '{print $1}')
        PROC_NAME=$(echo "$TOP_PROC" | awk '{print $2}')
        PROC_MEM=$(echo "$TOP_PROC" | awk '{print $3}')
        TS=$(date '+%Y-%m-%d %H:%M:%S')

        if [ -n "$PID" ]; then
            echo "$TS | RAM: ${MEM_PCT}% | Proceso: $PROC_NAME | PID: $PID | %MEM: ${PROC_MEM}%" >> "$LOG_FILE"
            echo ""
            echo "ALERTA: Uso de RAM en ${MEM_PCT}% (supera ${THRESHOLD}%)."
            echo "Proceso con mayor consumo: $PROC_NAME (PID: $PID, %MEM: ${PROC_MEM}%)"
            read -t 5 -r -p "¿Desea finalizar el proceso $PID ($PROC_NAME) con kill -9? [s/N] (5s): " ANS

            if [[ "$ANS" =~ ^[sS]$ ]]; then
                if kill -9 "$PID" 2>/dev/null; then
                    echo "Proceso $PID finalizado con kill -9."
                else
                    echo "No se pudo finalizar el proceso $PID (verifica permisos o si ya terminó)."
                fi
            else
                echo "No se finalizó el proceso $PID."
            fi
        fi
    fi

    sleep 3
done
#Uso: chmod +x script.sh && ./script.sh