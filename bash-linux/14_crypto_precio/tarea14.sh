#!/usr/bin/env bash

moneda="${1:-bitcoin}"
cantidad="${2:-1}"
prev_precio=""

VERDE="\033[0;32m"
ROJO="\033[0;31m"
RESET="\033[0m"

while true; do
    json=$(curl -s "https://api.coingecko.com/api/v3/simple/price?ids=${moneda}&vs_currencies=usd")

    salida=$(python3 -c '
import json, sys
m = sys.argv[1]
cant = float(sys.argv[2])
data = json.loads(sys.argv[3])
precio = float(data[m]["usd"])
total = precio * cant
print(f"{precio:.6f} {total:.4f}")
' "$moneda" "$cantidad" "$json" 2>/dev/null)

    if [ -n "$salida" ]; then
        precio=$(echo "$salida" | cut -d' ' -f1)
        total=$(echo "$salida" | cut -d' ' -f2)
        color="$RESET"

        if [ -n "$prev_precio" ]; then
            tendencia=$(python3 -c '
import sys
a = float(sys.argv[1])
b = float(sys.argv[2])
if a > b: print("up")
elif a < b: print("down")
else: print("same")
' "$precio" "$prev_precio")
            [ "$tendencia" = "up" ] && color="$VERDE"
            [ "$tendencia" = "down" ] && color="$ROJO"
        fi

        echo -e "${color}[$(date '+%H:%M:%S')] $moneda | Precio: \$$precio USD | Cant: $cantidad | Total: \$$total USD${RESET}"
        prev_precio="$precio"
    else
        echo "[$(date '+%H:%M:%S')] Error consultando '$moneda'."
    fi

    sleep 10
done
