# SolucionSumaArreglosParalela

Programa en C++ que realiza la suma paralela de dos arreglos utilizando la librería OpenMP.

Repositorio:
https://github.com/iracheta09/SolucionSumaArreglosParalela

## Objetivo
Demostrar el uso de programación paralela mediante OpenMP para resolver la suma
elemento a elemento de dos arreglos numéricos, aprovechando múltiples hilos
de ejecución en memoria compartida.

## Descripción del programa
El programa genera dos arreglos A y B con valores aleatorios y calcula un tercer
arreglo C mediante la suma correspondiente de cada posición:

C[i] = A[i] + B[i]

La paralelización se implementa con la directiva:

#pragma omp parallel for

utilizando memoria compartida y planificación estática por bloques (chunk).

## Parámetros
- N: número de elementos del arreglo
- chunk: tamaño del bloque asignado a cada hilo
- mostrar: cantidad de elementos impresos para validación

## Validación
El programa compara el resultado secuencial y paralelo y muestra el mensaje:

Validación (secuencial vs paralelo): OK

confirmando que ambos métodos producen resultados idénticos.

## Requisitos
- Visual Studio
- OpenMP habilitado

Configuración:
Project Properties → C/C++ → Language → OpenMP Support → Yes (/openmp)

## Autor
Cesar Iracheta

