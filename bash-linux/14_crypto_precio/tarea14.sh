#!/usr/bin/env bash
set -u

if [ "$#" -ne 2 ]; then
    echo "Uso: $0 <bitcoin|ethereum> <cantidad>"
    exit 1
fi

COIN_ARG=$(echo "$1" | tr '[:upper:]' '[:lower:]')
AMOUNT="$2"

case "$COIN_ARG" in
    bitcoin|btc)
        COIN_ID="bitcoin"
        ;;
    ethereum|eth)
        COIN_ID="ethereum"
        ;;
    *)
        echo "Criptomoneda no soportada: $1 (usa 'bitcoin' o 'ethereum')"
        exit 1
        ;;
esac

GREEN="\033[1;32m"
RED="\033[1;31m"
RESET="\033[0m"

PREV_PRICE=""

while true; do
    URL="https://api.coingecko.com/api/v3/simple/price?ids=${COIN_ID}&vs_currencies=usd"
    RESP=$(curl -fsS --max-time 8 "$URL" 2>/dev/null)

    PRICE=$(echo "$RESP" | grep -oE '"usd"[[:space:]]*:[[:space:]]*[0-9]+(\.[0-9]+)?' | grep -oE '[0-9]+(\.[0-9]+)?' | head -n 1)

    if [ -z "$PRICE" ]; then
        echo "$(date '+%Y-%m-%d %H:%M:%S') - Error al consultar CoinGecko."
    else
        TOTAL=$(awk -v p="$PRICE" -v a="$AMOUNT" 'BEGIN { printf "%.4f", p * a }')
        COLOR="$RESET"
        STATUS=""

        if [ -n "$PREV_PRICE" ]; then
            CMP=$(awk -v cur="$PRICE" -v prev="$PREV_PRICE" 'BEGIN {
                if (cur > prev) print "UP";
                else if (cur < prev) print "DOWN";
                else print "SAME";
            }')
            if [ "$CMP" = "UP" ]; then
                COLOR="$GREEN"
                STATUS=" (SUBIÓ)"
            elif [ "$CMP" = "DOWN" ]; then
                COLOR="$RED"
                STATUS=" (BAJÓ)"
            else
                STATUS=" (SIN CAMBIO)"
            fi
        fi

        echo -e "${COLOR}[$(date '+%H:%M:%S')] ${COIN_ID^^}: \$${PRICE} USD | ${AMOUNT} ${COIN_ID} = \$${TOTAL} USD${STATUS}${RESET}"
        PREV_PRICE="$PRICE"
    fi

    sleep 10
done
#Uso: chmod +x script.sh && ./script.sh bitcoin 0.5