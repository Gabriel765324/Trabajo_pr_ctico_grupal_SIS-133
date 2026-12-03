#!/bin/bash

# 1. Validar que se envien exactamente 2 argumentos
if [ $# -ne 2 ]; then
    echo "Uso: $0 <bitcoin|ethereum> <cantidad>"
    exit 1
fi

MONEDA=$(echo "$1" | tr '[:upper:]' '[:lower:]')
CANTIDAD="$2"

# 2. Validar el nombre de la criptomoneda
if [[ "$MONEDA" != "bitcoin" && "$MONEDA" != "ethereum" ]]; then
    echo "Error: Solo se admite 'bitcoin' o 'ethereum'."
    exit 1
fi

# 3. Validar que la cantidad sea un numero positivo (entero o decimal)
if ! [[ "$CANTIDAD" =~ ^[0-9]+(\.[0-9]+)?$ ]]; then
    echo "Error: La cantidad debe ser un numero positivo (ej. 0.5 o 2)."
    exit 1
fi

# Codigos de color ANSI para la terminal
VERDE="\e[32m"
ROJO="\e[31m"
RESET="\e[0m"
PRECIO_ANTERIOR=""

echo "Consultando precio de $MONEDA cada 10 segundos (presiona Ctrl+C para detener)..."

while true; do
    # 4. Consultar API gratuita de CoinGecko
    RESPUESTA=$(curl -s "https://api.coingecko.com/api/v3/simple/price?ids=${MONEDA}&vs_currencies=usd")
    PRECIO=$(echo "$RESPUESTA" | jq -r ".${MONEDA}.usd")

    if [[ -z "$PRECIO" || "$PRECIO" == "null" ]]; then
        echo "[$(date '+%H:%M:%S')] Sin respuesta de la API (limite de consultas). Reintentando en 10s..."
    else
        # 5. Calcular el valor equivalente de la cantidad enviada
        VALOR_TOTAL=$(echo "scale=4; $PRECIO * $CANTIDAD" | bc -l)
        HORA=$(date '+%H:%M:%S')

        # 6. Comparar con la lectura anterior e imprimir con color
        if [ -z "$PRECIO_ANTERIOR" ]; then
            echo -e "[$HORA] $MONEDA: \$${PRECIO} USD | $CANTIDAD $MONEDA = \$${VALOR_TOTAL} USD (lectura inicial)"
        else
            SUBIO=$(echo "$PRECIO > $PRECIO_ANTERIOR" | bc -l)
            BAJO=$(echo "$PRECIO < $PRECIO_ANTERIOR" | bc -l)

            if [ "$SUBIO" -eq 1 ]; then
                echo -e "[$HORA] $MONEDA: ${VERDE}\$${PRECIO} USD (SUBIO)${RESET} | Total: ${VERDE}\$${VALOR_TOTAL} USD${RESET}"
            elif [ "$BAJO" -eq 1 ]; then
                echo -e "[$HORA] $MONEDA: ${ROJO}\$${PRECIO} USD (BAJO)${RESET} | Total: ${ROJO}\$${VALOR_TOTAL} USD${RESET}"
            else
                echo -e "[$HORA] $MONEDA: \$${PRECIO} USD (SIN CAMBIOS) | Total: \$${VALOR_TOTAL} USD"
            fi
        fi

        PRECIO_ANTERIOR="$PRECIO"
    fi

    sleep 10
done