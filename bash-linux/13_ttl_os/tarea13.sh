#!/usr/bin/env bash
set -u

if [ "$#" -ne 1 ]; then
    echo "Uso: $0 <direccion_ip>"
    exit 1
fi

IP="$1"
PING_OUT=$(ping -c 1 -W 2 "$IP" 2>/dev/null)

if [ $? -ne 0 ] || [ -z "$PING_OUT" ]; then
    echo "No se pudo obtener respuesta de $IP (host inalcanzable o bloquea ICMP)."
    exit 1
fi

TTL=$(echo "$PING_OUT" | grep -oE 'ttl=[0-9]+' | head -n 1 | cut -d'=' -f2)

if [ -z "$TTL" ]; then
    echo "No se pudo extraer el valor TTL de la respuesta."
    exit 1
fi

if [ "$TTL" -le 64 ]; then
    SO="Linux / Unix / macOS (TTL base 64)"
elif [ "$TTL" -le 128 ]; then
    SO="Windows (TTL base 128)"
else
    SO="Dispositivo de red / Solaris / otro (TTL base 255)"
fi

echo "IP: $IP | TTL recibido: $TTL | SO probable: $SO"

#Uso: chmod +x script.sh && ./script.sh 8.8.8.8