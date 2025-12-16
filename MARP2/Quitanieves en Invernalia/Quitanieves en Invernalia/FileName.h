#pragma once
/*

# Algoritmo de Ramificación y Poda:

Introducción:
En este problema se utiliza la técnica de ramificación y poda para explorar las distintas formas de
asignar

A continuación, se describen los elementos más importantes del enfoque:

ÁRBOL DE EXPLORACIÓN:

El espacio de soluciones se organiza en forma de árbol. Cada nodo
representa .

Nivel -1       (Raíz)       Ninguna tarea asignada aún
                  |
                 /  \  ....  ---------> .
                /    \
               /      \
Nivel 0      N1      N2  . . .

  > Y así hasta llegar a Nivel n-1 ()

ESPACIO DE SOLUCIONES: son todas las posibles configuraciones de

CADA NIVEL del árbol corresponde a una empresa (índice `k`)

CADA RAMA representa una decisión de asignación:
    -
    -
    -

FACTOR DE RAMIFICACIÓN: es de r siendo r el numero de facultades inicial.

COSTE DE LA BUSQUEDA: O(n^r) siendo n el número de  y r el número de

------------------------------
DATOS DE CADA NODO:

  - k: Nivel del nodo (empresa que se está evaluando)
  - sol: vector booleano indicando qué facultades ya se han asignado
  - calidad: calidad acumulada hasta el nodo
  - coste_estimado: calidad acumulada + estimación optimista del futuro


PRE-CÁLCULOS PARA LA ESTIMACIÓN:

No hay precalculos para la estimacion dado que ya nos dan las compañias ordenadas por precio por mascarilla
de menor a mayor


FUNCIÓN DE ESTIMACIÓN OPTIMISTA:

La estimación del nodo Y es


EXPLORACIÓN:

Se usa una cola de prioridad para explorar primero los nodos con menor
estimación (más prometedores). La búsqueda termina cuando no hay ningún
nodo con posibilidad de superar la mejor solución encontrada.

*/