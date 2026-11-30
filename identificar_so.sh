#!/bin/bash

if [ "$#" -ne 1 ]; then
    echo "Uso: $0 <IP o nombre del equipo>"
    exit 1
fi

destino="$1"

respuesta=$(LC_ALL=C ping -4 -n -c 1 -W 2 -- "$destino" 2>/dev/null)

ttl=$(printf '%s\n' "$respuesta" |
    sed -nE 's/.*ttl=([0-9]+).*/\1/p' |
    head -n 1)

if [ -z "$ttl" ]; then
    echo "No se obtuvo un TTL. El destino puede no responder a ping."
    exit 1
fi

if (( ttl <= 64 )); then
    sistema="Linux/Unix probable"
elif (( ttl <= 128 )); then
    sistema="Windows probable"
else
    sistema="Otro sistema o dispositivo de red; resultado indeterminado"
fi

echo "Destino: $destino"
echo "TTL recibido: $ttl"
echo "Estimación: $sistema"
