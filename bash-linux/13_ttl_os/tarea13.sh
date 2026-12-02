#!/usr/bin/env bash

destino="${1:-8.8.8.8}"

# Enviamos 1 ping y sacamos solo el numero que viene despues de ttl=
ttl=$(ping -c 1 -W 2 "$destino" 2>/dev/null | grep -oiE 'ttl=[0-9]+' | head -n 1 | cut -d= -f2)

if [ -z "$ttl" ]; then
    echo "No se pudo obtener TTL de '$destino' (sin respuesta o sin red)."
    exit 1
fi

if [ "$ttl" -le 64 ]; then
    so="Linux / macOS / Android (TTL base ~64)"
elif [ "$ttl" -le 128 ]; then
    so="Windows (TTL base ~128)"
else
    so="Dispositivo de red / Unix (TTL base ~255)"
fi

echo "Destino: $destino | TTL: $ttl | SO probable: $so"
