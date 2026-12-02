#!/usr/bin/env bash

moneda="${1:-bitcoin}"
cantidad="${2:-1}"

while true; do
    json=$(curl -s "https://api.coingecko.com/api/v3/simple/price?ids=${moneda}&vs_currencies=usd")

    # Extraemos el precio en USD y calculamos el total con python3
    resultado=$(python3 -c '
import json, sys
moneda = sys.argv[1]
cantidad = float(sys.argv[2])
data = json.loads(sys.argv[3])
if moneda not in data or "usd" not in data[moneda]:
    sys.exit(1)
precio = float(data[moneda]["usd"])
total = precio * cantidad
print(f"{precio:.2f} {total:.2f}")
' "$moneda" "$cantidad" "$json" 2>/dev/null)

    if [ $? -eq 0 ]; then
        precio=$(echo "$resultado" | cut -d' ' -f1)
        total=$(echo "$resultado" | cut -d' ' -f2)
        echo "[$(date '+%H:%M:%S')] $moneda: \$${precio} USD | Cantidad: $cantidad | Total: \$${total} USD"
    else
        echo "[$(date '+%H:%M:%S')] No se pudo consultar '$moneda' (revisa el nombre o la conexion)."
    fi

    sleep 10
done
