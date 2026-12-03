#!/bin/bash

ARCHIVO_LOG="alerta_ram.log"
UMBRAL=85

echo "Monitoreando uso de RAM cada 3 segundos (umbral: ${UMBRAL}%). Presiona Ctrl+C para salir."

while true; do
    # 1. Obtener la memoria total y usada en megabytes (MB)
    LINEA_MEM=$(free -m | grep "Mem:")
    RAM_TOTAL=$(echo "$LINEA_MEM" | awk '{print $2}')
    RAM_USADA=$(echo "$LINEA_MEM" | awk '{print $3}')

    # Calcular el porcentaje entero de RAM usada
    PORCENTAJE=$(( RAM_USADA * 100 / RAM_TOTAL ))

    # 2. Verificar si supera el umbral permitido
    if [ "$PORCENTAJE" -gt "$UMBRAL" ]; then
        PID_ELEGIDO=""
        NOMBRE_ELEGIDO=""
        MEM_ELEGIDA=""

        # Listar procesos ordenados de mayor a menor consumo de RAM
        LISTA_PROCESOS=$(ps -eo pid,comm,%mem --sort=-%mem --no-headers)

        # Revisar cada proceso uno por uno hasta encontrar el mas pesado que sea seguro cerrar
        while read -r PID NOMBRE MEM_PROC; do
            # Saltar el proceso raiz del sistema (1) y este mismo script ($$)
            if [ "$PID" -eq 1 ] || [ "$PID" -eq "$$" ]; then
                continue
            fi

            # Saltar procesos internos del kernel (sus nombres empiezan con '[')
            if [[ "$NOMBRE" == \[* ]]; then
                continue
            fi

            # Saltar procesos criticos del sistema operativo
            case "$NOMBRE" in
                systemd|init|bash|sh|sshd|wsl|dbus-daemon|journald|login|cron)
                    continue
                    ;;
            esac

            # Como la lista ya esta ordenada, el primero que llegue aqui es el que mas RAM usa
            PID_ELEGIDO="$PID"
            NOMBRE_ELEGIDO="$NOMBRE"
            MEM_ELEGIDA="$MEM_PROC"
            break
        done <<< "$LISTA_PROCESOS"

        # 3. Si se encontro un proceso valido, guardar el log y pedir confirmacion
        if [ -n "$PID_ELEGIDO" ]; then
            FECHA=$(date '+%Y-%m-%d')
            HORA=$(date '+%H:%M:%S')

            echo "$FECHA $HORA | Proceso: $NOMBRE_ELEGIDO | PID: $PID_ELEGIDO | RAM Sistema: ${PORCENTAJE}% (${MEM_ELEGIDA}% proceso)" >> "$ARCHIVO_LOG"

            echo ""
            echo -e "\e[31m[ALERTA RAM ${PORCENTAJE}%]\e[0m Proceso con mayor consumo: $NOMBRE_ELEGIDO (PID: $PID_ELEGIDO, ${MEM_ELEGIDA}% RAM)"
            read -t 5 -p "¿Desea finalizar este proceso con kill -9? [s/N] (5s): " RESPUESTA
            echo ""

            if [ "$RESPUESTA" = "s" ] || [ "$RESPUESTA" = "S" ]; then
                if kill -9 "$PID_ELEGIDO" 2>/dev/null; then
                    echo -e "\e[32mProceso $NOMBRE_ELEGIDO (PID $PID_ELEGIDO) finalizado correctamente.\e[0m"
                else
                    echo "No se pudo finalizar el proceso (requiere permisos sudo o ya termino)."
                fi
            else
                echo "Tiempo agotado o accion cancelada. El proceso continua activo."
            fi
        fi
    fi

    sleep 3
done














