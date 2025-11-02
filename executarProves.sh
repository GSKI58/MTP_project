#!/bin/bash

# Ruta al directorio donde están las pruebas
DIRECTORIO="ProvesP1"

# Ruta al ejecutable
EJECUTABLE="./Practica1"

# Verifica si el ejecutable existe
if [ ! -f "$EJECUTABLE" ]; then
    echo "Error: No se encuentra el ejecutable $EJECUTABLE"
    exit 1
fi

# Verifica si el directorio existe
if [ ! -d "$DIRECTORIO" ]; then
    echo "Error: No se encuentra el directorio $DIRECTORIO"
    exit 1
fi

# Itera sobre cada archivo .txt en el directorio
for ARCHIVO in "$DIRECTORIO"/*.txt; do
    if [ -f "$ARCHIVO" ]; then
        # Generar el nombre del archivo de salida
        ARCHIVO_OUT="${ARCHIVO%.txt}_out.txt"

        echo "Ejecutando $EJECUTABLE con $ARCHIVO..."
        
        # Ejecutar el programa y guardar la salida en el archivo correspondiente
        $EJECUTABLE < "$ARCHIVO" > "$ARCHIVO_OUT"
        
        echo "Salida guardada en $ARCHIVO_OUT"
        echo "------------------------------------------"
    else
        echo "No se encontraron archivos .txt en $DIRECTORIO"
    fi
done
